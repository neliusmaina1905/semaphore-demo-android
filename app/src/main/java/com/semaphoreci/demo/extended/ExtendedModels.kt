package com.semaphoreci.demo.extended

import com.semaphoreci.demo.network.models.Repo
import java.util.Date
import java.util.Locale
import java.util.UUID


enum class RepoVisibility {
    PUBLIC,
    PRIVATE,
    INTERNAL,
    UNKNOWN
}

enum class BuildState {
    QUEUED,
    RUNNING,
    PASSED,
    FAILED,
    CANCELED,
    BLOCKED,
    UNKNOWN
}

enum class ChangeType {
    ADDED,
    REMOVED,
    UPDATED,
    UNCHANGED
}

enum class RiskLevel {
    NONE,
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
}

enum class SignalType {
    ACTIVITY,
    QUALITY,
    CI,
    SECURITY,
    MAINTENANCE,
    RELEASE,
    OWNERSHIP,
    DOCUMENTATION,
    TESTING,
    COMMUNITY
}

enum class QueryOperator {
    EQUALS,
    NOT_EQUALS,
    CONTAINS,
    GREATER_THAN,
    GREATER_OR_EQUAL,
    LESS_THAN,
    LESS_OR_EQUAL,
    EXISTS,
    MISSING
}

enum class SortDirection {
    ASCENDING,
    DESCENDING
}

enum class ReleaseDecision {
    READY,
    READY_WITH_WARNINGS,
    BLOCKED,
    NEEDS_REVIEW
}

enum class SyncStage {
    IDLE,
    PREPARING,
    FETCHING,
    VALIDATING,
    MERGING,
    PERSISTING,
    COMPLETE,
    FAILED
}

data class RepositoryOwner(
    val login: String,
    val displayName: String,
    val organization: String?,
    val verified: Boolean,
    val contactEmail: String?
) {
    fun normalizedLogin(): String {
        return login.trim().toLowerCase(Locale.US)
    }

    fun hasOrganization(): Boolean {
        return organization != null && organization.trim().isNotEmpty()
    }

    fun label(): String {
        if (displayName.trim().isNotEmpty()) {
            return displayName.trim()
        }
        return login.trim()
    }
}

data class RepositoryRecord(
    val id: String,
    val name: String,
    val description: String?,
    val language: String?,
    val url: String,
    val homepage: String?,
    val owner: RepositoryOwner,
    val visibility: RepoVisibility,
    val createdAtMillis: Long,
    val updatedAtMillis: Long,
    val watchers: Int,
    val stars: Int,
    val forks: Int,
    val openIssues: Int,
    val defaultBranch: String,
    val topics: List<String>,
    val archived: Boolean,
    val disabled: Boolean,
    val fork: Boolean,
    val sizeKb: Int,
    val licenseName: String?,
    val lastBuildState: BuildState,
    val branchCount: Int,
    val pullRequestCount: Int,
    val releaseCount: Int,
    val contributorCount: Int
) {
    fun displayName(): String {
        return owner.normalizedLogin() + "/" + name.trim()
    }

    fun isActive(referenceMillis: Long, maxInactiveDays: Int): Boolean {
        val dayMillis = 24L * 60L * 60L * 1000L
        val ageDays = (referenceMillis - updatedAtMillis) / dayMillis
        return ageDays <= maxInactiveDays
    }

    fun engagementScore(): Int {
        var score = 0
        score += watchers * 2
        score += stars * 4
        score += forks * 3
        score += contributorCount * 5
        score -= openIssues
        if (archived) {
            score -= 50
        }
        if (disabled) {
            score -= 80
        }
        return score
    }

    fun hasTopic(topic: String): Boolean {
        val normalized = topic.trim().toLowerCase(Locale.US)
        for (candidate in topics) {
            if (candidate.trim().toLowerCase(Locale.US) == normalized) {
                return true
            }
        }
        return false
    }

    fun normalizedLanguage(): String {
        return language?.trim()?.toLowerCase(Locale.US) ?: "unknown"
    }

    fun isBuildHealthy(): Boolean {
        return lastBuildState == BuildState.PASSED || lastBuildState == BuildState.UNKNOWN
    }

    fun issuePressure(): Double {
        val denominator = stars + forks + watchers + 1
        return openIssues.toDouble() / denominator.toDouble()
    }
}

