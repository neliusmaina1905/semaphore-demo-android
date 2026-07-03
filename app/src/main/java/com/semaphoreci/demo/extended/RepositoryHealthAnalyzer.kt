package com.semaphoreci.demo.extended

class RepositoryHealthAnalyzer {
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
        score += evaluateRule11(repo, referenceMillis, reasons, metrics)
        score += evaluateRule12(repo, referenceMillis, reasons, metrics)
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
        val matched = repo.archived
        if (matched) {
            reasons.add("archived repository")
            metrics.add(RepoMetric("health.01", 18.0, 1.0, false, referenceMillis))
            return -18
        }
        return 0
    }

    private fun evaluateRule02(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.disabled
        if (matched) {
            reasons.add("disabled repository")
            metrics.add(RepoMetric("health.02", 30.0, 1.0, false, referenceMillis))
            return -30
        }
        return 0
    }

    private fun evaluateRule03(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.issuePressure() > 0.30
        if (matched) {
            reasons.add("open issue pressure")
            metrics.add(RepoMetric("health.03", 12.0, 1.0, false, referenceMillis))
            return -12
        }
        return 0
    }

    private fun evaluateRule04(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.description == null || repo.description.trim().isEmpty()
        if (matched) {
            reasons.add("missing description")
            metrics.add(RepoMetric("health.04", 5.0, 1.0, false, referenceMillis))
            return -5
        }
        return 0
    }

    private fun evaluateRule05(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.licenseName == null || repo.licenseName.trim().isEmpty()
        if (matched) {
            reasons.add("missing license")
            metrics.add(RepoMetric("health.05", 6.0, 1.0, false, referenceMillis))
            return -6
        }
        return 0
    }

    private fun evaluateRule06(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.lastBuildState == BuildState.PASSED
        if (matched) {
            reasons.add("passing build")
            metrics.add(RepoMetric("health.06", 16.0, 1.0, true, referenceMillis))
            return 16
        }
        return 0
    }

    private fun evaluateRule07(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.lastBuildState == BuildState.FAILED
        if (matched) {
            reasons.add("failed build")
            metrics.add(RepoMetric("health.07", 16.0, 1.0, false, referenceMillis))
            return -16
        }
        return 0
    }

    private fun evaluateRule08(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.isActive(referenceMillis, 45)
        if (matched) {
            reasons.add("active maintenance")
            metrics.add(RepoMetric("health.08", 12.0, 1.0, true, referenceMillis))
            return 12
        }
        return 0
    }

    private fun evaluateRule09(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.contributorCount >= 5
        if (matched) {
            reasons.add("many contributors")
            metrics.add(RepoMetric("health.09", 8.0, 1.0, true, referenceMillis))
            return 8
        }
        return 0
    }

    private fun evaluateRule10(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.releaseCount >= 2
        if (matched) {
            reasons.add("healthy release cadence")
            metrics.add(RepoMetric("health.10", 5.0, 1.0, true, referenceMillis))
            return 5
        }
        return 0
    }

    private fun evaluateRule11(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.branchCount > 40
        if (matched) {
            reasons.add("large branch sprawl")
            metrics.add(RepoMetric("health.11", 6.0, 1.0, false, referenceMillis))
            return -6
        }
        return 0
    }

    private fun evaluateRule12(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.pullRequestCount > 30
        if (matched) {
            reasons.add("review backlog")
            metrics.add(RepoMetric("health.12", 8.0, 1.0, false, referenceMillis))
            return -8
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
