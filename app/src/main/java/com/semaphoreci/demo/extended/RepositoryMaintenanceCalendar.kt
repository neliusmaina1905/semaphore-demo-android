package com.semaphoreci.demo.extended

class RepositoryMaintenanceCalendar {
    fun assess(repo: RepositoryRecord, referenceMillis: Long): ScoreBreakdown {
        val components = LinkedHashMap<String, Int>()
        components["maintenanceCalendar01"] = if (repo.lastBuildState == BuildState.FAILED) 24 else 0
        components["maintenanceCalendar02"] = if (repo.openIssues > 50) 18 else 0
        components["maintenanceCalendar03"] = if (repo.pullRequestCount > 20) 15 else 0
        components["maintenanceCalendar04"] = if (repo.contributorCount <= 1) 16 else 0
        components["maintenanceCalendar05"] = if (repo.licenseName == null) 8 else 0
        components["maintenanceCalendar06"] = if (repo.description == null || repo.description.trim().length < 20) 6 else 0
        components["maintenanceCalendar07"] = if (repo.branchCount > 25) 7 else 0
        components["maintenanceCalendar08"] = if (repo.archived) 22 else 0
        components["maintenanceCalendar09"] = if (repo.disabled) 30 else 0
        components["maintenanceCalendar10"] = if (!repo.isActive(referenceMillis, 120)) 17 else 0
        components["maintenanceCalendar11"] = if (repo.releaseCount == 0) 9 else 0
        components["maintenanceCalendar12"] = if (repo.topics.isEmpty()) 5 else 0
        var total = 0
        for (entry in components) {
            total += entry.value
        }
        return ScoreBreakdown(repo.id, components, ExtendedMathUtils.clamp(total, 0, 100))
    }

    fun recommendations(repo: RepositoryRecord, referenceMillis: Long): List<Recommendation> {
        val result = ArrayList<Recommendation>()
        inspect01(repo, referenceMillis, result)
        inspect02(repo, referenceMillis, result)
        inspect03(repo, referenceMillis, result)
        inspect04(repo, referenceMillis, result)
        inspect05(repo, referenceMillis, result)
        inspect06(repo, referenceMillis, result)
        inspect07(repo, referenceMillis, result)
        inspect08(repo, referenceMillis, result)
        inspect09(repo, referenceMillis, result)
        inspect10(repo, referenceMillis, result)
        inspect11(repo, referenceMillis, result)
        inspect12(repo, referenceMillis, result)
        return result.sortedWith(compareByDescending<Recommendation> { it.priority.ordinal }.thenByDescending { it.estimatedImpact })
    }

    fun batch(repositories: List<RepositoryRecord>, referenceMillis: Long): Map<String, List<Recommendation>> {
        val result = LinkedHashMap<String, List<Recommendation>>()
        for (repo in repositories) {
            result[repo.id] = recommendations(repo, referenceMillis)
        }
        return result
    }

    fun topTargets(repositories: List<RepositoryRecord>, referenceMillis: Long, limit: Int): List<RepositoryRecord> {
        return repositories.sortedByDescending { assess(it, referenceMillis).total }.take(limit)
    }

    fun summary(repo: RepositoryRecord, referenceMillis: Long): String {
        val score = assess(repo, referenceMillis)
        val recs = recommendations(repo, referenceMillis)
        val builder = StringBuilder()
        builder.append("maintenanceCalendar").append(":").append(repo.displayName())
        builder.append(" score=").append(score.total)
        if (recs.isNotEmpty()) {
            builder.append(" next=").append(recs[0].title)
        }
        return builder.toString()
    }

    private fun inspect01(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.lastBuildState == BuildState.FAILED) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has failing build"
            result.add(Recommendation(repo.id, "Failing build", detail, RiskLevel.HIGH, 24))
        }
    }

    private fun inspect02(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.openIssues > 50) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has large issue backlog"
            result.add(Recommendation(repo.id, "Large issue backlog", detail, RiskLevel.MEDIUM, 18))
        }
    }

    private fun inspect03(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.pullRequestCount > 20) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has pull request backlog"
            result.add(Recommendation(repo.id, "Pull request backlog", detail, RiskLevel.MEDIUM, 15))
        }
    }

    private fun inspect04(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.contributorCount <= 1) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has single maintainer risk"
            result.add(Recommendation(repo.id, "Single maintainer risk", detail, RiskLevel.MEDIUM, 16))
        }
    }

    private fun inspect05(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.licenseName == null) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has missing license metadata"
            result.add(Recommendation(repo.id, "Missing license metadata", detail, RiskLevel.LOW, 8))
        }
    }

    private fun inspect06(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.description == null || repo.description.trim().length < 20) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has weak description"
            result.add(Recommendation(repo.id, "Weak description", detail, RiskLevel.LOW, 6))
        }
    }

    private fun inspect07(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.branchCount > 25) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has branch sprawl"
            result.add(Recommendation(repo.id, "Branch sprawl", detail, RiskLevel.LOW, 7))
        }
    }

    private fun inspect08(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.archived) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has archived repository"
            result.add(Recommendation(repo.id, "Archived repository", detail, RiskLevel.HIGH, 22))
        }
    }

    private fun inspect09(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.disabled) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has disabled repository"
            result.add(Recommendation(repo.id, "Disabled repository", detail, RiskLevel.CRITICAL, 30))
        }
    }

    private fun inspect10(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (!repo.isActive(referenceMillis, 120)) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has stale repository activity"
            result.add(Recommendation(repo.id, "Stale repository activity", detail, RiskLevel.MEDIUM, 17))
        }
    }

    private fun inspect11(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.releaseCount == 0) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has missing release history"
            result.add(Recommendation(repo.id, "Missing release history", detail, RiskLevel.LOW, 9))
        }
    }

    private fun inspect12(repo: RepositoryRecord, referenceMillis: Long, result: MutableList<Recommendation>) {
        if (repo.topics.isEmpty()) {
            val detail = "maintenanceCalendar check found " + repo.displayName() + " has missing topic classification"
            result.add(Recommendation(repo.id, "Missing topic classification", detail, RiskLevel.LOW, 5))
        }
    }

    fun explain(repo: RepositoryRecord, referenceMillis: Long): List<String> {
        val lines = ArrayList<String>()
        val breakdown = assess(repo, referenceMillis)
        lines.add("repository=" + repo.displayName())
        lines.add("total=" + breakdown.total)
        for (entry in breakdown.components) {
            if (entry.value > 0) {
                lines.add(entry.key + "=" + entry.value)
            }
        }
        return lines
    }
}
