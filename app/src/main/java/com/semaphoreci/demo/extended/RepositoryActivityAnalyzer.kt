package com.semaphoreci.demo.extended

class RepositoryActivityAnalyzer {
    fun analyze(repo: RepositoryRecord, referenceMillis: Long): RepoHealth {
        val reasons = ArrayList<String>()
        val metrics = ArrayList<RepoMetric>()
        var score = 50
        score += evaluateRule01(repo, referenceMillis, reasons, metrics)
        score += evaluateRule02(repo, referenceMillis, reasons, metrics)
        score += evaluateRule03(repo, referenceMillis, reasons, metrics)
        score += evaluateRule04(repo, referenceMillis, reasons, metrics)
        score += evaluateRule05(repo, referenceMillis, reasons, metrics)
        score += evaluateRule06(repo, referenceMillis, reasons, metrics)
        score += evaluateRule07(repo, referenceMillis, reasons, metrics)
        score += evaluateRule08(repo, referenceMillis, reasons, metrics)
        score += evaluateRule09(repo, referenceMillis, reasons, metrics)
        score += evaluateRule10(repo, referenceMillis, reasons, metrics)
        val bounded = ExtendedMathUtils.clamp(score, 0, 100)
        val risk = riskForScore(bounded)
        return RepoHealth(repo.id, bounded, risk, reasons, metrics)
    }

    fun analyzeAll(repositories: List<RepositoryRecord>, referenceMillis: Long): List<RepoHealth> {
        val result = ArrayList<RepoHealth>()
        for (repo in repositories) {
            result.add(analyze(repo, referenceMillis))
        }
        return result.sortedBy { it.score }
    }

    fun averageScore(repositories: List<RepositoryRecord>, referenceMillis: Long): Double {
        if (repositories.isEmpty()) {
            return 0.0
        }
        var total = 0
        for (repo in repositories) {
            total += analyze(repo, referenceMillis).score
        }
        return total.toDouble() / repositories.size.toDouble()
    }

    fun groupByRisk(repositories: List<RepositoryRecord>, referenceMillis: Long): Map<RiskLevel, List<RepoHealth>> {
        val grouped = LinkedHashMap<RiskLevel, MutableList<RepoHealth>>()
        for (level in RiskLevel.values()) {
            grouped[level] = ArrayList()
        }
        for (repo in repositories) {
            val health = analyze(repo, referenceMillis)
            grouped[health.riskLevel]?.add(health)
        }
        return grouped
    }

    private fun evaluateRule01(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.isActive(referenceMillis, 14)
        if (matched) {
            reasons.add("recent update")
            metrics.add(RepoMetric("activity.01", 15.0, 1.0, true, referenceMillis))
            return 15
        }
        return 0
    }

    private fun evaluateRule02(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.isActive(referenceMillis, 90)
        if (matched) {
            reasons.add("updated this quarter")
            metrics.add(RepoMetric("activity.02", 8.0, 1.0, true, referenceMillis))
            return 8
        }
        return 0
    }

    private fun evaluateRule03(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = !repo.isActive(referenceMillis, 365)
        if (matched) {
            reasons.add("stale more than a year")
            metrics.add(RepoMetric("activity.03", 18.0, 1.0, false, referenceMillis))
            return -18
        }
        return 0
    }

    private fun evaluateRule04(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.watchers > 10
        if (matched) {
            reasons.add("watcher interest")
            metrics.add(RepoMetric("activity.04", 6.0, 1.0, true, referenceMillis))
            return 6
        }
        return 0
    }

    private fun evaluateRule05(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.stars > 50
        if (matched) {
            reasons.add("star interest")
            metrics.add(RepoMetric("activity.05", 8.0, 1.0, true, referenceMillis))
            return 8
        }
        return 0
    }

    private fun evaluateRule06(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.forks > 10
        if (matched) {
            reasons.add("fork activity")
            metrics.add(RepoMetric("activity.06", 7.0, 1.0, true, referenceMillis))
            return 7
        }
        return 0
    }

    private fun evaluateRule07(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.openIssues > 100
        if (matched) {
            reasons.add("open issue load")
            metrics.add(RepoMetric("activity.07", 12.0, 1.0, false, referenceMillis))
            return -12
        }
        return 0
    }

    private fun evaluateRule08(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.branchCount in 1..20
        if (matched) {
            reasons.add("branch count reasonable")
            metrics.add(RepoMetric("activity.08", 4.0, 1.0, true, referenceMillis))
            return 4
        }
        return 0
    }

    private fun evaluateRule09(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.releaseCount > 0
        if (matched) {
            reasons.add("release history")
            metrics.add(RepoMetric("activity.09", 5.0, 1.0, true, referenceMillis))
            return 5
        }
        return 0
    }

    private fun evaluateRule10(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.topics.isNotEmpty()
        if (matched) {
            reasons.add("topic metadata")
            metrics.add(RepoMetric("activity.10", 3.0, 1.0, true, referenceMillis))
            return 3
        }
        return 0
    }

    private fun riskForScore(score: Int): RiskLevel {
        return when {
            score >= 85 -> RiskLevel.NONE
            score >= 70 -> RiskLevel.LOW
            score >= 50 -> RiskLevel.MEDIUM
            score >= 25 -> RiskLevel.HIGH
            else -> RiskLevel.CRITICAL
        }
    }
}
