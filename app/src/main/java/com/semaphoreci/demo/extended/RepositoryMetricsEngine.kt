package com.semaphoreci.demo.extended

class RepositoryMetricsEngine {
    fun metricsFor(repo: RepositoryRecord, referenceMillis: Long): List<RepoMetric> {
        val metrics = ArrayList<RepoMetric>()
        metrics.add(RepoMetric("watchers", repo.watchers.toDouble(), 1.0, true, referenceMillis))
        metrics.add(RepoMetric("stars", repo.stars.toDouble(), 1.0, true, referenceMillis))
        metrics.add(RepoMetric("forks", repo.forks.toDouble(), 0.8, true, referenceMillis))
        metrics.add(RepoMetric("issues", repo.openIssues.toDouble(), 0.7, false, referenceMillis))
        metrics.add(RepoMetric("contributors", repo.contributorCount.toDouble(), 1.2, true, referenceMillis))
        metrics.add(RepoMetric("branches", repo.branchCount.toDouble(), 0.3, false, referenceMillis))
        metrics.add(RepoMetric("pullRequests", repo.pullRequestCount.toDouble(), 0.5, false, referenceMillis))
        metrics.add(RepoMetric("releases", repo.releaseCount.toDouble(), 0.6, true, referenceMillis))
        metrics.add(RepoMetric("engagement", repo.engagementScore().toDouble(), 1.4, true, referenceMillis))
        metrics.add(RepoMetric("issuePressure", repo.issuePressure(), 1.0, false, referenceMillis))
        return metrics
    }

    fun buildSeries(snapshots: List<RepositorySnapshot>, metricName: String): RepoMetricSeries {
        val points = ArrayList<RepoMetric>()
        for (snapshot in snapshots) {
            val metric = snapshot.metricNamed(metricName)
            if (metric != null) {
                points.add(metric)
            }
        }
        return RepoMetricSeries(metricName, points.sortedBy { it.measuredAtMillis })
    }

    fun scoreBreakdown(repo: RepositoryRecord, referenceMillis: Long): ScoreBreakdown {
        val components = LinkedHashMap<String, Int>()
        components["engagement"] = ExtendedMathUtils.clamp(repo.engagementScore(), 0, 100)
        components["maintenance"] = if (repo.isActive(referenceMillis, 90)) 100 else 35
        components["build"] = when (repo.lastBuildState) {
            BuildState.PASSED -> 100
            BuildState.RUNNING -> 70
            BuildState.QUEUED -> 60
            BuildState.UNKNOWN -> 45
            BuildState.CANCELED -> 35
            BuildState.BLOCKED -> 25
            BuildState.FAILED -> 15
        }
        components["metadata"] = metadataScore(repo)
        components["collaboration"] = collaborationScore(repo)
        var total = 0
        for (entry in components) {
            total += entry.value
        }
        total = if (components.isEmpty()) 0 else total / components.size
        return ScoreBreakdown(repo.id, components, total)
    }

    fun normalizeAcrossRepositories(repositories: List<RepositoryRecord>, referenceMillis: Long): Map<String, List<RepoMetric>> {
        val byName = LinkedHashMap<String, MutableList<RepoMetric>>()
        for (repo in repositories) {
            for (metric in metricsFor(repo, referenceMillis)) {
                if (!byName.containsKey(metric.name)) {
                    byName[metric.name] = ArrayList()
                }
                byName[metric.name]?.add(metric)
            }
        }
        val normalized = LinkedHashMap<String, List<RepoMetric>>()
        for (entry in byName) {
            var maximum = 0.0
            for (metric in entry.value) {
                if (metric.value > maximum) {
                    maximum = metric.value
                }
            }
            val converted = ArrayList<RepoMetric>()
            for (metric in entry.value) {
                converted.add(metric.copy(value = metric.normalized(maximum)))
            }
            normalized[entry.key] = converted
        }
        return normalized
    }

    private fun metadataScore(repo: RepositoryRecord): Int {
        var score = 0
        if (repo.description != null && repo.description.trim().isNotEmpty()) score += 20
        if (repo.homepage != null && repo.homepage.trim().isNotEmpty()) score += 15
        if (repo.licenseName != null && repo.licenseName.trim().isNotEmpty()) score += 20
        if (repo.topics.isNotEmpty()) score += 15
        if (repo.language != null && repo.language.trim().isNotEmpty()) score += 15
        if (repo.defaultBranch.trim().isNotEmpty()) score += 15
        return ExtendedMathUtils.clamp(score, 0, 100)
    }

    private fun collaborationScore(repo: RepositoryRecord): Int {
        var score = 0
        score += ExtendedMathUtils.clamp(repo.contributorCount * 12, 0, 40)
        score += ExtendedMathUtils.clamp(repo.pullRequestCount * 2, 0, 25)
        score += ExtendedMathUtils.clamp(repo.branchCount * 2, 0, 20)
        score += if (repo.owner.verified) 15 else 0
        return ExtendedMathUtils.clamp(score, 0, 100)
    }
}

class MetricSeriesAnalyzer {
    fun summarize(series: RepoMetricSeries): Map<String, Double> {
        val values = ArrayList<Double>()
        for (point in series.points) {
            values.add(point.value)
        }
        val result = LinkedHashMap<String, Double>()
        result["average"] = series.average()
        result["median"] = ExtendedMathUtils.median(values)
        result["p90"] = ExtendedMathUtils.percentile(values, 0.90)
        result["trend"] = series.trend()
        result["latest"] = series.latest()?.value ?: 0.0
        result["count"] = series.points.size.toDouble()
        return result
    }

    fun detectAnomalies(series: RepoMetricSeries, tolerance: Double): List<RepoMetric> {
        if (series.points.size < 3) {
            return emptyList()
        }
        val average = series.average()
        val result = ArrayList<RepoMetric>()
        for (point in series.points) {
            val delta = Math.abs(point.value - average)
            if (delta > tolerance) {
                result.add(point)
            }
        }
        return result
    }

    fun smooth(series: RepoMetricSeries, window: Int): RepoMetricSeries {
        val values = ArrayList<Double>()
        for (point in series.points) {
            values.add(point.value)
        }
        val smoothed = ExtendedMathUtils.rollingAverage(values, window)
        val points = ArrayList<RepoMetric>()
        var i = 0
        while (i < smoothed.size && i < series.points.size) {
            points.add(series.points[i].copy(value = smoothed[i]))
            i += 1
        }
        return RepoMetricSeries(series.name + ".smoothed", points)
    }
}
