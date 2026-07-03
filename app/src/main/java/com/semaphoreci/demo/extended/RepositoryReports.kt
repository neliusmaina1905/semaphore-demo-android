package com.semaphoreci.demo.extended

class RepositoryReportBuilder {
    private val healthAnalyzer = RepositoryHealthAnalyzer()
    private val metricsEngine = RepositoryMetricsEngine()

    fun buildOverview(repositories: List<RepositoryRecord>, referenceMillis: Long): RepositoryReport {
        val sections = ArrayList<String>()
        val health = healthAnalyzer.analyzeAll(repositories, referenceMillis)
        var healthyCount = 0
        var riskyCount = 0
        for (item in health) {
            if (item.isAcceptable()) {
                healthyCount += 1
            } else {
                riskyCount += 1
            }
        }
        sections.add(languageBreakdown(repositories))
        sections.add(buildBreakdown(repositories))
        sections.add(activityBreakdown(repositories, referenceMillis))
        sections.add(topRepositories(repositories))
        sections.add(riskBreakdown(health))
        return RepositoryReport(
            title = "Repository overview",
            generatedAtMillis = referenceMillis,
            repositoryCount = repositories.size,
            healthyCount = healthyCount,
            riskyCount = riskyCount,
            sections = sections
        )
    }

    fun buildSingleRepositoryReport(repo: RepositoryRecord, referenceMillis: Long): RepositoryReport {
        val sections = ArrayList<String>()
        val health = healthAnalyzer.analyze(repo, referenceMillis)
        val metrics = metricsEngine.metricsFor(repo, referenceMillis)
        sections.add("Repository: " + repo.displayName())
        sections.add("Health: " + health.summary())
        sections.add("Metrics: " + metrics.joinToString(", ") { it.name + "=" + it.value })
        sections.add("Topics: " + if (repo.topics.isEmpty()) "none" else repo.topics.joinToString(", "))
        sections.add("Build: " + repo.lastBuildState.name)
        return RepositoryReport(
            title = "Repository details",
            generatedAtMillis = referenceMillis,
            repositoryCount = 1,
            healthyCount = if (health.isAcceptable()) 1 else 0,
            riskyCount = if (health.isAcceptable()) 0 else 1,
            sections = sections
        )
    }

    fun renderMarkdown(report: RepositoryReport): String {
        val builder = StringBuilder()
        builder.append("# ").append(report.title).append("\n\n")
        builder.append("Generated: ").append(report.generatedAtMillis).append("\n")
        builder.append("Repositories: ").append(report.repositoryCount).append("\n")
        builder.append("Healthy: ").append(report.healthyCount).append("\n")
        builder.append("Risky: ").append(report.riskyCount).append("\n\n")
        for (section in report.sections) {
            builder.append("## Section\n")
            builder.append(section).append("\n\n")
        }
        return builder.toString()
    }

    private fun languageBreakdown(repositories: List<RepositoryRecord>): String {
        val counts = LinkedHashMap<String, Int>()
        for (repo in repositories) {
            val key = repo.normalizedLanguage()
            counts[key] = (counts[key] ?: 0) + 1
        }
        return "Languages: " + counts.entries.joinToString(", ") { it.key + "=" + it.value }
    }

    private fun buildBreakdown(repositories: List<RepositoryRecord>): String {
        val counts = LinkedHashMap<BuildState, Int>()
        for (state in BuildState.values()) {
            counts[state] = 0
        }
        for (repo in repositories) {
            counts[repo.lastBuildState] = (counts[repo.lastBuildState] ?: 0) + 1
        }
        return "Build states: " + counts.entries.joinToString(", ") { it.key.name + "=" + it.value }
    }

    private fun activityBreakdown(repositories: List<RepositoryRecord>, referenceMillis: Long): String {
        var active = 0
        var stale = 0
        for (repo in repositories) {
            if (repo.isActive(referenceMillis, 90)) {
                active += 1
            } else {
                stale += 1
            }
        }
        return "Activity: active=" + active + ", stale=" + stale
    }

    private fun topRepositories(repositories: List<RepositoryRecord>): String {
        val top = repositories.sortedByDescending { it.engagementScore() }.take(5)
        return "Top repositories: " + top.joinToString(", ") { it.displayName() + "(" + it.engagementScore() + ")" }
    }

    private fun riskBreakdown(health: List<RepoHealth>): String {
        val counts = LinkedHashMap<RiskLevel, Int>()
        for (level in RiskLevel.values()) {
            counts[level] = 0
        }
        for (item in health) {
            counts[item.riskLevel] = (counts[item.riskLevel] ?: 0) + 1
        }
        return "Risk: " + counts.entries.joinToString(", ") { it.key.name + "=" + it.value }
    }
}

class RepositoryActivitySummarizer {
    fun summarize(events: List<RepositoryEvent>, referenceMillis: Long): List<String> {
        val result = ArrayList<String>()
        result.add("Total events: " + events.size)
        result.add("High severity: " + highSeverityCount(events))
        result.add("Recent events: " + recentCount(events, referenceMillis, 7))
        result.add("Event types: " + byType(events))
        result.add("Actors: " + topActors(events))
        return result
    }

    fun summarizeRepository(snapshot: RepositorySnapshot, referenceMillis: Long): String {
        val builder = StringBuilder()
        builder.append(snapshot.repository.displayName()).append(" activity")
        builder.append("; runs=").append(snapshot.pipelineRuns.size)
        builder.append("; events=").append(snapshot.events.size)
        builder.append("; recent=").append(recentCount(snapshot.events, referenceMillis, 7))
        val latest = snapshot.latestRun()
        if (latest != null) {
            builder.append("; latestBuild=").append(latest.state.name)
        }
        return builder.toString()
    }

    private fun highSeverityCount(events: List<RepositoryEvent>): Int {
        var count = 0
        for (event in events) {
            if (event.isHighSeverity()) {
                count += 1
            }
        }
        return count
    }

    private fun recentCount(events: List<RepositoryEvent>, referenceMillis: Long, days: Int): Int {
        val window = days * 24L * 60L * 60L * 1000L
        var count = 0
        for (event in events) {
            if (referenceMillis - event.occurredAtMillis <= window) {
                count += 1
            }
        }
        return count
    }

    private fun byType(events: List<RepositoryEvent>): String {
        val counts = LinkedHashMap<SignalType, Int>()
        for (type in SignalType.values()) {
            counts[type] = 0
        }
        for (event in events) {
            counts[event.type] = (counts[event.type] ?: 0) + 1
        }
        return counts.entries.joinToString(", ") { it.key.name + "=" + it.value }
    }

    private fun topActors(events: List<RepositoryEvent>): String {
        val counts = LinkedHashMap<String, Int>()
        for (event in events) {
            counts[event.actor] = (counts[event.actor] ?: 0) + 1
        }
        return counts.entries.sortedByDescending { it.value }.take(5).joinToString(", ") { it.key + "=" + it.value }
    }
}
