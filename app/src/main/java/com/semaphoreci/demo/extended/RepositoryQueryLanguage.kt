package com.semaphoreci.demo.extended

import java.util.Locale

class RepositoryQueryTokenizer {
    fun tokenize(input: String): List<String> {
        val result = ArrayList<String>()
        val current = StringBuilder()
        var quoted = false
        var escaped = false
        for (ch in input) {
            if (escaped) {
                current.append(ch)
                escaped = false
            } else if (ch == '\\') {
                escaped = true
            } else if (ch == '"') {
                quoted = !quoted
            } else if (ch.isWhitespace() && !quoted) {
                flush(current, result)
            } else if ((ch == ':' || ch == '>' || ch == '<' || ch == '=' || ch == '!') && !quoted) {
                flush(current, result)
                result.add(ch.toString())
            } else {
                current.append(ch)
            }
        }
        flush(current, result)
        return mergeOperators(result)
    }

    private fun flush(current: StringBuilder, result: MutableList<String>) {
        if (current.isNotEmpty()) {
            result.add(current.toString())
            current.setLength(0)
        }
    }

    private fun mergeOperators(tokens: List<String>): List<String> {
        val result = ArrayList<String>()
        var i = 0
        while (i < tokens.size) {
            if (i + 1 < tokens.size) {
                val pair = tokens[i] + tokens[i + 1]
                if (pair == ">=" || pair == "<=" || pair == "!=" || pair == "==") {
                    result.add(pair)
                    i += 2
                    continue
                }
            }
            result.add(tokens[i])
            i += 1
        }
        return result
    }
}

class RepositoryQueryParser {
    private val tokenizer = RepositoryQueryTokenizer()

    fun parse(input: String): RepoQuery {
        val tokens = tokenizer.tokenize(input)
        val terms = ArrayList<RepoQueryTerm>()
        val freeText = ArrayList<String>()
        var sortField: String? = null
        var sortDirection = SortDirection.DESCENDING
        var limit: Int? = null
        var i = 0
        while (i < tokens.size) {
            val token = tokens[i]
            if (token.equals("sort", true) && i + 2 < tokens.size && tokens[i + 1] == ":") {
                sortField = tokens[i + 2]
                i += 3
            } else if (token.equals("asc", true)) {
                sortDirection = SortDirection.ASCENDING
                i += 1
            } else if (token.equals("desc", true)) {
                sortDirection = SortDirection.DESCENDING
                i += 1
            } else if (token.equals("limit", true) && i + 2 < tokens.size && tokens[i + 1] == ":") {
                limit = ExtendedMathUtils.clamp(ExtendedTextUtils.safeInt(tokens[i + 2], 50), 1, 500)
                i += 3
            } else if (i + 2 < tokens.size && isOperator(tokens[i + 1])) {
                terms.add(RepoQueryTerm(token, mapOperator(tokens[i + 1]), tokens[i + 2]))
                i += 3
            } else if (i + 1 < tokens.size && tokens[i + 1] == ":") {
                terms.add(RepoQueryTerm(token, QueryOperator.CONTAINS, if (i + 2 < tokens.size) tokens[i + 2] else null))
                i += if (i + 2 < tokens.size) 3 else 2
            } else {
                freeText.add(token)
                i += 1
            }
        }
        return RepoQuery(terms, freeText, sortField, sortDirection, limit)
    }

    private fun isOperator(token: String): Boolean {
        return token == ":" || token == ">" || token == "<" || token == ">=" || token == "<=" || token == "!=" || token == "=="
    }

    private fun mapOperator(token: String): QueryOperator {
        return when (token) {
            ":" -> QueryOperator.CONTAINS
            ">" -> QueryOperator.GREATER_THAN
            "<" -> QueryOperator.LESS_THAN
            ">=" -> QueryOperator.GREATER_OR_EQUAL
            "<=" -> QueryOperator.LESS_OR_EQUAL
            "!=" -> QueryOperator.NOT_EQUALS
            "==" -> QueryOperator.EQUALS
            else -> QueryOperator.CONTAINS
        }
    }
}

class RepositoryFilterEngine {
    fun filter(repositories: List<RepositoryRecord>, query: RepoQuery): List<RepositoryRecord> {
        val matches = ArrayList<RepositoryRecord>()
        for (repo in repositories) {
            if (matches(repo, query)) {
                matches.add(repo)
            }
        }
        val sorted = sort(matches, query.sortField, query.sortDirection)
        val limit = query.limit
        if (limit != null && sorted.size > limit) {
            return sorted.subList(0, limit)
        }
        return sorted
    }

