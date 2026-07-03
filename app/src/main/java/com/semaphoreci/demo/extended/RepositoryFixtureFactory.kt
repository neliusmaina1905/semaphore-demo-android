package com.semaphoreci.demo.extended

class RepositoryFixtureFactory {
    fun repository(index: Int, referenceMillis: Long): RepositoryRecord {
        val owner = RepositoryOwner(
            login = "owner" + (index % 5),
            displayName = "Owner " + (index % 5),
            organization = if (index % 2 == 0) "Semaphore" else null,
            verified = index % 3 == 0,
            contactEmail = if (index % 4 == 0) "owner" + index + "@example.com" else null
        )
        val language = when (index % 6) {
            0 -> "Kotlin"
            1 -> "Java"
            2 -> "Swift"
            3 -> "Rust"
            4 -> "C++"
            else -> "JavaScript"
        }
        return RepositoryRecord(
            id = ExtendedTextUtils.stableId("repo", index.toString()),
            name = "repository-" + index,
            description = if (index % 5 == 0) null else "Repository fixture " + index + " for dashboard testing",
            language = language,
            url = "https://example.com/owner" + (index % 5) + "/repository-" + index,
            homepage = if (index % 3 == 0) "https://example.com/repository-" + index else null,
            owner = owner,
            visibility = if (index % 4 == 0) RepoVisibility.PRIVATE else RepoVisibility.PUBLIC,
            createdAtMillis = referenceMillis - (index + 10L) * 24L * 60L * 60L * 1000L,
            updatedAtMillis = referenceMillis - (index % 120L) * 24L * 60L * 60L * 1000L,
            watchers = index * 2,
            stars = index * 7,
            forks = index % 17,
            openIssues = index % 41,
            defaultBranch = if (index % 2 == 0) "main" else "master",
            topics = topics(index),
            archived = index % 29 == 0,
            disabled = index % 47 == 0,
            fork = index % 8 == 0,
            sizeKb = 50 + index * 12,
            licenseName = if (index % 7 == 0) null else "MIT",
            lastBuildState = buildState(index),
            branchCount = 1 + index % 12,
            pullRequestCount = index % 33,
            releaseCount = index % 9,
            contributorCount = 1 + index % 11
        )
    }

    fun repositories(count: Int, referenceMillis: Long): List<RepositoryRecord> {
        val result = ArrayList<RepositoryRecord>()
        var i = 0
        while (i < count) {
            result.add(repository(i, referenceMillis))
            i += 1
        }
        return result
    }

    fun snapshot(index: Int, referenceMillis: Long): RepositorySnapshot {
        val repo = repository(index, referenceMillis)
        return RepositorySnapshot(
            repository = repo,
            capturedAtMillis = referenceMillis,
            pipelineRuns = pipelineRuns(repo.id, index, referenceMillis),
            metrics = RepositoryMetricsEngine().metricsFor(repo, referenceMillis),
            events = events(repo.id, index, referenceMillis)
        )
    }

    fun snapshots(count: Int, referenceMillis: Long): List<RepositorySnapshot> {
        val result = ArrayList<RepositorySnapshot>()
        var i = 0
        while (i < count) {
            result.add(snapshot(i, referenceMillis))
            i += 1
        }
        return result
    }

    private fun topics(index: Int): List<String> {
        val base = arrayOf("android", "ci", "demo", "mobile", "testing", "release", "kotlin", "sample")
        val result = ArrayList<String>()
        var i = 0
        while (i < base.size) {
            if ((index + i) % 3 == 0) {
                result.add(base[i])
            }
            i += 1
        }
        return result
    }

    private fun buildState(index: Int): BuildState {
        return when (index % 7) {
            0 -> BuildState.PASSED
            1 -> BuildState.FAILED
            2 -> BuildState.RUNNING
            3 -> BuildState.QUEUED
            4 -> BuildState.CANCELED
            5 -> BuildState.BLOCKED
            else -> BuildState.UNKNOWN
        }
    }

    private fun pipelineRuns(repositoryId: String, index: Int, referenceMillis: Long): List<PipelineRun> {
        val result = ArrayList<PipelineRun>()
        var i = 0
        while (i < 5) {
            val started = referenceMillis - (i + index).toLong() * 60L * 60L * 1000L
            result.add(
                PipelineRun(
                    id = ExtendedTextUtils.stableId(repositoryId, "run", i.toString()),
                    repositoryId = repositoryId,
                    branch = if (i % 2 == 0) "main" else "feature/demo-" + i,
                    state = buildState(index + i),
                    startedAtMillis = started,
                    finishedAtMillis = started + (10L + i) * 60L * 1000L,
                    commitSha = ExtendedTextUtils.padLeft((index * 100 + i).toString(16), 8, '0'),
                    author = "developer" + (i % 3),
                    workflowName = if (i % 2 == 0) "CI" else "Release",
                    jobCount = 3 + i,
                    failedJobCount = if ((index + i) % 4 == 0) 1 else 0
                )
            )
            i += 1
        }
        return result
    }

    private fun events(repositoryId: String, index: Int, referenceMillis: Long): List<RepositoryEvent> {
        val result = ArrayList<RepositoryEvent>()
        var i = 0
        while (i < 8) {
            result.add(
                RepositoryEvent(
                    id = ExtendedTextUtils.stableId(repositoryId, "event", i.toString()),
                    repositoryId = repositoryId,
                    type = SignalType.values()[(index + i) % SignalType.values().size],
                    title = "Event " + i,
                    detail = "Repository event " + i + " for fixture " + index,
                    actor = "developer" + (i % 4),
                    occurredAtMillis = referenceMillis - (i + 1L) * 24L * 60L * 60L * 1000L,
                    severity = RiskLevel.values()[(index + i) % RiskLevel.values().size]
                )
            )
            i += 1
        }
        return result
    }
}
