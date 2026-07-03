package com.semaphoreci.demo.extended

class RepositoryRecommendationEngine {
    fun recommend(repo: RepositoryRecord, health: RepoHealth): List<Recommendation> {
        val result = ArrayList<Recommendation>()
        if (repo.description == null || repo.description.trim().isEmpty()) {
            result.add(Recommendation(repo.id, "Add repository description", "A useful description improves discoverability and maintainer context.", RiskLevel.LOW, 12))
        }
        if (repo.licenseName == null || repo.licenseName.trim().isEmpty()) {
            result.add(Recommendation(repo.id, "Declare a license", "A visible license clarifies reuse expectations for consumers.", RiskLevel.MEDIUM, 20))
        }
        if (repo.lastBuildState == BuildState.FAILED) {
            result.add(Recommendation(repo.id, "Investigate failing build", "The latest CI result failed and should be reviewed before release.", RiskLevel.HIGH, 35))
        }
        if (repo.openIssues > 100) {
            result.add(Recommendation(repo.id, "Triage open issues", "The repository has a large issue backlog that may hide release blockers.", RiskLevel.MEDIUM, 22))
        }
        if (repo.pullRequestCount > 25) {
            result.add(Recommendation(repo.id, "Review stale pull requests", "Open pull requests should be merged, closed, or assigned.", RiskLevel.MEDIUM, 18))
        }
        if (repo.topics.isEmpty()) {
            result.add(Recommendation(repo.id, "Add topics", "Topics help users find and classify the project.", RiskLevel.LOW, 8))
        }
        if (!health.isAcceptable()) {
            result.add(Recommendation(repo.id, "Review repository health", health.summary(), health.riskLevel, 40))
        }
        return result.sortedByDescending { it.estimatedImpact }
    }

    fun recommendAll(items: List<Pair<RepositoryRecord, RepoHealth>>): Map<String, List<Recommendation>> {
        val result = LinkedHashMap<String, List<Recommendation>>()
        for (item in items) {
            result[item.first.id] = recommend(item.first, item.second)
        }
        return result
    }
}

class RepositoryRankingEngine {
    private val metricsEngine = RepositoryMetricsEngine()

    fun rankByEngagement(repositories: List<RepositoryRecord>): List<RepositoryRecord> {
        return repositories.sortedByDescending { it.engagementScore() }
    }

    fun rankByReleaseReadiness(repositories: List<RepositoryRecord>, referenceMillis: Long): List<Pair<RepositoryRecord, Int>> {
        val healthAnalyzer = RepositoryHealthAnalyzer()
        val result = ArrayList<Pair<RepositoryRecord, Int>>()
        for (repo in repositories) {
            val health = healthAnalyzer.analyze(repo, referenceMillis)
            val breakdown = metricsEngine.scoreBreakdown(repo, referenceMillis)
            val score = (health.score + breakdown.total) / 2
            result.add(Pair(repo, score))
        }
        return result.sortedByDescending { it.second }
    }

    fun pickMaintenanceTargets(repositories: List<RepositoryRecord>, referenceMillis: Long, limit: Int): List<RepositoryRecord> {
        val scored = ArrayList<Pair<RepositoryRecord, Int>>()
        for (repo in repositories) {
            var score = 0
            if (!repo.isActive(referenceMillis, 90)) score += 25
            if (repo.lastBuildState == BuildState.FAILED) score += 25
            if (repo.openIssues > 50) score += 20
            if (repo.pullRequestCount > 20) score += 15
            if (repo.licenseName == null) score += 10
            if (repo.description == null) score += 5
            scored.add(Pair(repo, score))
        }
        return scored.sortedByDescending { it.second }.take(limit).map { it.first }
    }

    fun similarRepositories(seed: RepositoryRecord, candidates: List<RepositoryRecord>, limit: Int): List<RepositoryRecord> {
        val scored = ArrayList<Pair<RepositoryRecord, Int>>()
        for (candidate in candidates) {
            if (candidate.id != seed.id) {
                scored.add(Pair(candidate, similarity(seed, candidate)))
            }
        }
        return scored.sortedByDescending { it.second }.take(limit).map { it.first }
    }

    private fun similarity(left: RepositoryRecord, right: RepositoryRecord): Int {
        var score = 0
        if (left.normalizedLanguage() == right.normalizedLanguage()) score += 30
        if (left.visibility == right.visibility) score += 10
        if (left.owner.normalizedLogin() == right.owner.normalizedLogin()) score += 25
        for (topic in left.topics) {
            if (right.hasTopic(topic)) {
                score += 5
            }
        }
        val starDelta = Math.abs(left.stars - right.stars)
        score += ExtendedMathUtils.clamp(30 - starDelta / 10, 0, 30)
        return ExtendedMathUtils.clamp(score, 0, 100)
    }
}
