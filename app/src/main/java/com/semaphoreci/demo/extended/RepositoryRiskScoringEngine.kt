package com.semaphoreci.demo.extended

class RepositoryRiskScoringEngine {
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
        val matched = repo.lastBuildState == BuildState.FAILED && repo.openIssues > 20
        if (matched) {
            reasons.add("critical build failure")
            metrics.add(RepoMetric("risk.01", 25.0, 1.0, false, referenceMillis))
            return -25
        }
        return 0
    }

    private fun evaluateRule02(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.fork && !repo.isActive(referenceMillis, 180)
        if (matched) {
            reasons.add("unmaintained fork")
            metrics.add(RepoMetric("risk.02", 15.0, 1.0, false, referenceMillis))
            return -15
        }
        return 0
    }

    private fun evaluateRule03(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.homepage == null || repo.homepage.trim().isEmpty()
        if (matched) {
            reasons.add("missing homepage")
            metrics.add(RepoMetric("risk.03", 3.0, 1.0, false, referenceMillis))
            return -3
        }
        return 0
    }

    private fun evaluateRule04(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.visibility == RepoVisibility.PUBLIC && repo.stars > 20
        if (matched) {
            reasons.add("active public library")
            metrics.add(RepoMetric("risk.04", 5.0, 1.0, true, referenceMillis))
            return 5
        }
        return 0
    }

    private fun evaluateRule05(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.contributorCount <= 0
        if (matched) {
            reasons.add("no contributors")
            metrics.add(RepoMetric("risk.05", 10.0, 1.0, false, referenceMillis))
            return -10
        }
        return 0
    }

    private fun evaluateRule06(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.sizeKb < 20
        if (matched) {
            reasons.add("tiny repository")
            metrics.add(RepoMetric("risk.06", 4.0, 1.0, false, referenceMillis))
            return -4
        }
        return 0
    }

    private fun evaluateRule07(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.sizeKb > 500 && repo.contributorCount > 2
        if (matched) {
            reasons.add("large maintained repository")
            metrics.add(RepoMetric("risk.07", 7.0, 1.0, true, referenceMillis))
            return 7
        }
        return 0
    }

    private fun evaluateRule08(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.openIssues > repo.contributorCount * 15
        if (matched) {
            reasons.add("too many stale issues")
            metrics.add(RepoMetric("risk.08", 14.0, 1.0, false, referenceMillis))
            return -14
        }
        return 0
    }

    private fun evaluateRule09(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.visibility == RepoVisibility.PRIVATE && repo.owner.verified
        if (matched) {
            reasons.add("private verified owner")
            metrics.add(RepoMetric("risk.09", 4.0, 1.0, true, referenceMillis))
            return 4
        }
        return 0
    }

    private fun evaluateRule10(repo: RepositoryRecord, referenceMillis: Long, reasons: MutableList<String>, metrics: MutableList<RepoMetric>): Int {
        val matched = repo.lastBuildState == BuildState.UNKNOWN
        if (matched) {
            reasons.add("unknown build state")
            metrics.add(RepoMetric("risk.10", 2.0, 1.0, false, referenceMillis))
            return -2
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
