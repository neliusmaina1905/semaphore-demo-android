package com.semaphoreci.demo.extended

class RepositorySyncPlanner {
    fun plan(repo: RepositoryRecord, referenceMillis: Long): SyncPlan {
        val steps = ArrayList<SyncStep>()
        steps.add(SyncStep("load-local-record", SyncStage.PREPARING, true, 40L, "Read cached repository metadata"))
        steps.add(SyncStep("fetch-remote-record", SyncStage.FETCHING, true, 180L, "Fetch repository metadata from remote source"))
        if (!repo.isActive(referenceMillis, 30)) {
            steps.add(SyncStep("fetch-activity-page", SyncStage.FETCHING, true, 220L, "Fetch recent events for stale repository"))
        }
        if (repo.lastBuildState == BuildState.FAILED || repo.lastBuildState == BuildState.UNKNOWN) {
            steps.add(SyncStep("fetch-ci-runs", SyncStage.FETCHING, true, 160L, "Fetch CI runs for build status reconciliation"))
        }
        if (repo.openIssues > 0) {
            steps.add(SyncStep("fetch-issue-summary", SyncStage.FETCHING, false, 140L, "Refresh issue summary and triage counts"))
        }
        if (repo.pullRequestCount > 0) {
            steps.add(SyncStep("fetch-pull-requests", SyncStage.FETCHING, false, 130L, "Refresh open pull requests"))
        }
        steps.add(SyncStep("validate-record", SyncStage.VALIDATING, true, 60L, "Validate repository fields"))
        steps.add(SyncStep("merge-record", SyncStage.MERGING, true, 90L, "Merge remote data into local model"))
        steps.add(SyncStep("persist-record", SyncStage.PERSISTING, true, 75L, "Persist repository snapshot"))
        return SyncPlan(repo.id, steps, referenceMillis)
    }

    fun batchPlan(repositories: List<RepositoryRecord>, referenceMillis: Long): List<SyncPlan> {
        val plans = ArrayList<SyncPlan>()
        for (repo in repositories) {
            plans.add(plan(repo, referenceMillis))
        }
        return plans.sortedByDescending { it.estimatedMillis() }
    }

    fun estimateBatchMillis(plans: List<SyncPlan>, parallelism: Int): Long {
        if (plans.isEmpty()) {
            return 0L
        }
        val workers = ArrayList<Long>()
        val count = if (parallelism <= 0) 1 else parallelism
        var i = 0
        while (i < count) {
            workers.add(0L)
            i += 1
        }
        for (plan in plans.sortedByDescending { it.estimatedMillis() }) {
            var smallestIndex = 0
            var smallestValue = workers[0]
            var workerIndex = 1
            while (workerIndex < workers.size) {
                if (workers[workerIndex] < smallestValue) {
                    smallestValue = workers[workerIndex]
                    smallestIndex = workerIndex
                }
                workerIndex += 1
            }
            workers[smallestIndex] = workers[smallestIndex] + plan.estimatedMillis()
        }
        var maximum = 0L
        for (worker in workers) {
            if (worker > maximum) {
                maximum = worker
            }
        }
        return maximum
    }
}

class RepositorySyncStateMachine {
    private var stage = SyncStage.IDLE
    private val completed = ArrayList<String>()
    private var failedStep: String? = null

    fun start() {
        stage = SyncStage.PREPARING
        completed.clear()
        failedStep = null
    }

    fun advance(step: SyncStep, success: Boolean) {
        if (!success) {
            stage = SyncStage.FAILED
            failedStep = step.name
            return
        }
        completed.add(step.name)
        stage = step.stage
    }

    fun complete() {
        stage = SyncStage.COMPLETE
    }

    fun result(repositoryId: String): SyncResult {
        return SyncResult(
            repositoryId = repositoryId,
            stage = stage,
            successful = stage == SyncStage.COMPLETE,
            message = messageForStage(stage),
            completedSteps = ArrayList(completed),
            failedStep = failedStep
        )
    }

    fun runPlan(plan: SyncPlan, failingStepName: String? = null): SyncResult {
        start()
        for (step in plan.steps) {
            if (failingStepName != null && failingStepName == step.name) {
                advance(step, false)
                return result(plan.repositoryId)
            }
            advance(step, true)
        }
        complete()
        return result(plan.repositoryId)
    }

    private fun messageForStage(stage: SyncStage): String {
        return when (stage) {
            SyncStage.IDLE -> "sync has not started"
            SyncStage.PREPARING -> "sync is preparing inputs"
            SyncStage.FETCHING -> "sync is fetching remote data"
            SyncStage.VALIDATING -> "sync is validating merged fields"
            SyncStage.MERGING -> "sync is merging records"
            SyncStage.PERSISTING -> "sync is persisting snapshots"
            SyncStage.COMPLETE -> "sync completed successfully"
            SyncStage.FAILED -> "sync failed"
        }
    }
}

class SyncBackoffPolicy(
    private val initialDelayMillis: Long,
    private val maximumDelayMillis: Long,
    private val multiplier: Double
) {
    fun delayForAttempt(attempt: Int): Long {
        if (attempt <= 0) {
            return 0L
        }
        var delay = initialDelayMillis.toDouble()
        var i = 1
        while (i < attempt) {
            delay *= multiplier
            if (delay > maximumDelayMillis.toDouble()) {
                delay = maximumDelayMillis.toDouble()
                break
            }
            i += 1
        }
        return delay.toLong()
    }

    fun schedule(maxAttempts: Int): List<Long> {
        val result = ArrayList<Long>()
        var attempt = 1
        while (attempt <= maxAttempts) {
            result.add(delayForAttempt(attempt))
            attempt += 1
        }
        return result
    }
}