data class PipelineRun(
    val id: String,
    val repositoryId: String,
    val branch: String,
    val state: BuildState,
    val startedAtMillis: Long,
    val finishedAtMillis: Long?,
    val commitSha: String,
    val author: String,
    val workflowName: String,
    val jobCount: Int,
    val failedJobCount: Int
) {
    fun durationMillis(referenceMillis: Long): Long {
        val end = finishedAtMillis ?: referenceMillis
        return if (end >= startedAtMillis) end - startedAtMillis else 0L
    }

    fun isTerminal(): Boolean {
        return state == BuildState.PASSED || state == BuildState.FAILED || state == BuildState.CANCELED
    }

    fun failedJobRatio(): Double {
        if (jobCount <= 0) {
            return 0.0
        }
        return failedJobCount.toDouble() / jobCount.toDouble()
    }
}

data class RepositorySnapshot(
    val repository: RepositoryRecord,
    val capturedAtMillis: Long,
    val pipelineRuns: List<PipelineRun>,
    val metrics: List<RepoMetric>,
    val events: List<RepositoryEvent>
) {
    fun latestRun(): PipelineRun? {
        var latest: PipelineRun? = null
        for (run in pipelineRuns) {
            if (latest == null || run.startedAtMillis > latest.startedAtMillis) {
                latest = run
            }
        }
        return latest
    }

    fun metricNamed(name: String): RepoMetric? {
        for (metric in metrics) {
            if (metric.name == name) {
                return metric
            }
        }
        return null
    }

    fun eventCount(type: SignalType): Int {
        var count = 0
        for (event in events) {
            if (event.type == type) {
                count += 1
            }
        }
        return count
    }
}

data class RepoMetric(
    val name: String,
    val value: Double,
    val weight: Double,
    val higherIsBetter: Boolean,
    val measuredAtMillis: Long
) {
    fun weightedValue(): Double {
        return value * weight
    }

    fun normalized(maximum: Double): Double {
        if (maximum <= 0.0) {
            return 0.0
        }
        val result = value / maximum
        return when {
            result < 0.0 -> 0.0
            result > 1.0 -> 1.0
            else -> result
        }
    }
}

data class RepoMetricSeries(
    val name: String,
    val points: List<RepoMetric>
) {
    fun average(): Double {
        if (points.isEmpty()) {
            return 0.0
        }
        var total = 0.0
        for (point in points) {
            total += point.value
        }
        return total / points.size.toDouble()
    }

    fun latest(): RepoMetric? {
        var latest: RepoMetric? = null
        for (point in points) {
            if (latest == null || point.measuredAtMillis > latest.measuredAtMillis) {
                latest = point
            }
        }
        return latest
    }

    fun trend(): Double {
        if (points.size < 2) {
            return 0.0
        }
        val first = points[0]
        val last = points[points.size - 1]
        return last.value - first.value
    }
}

data class RepoQueryTerm(
    val field: String,
    val operator: QueryOperator,
    val value: String?
)

data class RepoQuery(
    val terms: List<RepoQueryTerm>,
    val freeText: List<String>,
    val sortField: String?,
    val sortDirection: SortDirection,
    val limit: Int?
) {
    fun isEmpty(): Boolean {
        return terms.isEmpty() && freeText.isEmpty()
    }
}

data class RepoHealth(
    val repositoryId: String,
    val score: Int,
    val riskLevel: RiskLevel,
    val reasons: List<String>,
    val signals: List<RepoMetric>
) {
    fun isAcceptable(): Boolean {
        return riskLevel == RiskLevel.NONE || riskLevel == RiskLevel.LOW || riskLevel == RiskLevel.MEDIUM
    }

    fun summary(): String {
        val builder = StringBuilder()
        builder.append("score=").append(score)
        builder.append(", risk=").append(riskLevel.name)
        if (reasons.isNotEmpty()) {
            builder.append(", reasons=").append(reasons.joinToString("; "))
        }
        return builder.toString()
    }
}

data class RepositoryEvent(
    val id: String,
    val repositoryId: String,
    val type: SignalType,
    val title: String,
    val detail: String,
    val actor: String,
    val occurredAtMillis: Long,
    val severity: RiskLevel
) {
    fun isHighSeverity(): Boolean {
        return severity == RiskLevel.HIGH || severity == RiskLevel.CRITICAL
    }
}

