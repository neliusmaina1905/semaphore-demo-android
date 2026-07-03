package com.semaphoreci.demo.extended

class RepositoryEventSimulator {
    fun applyEvent(repo: RepositoryRecord, event: RepositoryEvent): RepositoryRecord {
        return when (event.type) {
            SignalType.ACTIVITY -> repo.copy(updatedAtMillis = event.occurredAtMillis)
            SignalType.QUALITY -> applyQuality(repo, event)
            SignalType.CI -> applyBuild(repo, event)
            SignalType.SECURITY -> repo.copy(openIssues = repo.openIssues + severityIssueDelta(event.severity))
            SignalType.MAINTENANCE -> repo.copy(contributorCount = Math.max(1, repo.contributorCount + 1))
            SignalType.RELEASE -> repo.copy(releaseCount = repo.releaseCount + 1)
            SignalType.OWNERSHIP -> repo.copy(owner = repo.owner.copy(verified = true))
            SignalType.DOCUMENTATION -> repo.copy(description = repo.description ?: "Documentation refreshed by repository event")
            SignalType.TESTING -> repo.copy(lastBuildState = BuildState.PASSED)
            SignalType.COMMUNITY -> repo.copy(watchers = repo.watchers + 1)
        }
    }

    fun applyEvents(repo: RepositoryRecord, events: List<RepositoryEvent>): RepositoryRecord {
        var current = repo
        for (event in events.sortedBy { it.occurredAtMillis }) {
            current = applyEvent(current, event)
        }
        return current
    }

    fun forecast(repo: RepositoryRecord, events: List<RepositoryEvent>, referenceMillis: Long): RepositorySnapshot {
        val updated = applyEvents(repo, events)
        val metrics = RepositoryMetricsEngine().metricsFor(updated, referenceMillis)
        return RepositorySnapshot(updated, referenceMillis, emptyList(), metrics, events)
    }

    private fun applyQuality(repo: RepositoryRecord, event: RepositoryEvent): RepositoryRecord {
        return if (event.severity == RiskLevel.HIGH || event.severity == RiskLevel.CRITICAL) {
            repo.copy(openIssues = repo.openIssues + 3)
        } else {
            repo.copy(openIssues = Math.max(0, repo.openIssues - 1))
        }
    }

    private fun applyBuild(repo: RepositoryRecord, event: RepositoryEvent): RepositoryRecord {
        val state = when (event.severity) {
            RiskLevel.NONE -> BuildState.PASSED
            RiskLevel.LOW -> BuildState.PASSED
            RiskLevel.MEDIUM -> BuildState.UNKNOWN
            RiskLevel.HIGH -> BuildState.FAILED
            RiskLevel.CRITICAL -> BuildState.BLOCKED
        }
        return repo.copy(lastBuildState = state)
    }

    private fun severityIssueDelta(level: RiskLevel): Int {
        return when (level) {
            RiskLevel.NONE -> 0
            RiskLevel.LOW -> 1
            RiskLevel.MEDIUM -> 2
            RiskLevel.HIGH -> 4
            RiskLevel.CRITICAL -> 8
        }
    }
}

class RepositoryTimelineBuilder {
    fun timeline(snapshot: RepositorySnapshot): List<String> {
        val lines = ArrayList<String>()
        lines.add("captured=" + snapshot.capturedAtMillis)
        for (event in snapshot.events.sortedBy { it.occurredAtMillis }) {
            lines.add(event.occurredAtMillis.toString() + " " + event.type.name + " " + event.title)
        }
        for (run in snapshot.pipelineRuns.sortedBy { it.startedAtMillis }) {
            lines.add(run.startedAtMillis.toString() + " build " + run.state.name + " " + run.workflowName)
        }
        return lines
    }

    fun compactTimeline(snapshot: RepositorySnapshot, limit: Int): String {
        val entries = timeline(snapshot)
        val selected = if (entries.size > limit) entries.take(limit) else entries
        return selected.joinToString(" | ")
    }
}