    fun matches(repo: RepositoryRecord, query: RepoQuery): Boolean {
        for (term in query.terms) {
            if (!matchesTerm(repo, term)) {
                return false
            }
        }
        if (query.freeText.isNotEmpty()) {
            val haystack = listOf(
                repo.name,
                repo.description ?: "",
                repo.language ?: "",
                repo.owner.login,
                repo.topics.joinToString(" ")
            ).joinToString(" ").toLowerCase(Locale.US)
            for (token in query.freeText) {
                if (!haystack.contains(token.toLowerCase(Locale.US))) {
                    return false
                }
            }
        }
        return true
    }

    private fun matchesTerm(repo: RepositoryRecord, term: RepoQueryTerm): Boolean {
        val fieldValue = field(repo, term.field)
        val value = term.value ?: ""
        return when (term.operator) {
            QueryOperator.EQUALS -> ExtendedTextUtils.normalize(fieldValue) == ExtendedTextUtils.normalize(value)
            QueryOperator.NOT_EQUALS -> ExtendedTextUtils.normalize(fieldValue) != ExtendedTextUtils.normalize(value)
            QueryOperator.CONTAINS -> ExtendedTextUtils.normalize(fieldValue).contains(ExtendedTextUtils.normalize(value))
            QueryOperator.GREATER_THAN -> ExtendedTextUtils.safeDouble(fieldValue, 0.0) > ExtendedTextUtils.safeDouble(value, 0.0)
            QueryOperator.GREATER_OR_EQUAL -> ExtendedTextUtils.safeDouble(fieldValue, 0.0) >= ExtendedTextUtils.safeDouble(value, 0.0)
            QueryOperator.LESS_THAN -> ExtendedTextUtils.safeDouble(fieldValue, 0.0) < ExtendedTextUtils.safeDouble(value, 0.0)
            QueryOperator.LESS_OR_EQUAL -> ExtendedTextUtils.safeDouble(fieldValue, 0.0) <= ExtendedTextUtils.safeDouble(value, 0.0)
            QueryOperator.EXISTS -> fieldValue != null && fieldValue.isNotEmpty()
            QueryOperator.MISSING -> fieldValue == null || fieldValue.isEmpty()
        }
    }

    private fun field(repo: RepositoryRecord, field: String): String? {
        return when (field.toLowerCase(Locale.US)) {
            "id" -> repo.id
            "name" -> repo.name
            "description" -> repo.description
            "language" -> repo.language
            "url" -> repo.url
            "homepage" -> repo.homepage
            "owner" -> repo.owner.login
            "visibility" -> repo.visibility.name
            "watchers" -> repo.watchers.toString()
            "stars" -> repo.stars.toString()
            "forks" -> repo.forks.toString()
            "issues" -> repo.openIssues.toString()
            "branch" -> repo.defaultBranch
            "archived" -> repo.archived.toString()
            "disabled" -> repo.disabled.toString()
            "fork" -> repo.fork.toString()
            "size" -> repo.sizeKb.toString()
            "license" -> repo.licenseName
            "build" -> repo.lastBuildState.name
            "branches" -> repo.branchCount.toString()
            "prs" -> repo.pullRequestCount.toString()
            "releases" -> repo.releaseCount.toString()
            "contributors" -> repo.contributorCount.toString()
            "topics" -> repo.topics.joinToString(" ")
            else -> null
        }
    }

    private fun sort(repositories: List<RepositoryRecord>, field: String?, direction: SortDirection): List<RepositoryRecord> {
        val sorted = when (field?.toLowerCase(Locale.US)) {
            "name" -> repositories.sortedBy { it.name.toLowerCase(Locale.US) }
            "stars" -> repositories.sortedBy { it.stars }
            "forks" -> repositories.sortedBy { it.forks }
            "issues" -> repositories.sortedBy { it.openIssues }
            "updated" -> repositories.sortedBy { it.updatedAtMillis }
            "created" -> repositories.sortedBy { it.createdAtMillis }
            "score" -> repositories.sortedBy { it.engagementScore() }
            else -> repositories.sortedBy { it.name.toLowerCase(Locale.US) }
        }
        return if (direction == SortDirection.DESCENDING) sorted.reversed() else sorted
    }
}
