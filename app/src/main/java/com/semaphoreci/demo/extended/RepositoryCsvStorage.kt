package com.semaphoreci.demo.extended

class RepositoryCsvExporter {
    fun export(repositories: List<RepositoryRecord>): String {
        val columns = listOf(
            "id", "name", "description", "language", "url", "homepage", "owner", "visibility",
            "createdAtMillis", "updatedAtMillis", "watchers", "stars", "forks", "openIssues",
            "defaultBranch", "topics", "archived", "disabled", "fork", "sizeKb", "licenseName",
            "lastBuildState", "branchCount", "pullRequestCount", "releaseCount", "contributorCount"
        )
        val builder = StringBuilder()
        builder.append(columns.joinToString(",")).append("\n")
        for (repo in repositories) {
            builder.append(row(repo, columns).joinToString(",") { ExtendedTextUtils.escapeCsv(it) }).append("\n")
        }
        return builder.toString()
    }

    private fun row(repo: RepositoryRecord, columns: List<String>): List<String> {
        val values = ArrayList<String>()
        for (column in columns) {
            values.add(value(repo, column) ?: "")
        }
        return values
    }

    private fun value(repo: RepositoryRecord, column: String): String? {
        return when (column) {
            "id" -> repo.id
            "name" -> repo.name
            "description" -> repo.description
            "language" -> repo.language
            "url" -> repo.url
            "homepage" -> repo.homepage
            "owner" -> repo.owner.login
            "visibility" -> repo.visibility.name
            "createdAtMillis" -> repo.createdAtMillis.toString()
            "updatedAtMillis" -> repo.updatedAtMillis.toString()
            "watchers" -> repo.watchers.toString()
            "stars" -> repo.stars.toString()
            "forks" -> repo.forks.toString()
            "openIssues" -> repo.openIssues.toString()
            "defaultBranch" -> repo.defaultBranch
            "topics" -> repo.topics.joinToString(";")
            "archived" -> repo.archived.toString()
            "disabled" -> repo.disabled.toString()
            "fork" -> repo.fork.toString()
            "sizeKb" -> repo.sizeKb.toString()
            "licenseName" -> repo.licenseName
            "lastBuildState" -> repo.lastBuildState.name
            "branchCount" -> repo.branchCount.toString()
            "pullRequestCount" -> repo.pullRequestCount.toString()
            "releaseCount" -> repo.releaseCount.toString()
            "contributorCount" -> repo.contributorCount.toString()
            else -> null
        }
    }
}

class RepositoryCsvImporter {
    fun import(text: String): Pair<List<RepositoryRecord>, List<ImportIssue>> {
        val records = ArrayList<RepositoryRecord>()
        val issues = ArrayList<ImportIssue>()
        val lines = text.split('\n')
        if (lines.isEmpty() || lines[0].trim().isEmpty()) {
            issues.add(ImportIssue(1, "header", "", "CSV header is missing"))
            return Pair(records, issues)
        }
        val header = ExtendedTextUtils.splitCsvLine(lines[0])
        var index = 1
        while (index < lines.size) {
            val line = lines[index]
            if (line.trim().isNotEmpty()) {
                val values = ExtendedTextUtils.splitCsvLine(line)
                val map = LinkedHashMap<String, String>()
                var c = 0
                while (c < header.size) {
                    map[header[c]] = if (c < values.size) values[c] else ""
                    c += 1
                }
                val record = buildRecord(index + 1, map, issues)
                if (record != null) {
                    records.add(record)
                }
            }
            index += 1
        }
        return Pair(records, issues)
    }

    private fun buildRecord(lineNumber: Int, map: Map<String, String>, issues: MutableList<ImportIssue>): RepositoryRecord? {
        val id = required(lineNumber, map, "id", issues)
        val name = required(lineNumber, map, "name", issues)
        val url = required(lineNumber, map, "url", issues)
        val ownerName = required(lineNumber, map, "owner", issues)
        if (id == null || name == null || url == null || ownerName == null) {
            return null
        }
        val owner = RepositoryOwner(ownerName, ownerName, null, false, null)
        return RepositoryRecord(
            id = id,
            name = name,
            description = nullable(map["description"]),
            language = nullable(map["language"]),
            url = url,
            homepage = nullable(map["homepage"]),
            owner = owner,
            visibility = enumValue(map["visibility"], RepoVisibility.UNKNOWN),
            createdAtMillis = ExtendedTextUtils.safeLong(map["createdAtMillis"], 0L),
            updatedAtMillis = ExtendedTextUtils.safeLong(map["updatedAtMillis"], 0L),
            watchers = ExtendedTextUtils.safeInt(map["watchers"], 0),
            stars = ExtendedTextUtils.safeInt(map["stars"], 0),
            forks = ExtendedTextUtils.safeInt(map["forks"], 0),
            openIssues = ExtendedTextUtils.safeInt(map["openIssues"], 0),
            defaultBranch = map["defaultBranch"] ?: "main",
            topics = splitTopics(map["topics"]),
            archived = map["archived"].toBoolean(),
            disabled = map["disabled"].toBoolean(),
            fork = map["fork"].toBoolean(),
            sizeKb = ExtendedTextUtils.safeInt(map["sizeKb"], 0),
            licenseName = nullable(map["licenseName"]),
            lastBuildState = enumValue(map["lastBuildState"], BuildState.UNKNOWN),
            branchCount = ExtendedTextUtils.safeInt(map["branchCount"], 1),
            pullRequestCount = ExtendedTextUtils.safeInt(map["pullRequestCount"], 0),
            releaseCount = ExtendedTextUtils.safeInt(map["releaseCount"], 0),
            contributorCount = ExtendedTextUtils.safeInt(map["contributorCount"], 1)
        )
    }

    private fun required(lineNumber: Int, map: Map<String, String>, column: String, issues: MutableList<ImportIssue>): String? {
        val value = map[column]
        if (value == null || value.trim().isEmpty()) {
            issues.add(ImportIssue(lineNumber, column, value ?: "", "Required column is missing"))
            return null
        }
        return value
    }

    private fun nullable(value: String?): String? {
        if (value == null || value.trim().isEmpty()) {
            return null
        }
        return value
    }

    private fun splitTopics(value: String?): List<String> {
        if (value == null || value.trim().isEmpty()) {
            return emptyList()
        }
        return value.split(';').map { it.trim() }.filter { it.isNotEmpty() }
    }

    private inline fun <reified T : Enum<T>> enumValue(value: String?, defaultValue: T): T {
        if (value == null) {
            return defaultValue
        }
        return try {
            java.lang.Enum.valueOf(T::class.java, value)
        } catch (error: IllegalArgumentException) {
            defaultValue
        }
    }
}
