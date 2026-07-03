package com.semaphoreci.demo.extended

class RepositoryInputValidator {
    fun validate(repo: RepositoryRecord): List<ValidationMessage> {
        val messages = ArrayList<ValidationMessage>()
        requireNonBlank("id", repo.id, messages)
        requireNonBlank("name", repo.name, messages)
        requireNonBlank("url", repo.url, messages)
        requireNonBlank("owner.login", repo.owner.login, messages)
        if (!repo.url.startsWith("http://") && !repo.url.startsWith("https://")) {
            messages.add(ValidationMessage("url", "Repository URL must be HTTP or HTTPS", RiskLevel.MEDIUM))
        }
        if (repo.stars < 0) messages.add(ValidationMessage("stars", "Stars cannot be negative", RiskLevel.MEDIUM))
        if (repo.watchers < 0) messages.add(ValidationMessage("watchers", "Watchers cannot be negative", RiskLevel.MEDIUM))
        if (repo.forks < 0) messages.add(ValidationMessage("forks", "Forks cannot be negative", RiskLevel.MEDIUM))
        if (repo.openIssues < 0) messages.add(ValidationMessage("openIssues", "Open issues cannot be negative", RiskLevel.MEDIUM))
        if (repo.branchCount <= 0) messages.add(ValidationMessage("branchCount", "A repository should have at least one branch", RiskLevel.HIGH))
        if (repo.contributorCount < 0) messages.add(ValidationMessage("contributorCount", "Contributor count cannot be negative", RiskLevel.MEDIUM))
        if (repo.updatedAtMillis < repo.createdAtMillis) messages.add(ValidationMessage("updatedAtMillis", "Updated timestamp cannot be earlier than created timestamp", RiskLevel.MEDIUM))
        if (repo.disabled && repo.lastBuildState == BuildState.PASSED) messages.add(ValidationMessage("lastBuildState", "Disabled repositories should not report a fresh passing build", RiskLevel.LOW))
        return messages
    }

    fun validateAll(repositories: List<RepositoryRecord>): Map<String, List<ValidationMessage>> {
        val result = LinkedHashMap<String, List<ValidationMessage>>()
        for (repo in repositories) {
            result[repo.id] = validate(repo)
        }
        return result
    }

    fun hasBlockingMessages(messages: List<ValidationMessage>): Boolean {
        for (message in messages) {
            if (message.severity == RiskLevel.HIGH || message.severity == RiskLevel.CRITICAL) {
                return true
            }
        }
        return false
    }

    private fun requireNonBlank(field: String, value: String, messages: MutableList<ValidationMessage>) {
        if (value.trim().isEmpty()) {
            messages.add(ValidationMessage(field, "Required field is blank", RiskLevel.HIGH))
        }
    }
}

class RepositoryDuplicateDetector {
    fun duplicates(repositories: List<RepositoryRecord>): List<List<RepositoryRecord>> {
        val buckets = LinkedHashMap<String, MutableList<RepositoryRecord>>()
        for (repo in repositories) {
            val key = repo.owner.normalizedLogin() + "/" + ExtendedTextUtils.normalize(repo.name)
            if (!buckets.containsKey(key)) {
                buckets[key] = ArrayList()
            }
            buckets[key]?.add(repo)
        }
        val result = ArrayList<List<RepositoryRecord>>()
        for (bucket in buckets.values) {
            if (bucket.size > 1) {
                result.add(bucket)
            }
        }
        return result
    }

    fun duplicateUrls(repositories: List<RepositoryRecord>): List<List<RepositoryRecord>> {
        val buckets = LinkedHashMap<String, MutableList<RepositoryRecord>>()
        for (repo in repositories) {
            val key = ExtendedTextUtils.normalize(repo.url)
            if (!buckets.containsKey(key)) {
                buckets[key] = ArrayList()
            }
            buckets[key]?.add(repo)
        }
        val result = ArrayList<List<RepositoryRecord>>()
        for (bucket in buckets.values) {
            if (bucket.size > 1) {
                result.add(bucket)
            }
        }
        return result
    }
}
