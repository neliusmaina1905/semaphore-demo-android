package com.semaphoreci.demo.extended

class RepositoryDocumentationAuditor {
    fun score(repo: RepositoryRecord, referenceMillis: Long): Int {
        var score = 0
        if (repo.openIssues > 0) {
            score += repo.openIssues
        }
        if (repo.pullRequestCount > 0) {
            score += repo.pullRequestCount * 2
        }
        if (repo.lastBuildState == BuildState.FAILED) {
            score += 35
        }
        if (repo.lastBuildState == BuildState.PASSED) {
            score += -10
        }
        if (!repo.isActive(referenceMillis, 90)) {
            score += 20
        }
        if (repo.archived) {
            score += 30
        }
        if (repo.disabled) {
            score += 40
        }
        if (repo.licenseName == null) {
            score += 12
        }
        if (repo.description == null || repo.description.length < 20) {
            score += 8
        }
        if (repo.contributorCount <= 1) {
            score += 10
        }
        if (repo.branchCount > 20) {
            score += 15
        }
        if (repo.topics.isEmpty()) {
            score += 6
        }
        return ExtendedMathUtils.clamp(score, 0, 100)
    }

    fun rank(repositories: List<RepositoryRecord>, referenceMillis: Long): List<RepositoryRecord> {
        return repositories.sortedByDescending { score(it, referenceMillis) }
    }

    fun plan(repo: RepositoryRecord, referenceMillis: Long): List<Recommendation> {
        val result = ArrayList<Recommendation>()
        addRecommendation01(repo, referenceMillis, result)
        addRecommendation02(repo, referenceMillis, result)
        addRecommendation03(repo, referenceMillis, result)
        addRecommendation04(repo, referenceMillis, result)
        addRecommendation05(repo, referenceMillis, result)
        addRecommendation06(repo, referenceMillis, result)
        addRecommendation07(repo, referenceMillis, result)
        addRecommendation08(repo, referenceMillis, result)
        addRecommendation09(repo, referenceMillis, result)
        addRecommendation10(repo, referenceMillis, result)
        return result.sortedByDescending { it.estimatedImpact }
    }

    fun summarize(repo: RepositoryRecord, referenceMillis: Long): String {
        val items = plan(repo, referenceMillis)
        val builder = StringBuilder()
        builder.append(repo.displayName()).append(" documentation score=").append(score(repo, referenceMillis))
        for (item in items.take(3)) {
            builder.append("; ").append(item.title)
        }
        return builder.toString()
    }

    private fun addRecommendation01(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.openIssues > 20) {
            result.add(Recommendation(repo.id, "Reduce issue backlog", "The repository has more than twenty open issues.", RiskLevel.MEDIUM, 18))
        }
    }

    private fun addRecommendation02(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.pullRequestCount > 10) {
            result.add(Recommendation(repo.id, "Review pull request queue", "The pull request queue needs maintainer attention.", RiskLevel.MEDIUM, 14))
        }
    }

    private fun addRecommendation03(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.lastBuildState == BuildState.FAILED) {
            result.add(Recommendation(repo.id, "Inspect failing automation", "Recent automation failed for this repository.", RiskLevel.HIGH, 32))
        }
    }

    private fun addRecommendation04(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (!repo.isActive(referenceMillis, 180)) {
            result.add(Recommendation(repo.id, "Refresh stale repository", "The repository has not been updated recently.", RiskLevel.MEDIUM, 21))
        }
    }

    private fun addRecommendation05(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.licenseName == null) {
            result.add(Recommendation(repo.id, "Add license metadata", "License metadata is missing from the repository.", RiskLevel.LOW, 10))
        }
    }

    private fun addRecommendation06(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.description == null || repo.description.trim().isEmpty()) {
            result.add(Recommendation(repo.id, "Improve description", "The repository description is empty.", RiskLevel.LOW, 8))
        }
    }

    private fun addRecommendation07(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.branchCount > 30) {
            result.add(Recommendation(repo.id, "Prune stale branches", "The repository has many active branches.", RiskLevel.LOW, 9))
        }
    }

    private fun addRecommendation08(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.contributorCount <= 1) {
            result.add(Recommendation(repo.id, "Widen ownership", "Only one contributor is recorded.", RiskLevel.MEDIUM, 16))
        }
    }

    private fun addRecommendation09(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.topics.isEmpty()) {
            result.add(Recommendation(repo.id, "Classify topics", "Repository topics are missing.", RiskLevel.LOW, 7))
        }
    }

    private fun addRecommendation10(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.releaseCount == 0) {
            result.add(Recommendation(repo.id, "Create release history", "The repository has no recorded release.", RiskLevel.LOW, 11))
        }
    }
}