data class ChangeEntry(
    val field: String,
    val changeType: ChangeType,
    val oldValue: String?,
    val newValue: String?
)

data class DiffReport(
    val repositoryId: String,
    val changes: List<ChangeEntry>,
    val comparedAtMillis: Long
) {
    fun hasChanges(): Boolean {
        for (change in changes) {
            if (change.changeType != ChangeType.UNCHANGED) {
                return true
            }
        }
        return false
    }

    fun changedFields(): List<String> {
        val result = ArrayList<String>()
        for (change in changes) {
            if (change.changeType != ChangeType.UNCHANGED) {
                result.add(change.field)
            }
        }
        return result
    }
}

data class SyncStep(
    val name: String,
    val stage: SyncStage,
    val required: Boolean,
    val estimatedMillis: Long,
    val description: String
)

data class SyncPlan(
    val repositoryId: String,
    val steps: List<SyncStep>,
    val createdAtMillis: Long
) {
    fun estimatedMillis(): Long {
        var total = 0L
        for (step in steps) {
            total += step.estimatedMillis
        }
        return total
    }

    fun requiredSteps(): List<SyncStep> {
        val result = ArrayList<SyncStep>()
        for (step in steps) {
            if (step.required) {
                result.add(step)
            }
        }
        return result
    }
}

data class SyncResult(
    val repositoryId: String,
    val stage: SyncStage,
    val successful: Boolean,
    val message: String,
    val completedSteps: List<String>,
    val failedStep: String?
)

data class ValidationMessage(
    val field: String,
    val message: String,
    val severity: RiskLevel
)

data class PolicyRule(
    val id: String,
    val title: String,
    val severity: RiskLevel,
    val enabled: Boolean,
    val field: String,
    val expected: String
)

data class PolicyViolation(
    val ruleId: String,
    val repositoryId: String,
    val message: String,
    val severity: RiskLevel
)

data class RepositoryReport(
    val title: String,
    val generatedAtMillis: Long,
    val repositoryCount: Int,
    val healthyCount: Int,
    val riskyCount: Int,
    val sections: List<String>
)

data class Recommendation(
    val repositoryId: String,
    val title: String,
    val detail: String,
    val priority: RiskLevel,
    val estimatedImpact: Int
)

data class ScoreBreakdown(
    val repositoryId: String,
    val components: Map<String, Int>,
    val total: Int
)

data class ExportRow(
    val columns: Map<String, String>
)

data class ImportIssue(
    val lineNumber: Int,
    val column: String,
    val value: String,
    val message: String
)

data class BranchRule(
    val branchPattern: String,
    val requireReviews: Boolean,
    val requiredReviewCount: Int,
    val requirePassingCi: Boolean,
    val allowForcePush: Boolean,
    val requireSignedCommits: Boolean
)

data class ReleaseGateResult(
    val repositoryId: String,
    val decision: ReleaseDecision,
    val blockers: List<String>,
    val warnings: List<String>
)

object RepositoryRecordAdapter {
    fun fromNetworkRepo(repo: Repo, ownerName: String): RepositoryRecord {
        val owner = RepositoryOwner(
            login = ownerName,
            displayName = ownerName,
            organization = null,
            verified = false,
            contactEmail = null
        )
        return RepositoryRecord(
            id = UUID.nameUUIDFromBytes(repo.htmlUrl.toByteArray()).toString(),
            name = repo.name,
            description = repo.description,
            language = repo.language,
            url = repo.htmlUrl,
            homepage = repo.homepage,
            owner = owner,
            visibility = RepoVisibility.PUBLIC,
            createdAtMillis = repo.createdAt.time,
            updatedAtMillis = repo.updatedAt.time,
            watchers = repo.watchersCount,
            stars = repo.stargazersCount,
            forks = repo.forksCount,
            openIssues = repo.openIssuesCount,
            defaultBranch = "master",
            topics = emptyList(),
            archived = false,
            disabled = false,
            fork = false,
            sizeKb = 0,
            licenseName = null,
            lastBuildState = BuildState.UNKNOWN,
            branchCount = 1,
            pullRequestCount = 0,
            releaseCount = 0,
            contributorCount = 1
        )
    }
}
