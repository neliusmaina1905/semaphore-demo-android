package com.semaphoreci.demo.extended

class RepositoryPolicyEngine(private val rules: List<PolicyRule>) {
    fun evaluate(repo: RepositoryRecord): List<PolicyViolation> {
        val violations = ArrayList<PolicyViolation>()
        for (rule in rules) {
            if (rule.enabled && violates(repo, rule)) {
                violations.add(
                    PolicyViolation(
                        ruleId = rule.id,
                        repositoryId = repo.id,
                        message = rule.title + " expected " + rule.expected,
                        severity = rule.severity
                    )
                )
            }
        }
        return violations
    }

    fun evaluateAll(repositories: List<RepositoryRecord>): Map<String, List<PolicyViolation>> {
        val result = LinkedHashMap<String, List<PolicyViolation>>()
        for (repo in repositories) {
            result[repo.id] = evaluate(repo)
        }
        return result
    }

    fun passing(repo: RepositoryRecord): Boolean {
        return evaluate(repo).isEmpty()
    }

    private fun violates(repo: RepositoryRecord, rule: PolicyRule): Boolean {
        val actual = field(repo, rule.field)
        val expected = rule.expected
        return when (rule.field) {
            "license" -> actual == null || actual.trim().isEmpty()
            "build" -> actual != expected
            "visibility" -> actual != expected
            "ownerVerified" -> actual != expected
            "defaultBranch" -> actual != expected
            "description" -> actual == null || actual.trim().length < ExtendedTextUtils.safeInt(expected, 1)
            "minimumStars" -> ExtendedTextUtils.safeInt(actual, 0) < ExtendedTextUtils.safeInt(expected, 0)
            "maximumIssues" -> ExtendedTextUtils.safeInt(actual, 0) > ExtendedTextUtils.safeInt(expected, 0)
            else -> actual != expected
        }
    }

    private fun field(repo: RepositoryRecord, field: String): String? {
        return when (field) {
            "license" -> repo.licenseName
            "build" -> repo.lastBuildState.name
            "visibility" -> repo.visibility.name
            "ownerVerified" -> repo.owner.verified.toString()
            "defaultBranch" -> repo.defaultBranch
            "description" -> repo.description
            "minimumStars" -> repo.stars.toString()
            "maximumIssues" -> repo.openIssues.toString()
            else -> null
        }
    }
}

object DefaultRepositoryPolicies {
    fun strict(): List<PolicyRule> {
        val rules = ArrayList<PolicyRule>()
        rules.add(PolicyRule("license-required", "Repository must declare a license", RiskLevel.MEDIUM, true, "license", "present"))
        rules.add(PolicyRule("passing-build", "Repository must have a passing build", RiskLevel.HIGH, true, "build", BuildState.PASSED.name))
        rules.add(PolicyRule("verified-owner", "Repository owner should be verified", RiskLevel.LOW, true, "ownerVerified", "true"))
        rules.add(PolicyRule("main-branch", "Repository should use main as default branch", RiskLevel.LOW, true, "defaultBranch", "main"))
        rules.add(PolicyRule("description-length", "Repository description should be useful", RiskLevel.LOW, true, "description", "20"))
        rules.add(PolicyRule("issue-ceiling", "Repository should not have excessive open issues", RiskLevel.MEDIUM, true, "maximumIssues", "100"))
        return rules
    }

    fun relaxed(): List<PolicyRule> {
        val rules = ArrayList<PolicyRule>()
        rules.add(PolicyRule("license-required", "Repository should declare a license", RiskLevel.LOW, true, "license", "present"))
        rules.add(PolicyRule("description-length", "Repository description should be useful", RiskLevel.LOW, true, "description", "10"))
        rules.add(PolicyRule("issue-ceiling", "Repository should not have excessive open issues", RiskLevel.LOW, true, "maximumIssues", "250"))
        return rules
    }
}

class BranchProtectionEvaluator {
    fun evaluate(repo: RepositoryRecord, rule: BranchRule): List<PolicyViolation> {
        val violations = ArrayList<PolicyViolation>()
        if (!branchMatches(repo.defaultBranch, rule.branchPattern)) {
            violations.add(PolicyViolation("branch-pattern", repo.id, "default branch does not match protected branch pattern", RiskLevel.LOW))
        }
        if (rule.requireReviews && rule.requiredReviewCount <= 0) {
            violations.add(PolicyViolation("reviews-count", repo.id, "review rule requires a positive review count", RiskLevel.MEDIUM))
        }
        if (rule.requirePassingCi && repo.lastBuildState == BuildState.FAILED) {
            violations.add(PolicyViolation("passing-ci", repo.id, "branch protection requires passing CI", RiskLevel.HIGH))
        }
        if (rule.allowForcePush) {
            violations.add(PolicyViolation("force-push", repo.id, "force push is allowed on a protected branch", RiskLevel.HIGH))
        }
        if (!rule.requireSignedCommits && repo.visibility != RepoVisibility.PRIVATE) {
            violations.add(PolicyViolation("signed-commits", repo.id, "public repositories should require signed commits", RiskLevel.MEDIUM))
        }
        return violations
    }

    private fun branchMatches(branch: String, pattern: String): Boolean {
        if (pattern == "*") {
            return true
        }
        if (pattern.endsWith("/*")) {
            val prefix = pattern.substring(0, pattern.length - 1)
            return branch.startsWith(prefix)
        }
        return branch == pattern
    }
}

class ReleaseReadinessGate {
    fun evaluate(repo: RepositoryRecord, health: RepoHealth, violations: List<PolicyViolation>): ReleaseGateResult {
        val blockers = ArrayList<String>()
        val warnings = ArrayList<String>()
        if (repo.lastBuildState == BuildState.FAILED) {
            blockers.add("latest build failed")
        }
        if (repo.disabled) {
            blockers.add("repository is disabled")
        }
        if (repo.archived) {
            blockers.add("repository is archived")
        }
        if (health.riskLevel == RiskLevel.CRITICAL) {
            blockers.add("repository health is critical")
        } else if (health.riskLevel == RiskLevel.HIGH) {
            warnings.add("repository health is high risk")
        }
        for (violation in violations) {
            if (violation.severity == RiskLevel.CRITICAL || violation.severity == RiskLevel.HIGH) {
                blockers.add(violation.message)
            } else {
                warnings.add(violation.message)
            }
        }
        val decision = when {
            blockers.isNotEmpty() -> ReleaseDecision.BLOCKED
            warnings.isNotEmpty() -> ReleaseDecision.READY_WITH_WARNINGS
            health.riskLevel == RiskLevel.MEDIUM -> ReleaseDecision.NEEDS_REVIEW
            else -> ReleaseDecision.READY
        }
        return ReleaseGateResult(repo.id, decision, blockers, warnings)
    }
}
