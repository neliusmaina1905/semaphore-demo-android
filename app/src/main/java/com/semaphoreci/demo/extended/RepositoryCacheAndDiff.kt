package com.semaphoreci.demo.extended

class RepositoryCache(private val clock: () -> Long) {
    private val records = LinkedHashMap<String, RepositoryRecord>()
    private val snapshots = LinkedHashMap<String, RepositorySnapshot>()
    private val touchedAt = LinkedHashMap<String, Long>()

    fun put(record: RepositoryRecord) {
        records[record.id] = record
        touchedAt[record.id] = clock()
    }

    fun putAll(items: List<RepositoryRecord>) {
        for (item in items) {
            put(item)
        }
    }

    fun get(id: String): RepositoryRecord? {
        val record = records[id]
        if (record != null) {
            touchedAt[id] = clock()
        }
        return record
    }

    fun remove(id: String): RepositoryRecord? {
        touchedAt.remove(id)
        snapshots.remove(id)
        return records.remove(id)
    }

    fun all(): List<RepositoryRecord> {
        return ArrayList(records.values)
    }

    fun size(): Int {
        return records.size
    }

    fun clear() {
        records.clear()
        snapshots.clear()
        touchedAt.clear()
    }

    fun putSnapshot(snapshot: RepositorySnapshot) {
        snapshots[snapshot.repository.id] = snapshot
        put(snapshot.repository)
    }

    fun snapshot(id: String): RepositorySnapshot? {
        return snapshots[id]
    }

    fun evictInactive(maxAgeMillis: Long): Int {
        val now = clock()
        val toRemove = ArrayList<String>()
        for (entry in touchedAt) {
            if (now - entry.value > maxAgeMillis) {
                toRemove.add(entry.key)
            }
        }
        for (id in toRemove) {
            remove(id)
        }
        return toRemove.size
    }

    fun query(input: String): List<RepositoryRecord> {
        val parser = RepositoryQueryParser()
        val engine = RepositoryFilterEngine()
        return engine.filter(all(), parser.parse(input))
    }
}

class RepositoryDiffEngine {
    fun diff(old: RepositoryRecord, new: RepositoryRecord, comparedAtMillis: Long): DiffReport {
        val changes = ArrayList<ChangeEntry>()
        compare("name", old.name, new.name, changes)
        compare("description", old.description, new.description, changes)
        compare("language", old.language, new.language, changes)
        compare("url", old.url, new.url, changes)
        compare("homepage", old.homepage, new.homepage, changes)
        compare("owner", old.owner.login, new.owner.login, changes)
        compare("visibility", old.visibility.name, new.visibility.name, changes)
        compare("watchers", old.watchers.toString(), new.watchers.toString(), changes)
        compare("stars", old.stars.toString(), new.stars.toString(), changes)
        compare("forks", old.forks.toString(), new.forks.toString(), changes)
        compare("openIssues", old.openIssues.toString(), new.openIssues.toString(), changes)
        compare("defaultBranch", old.defaultBranch, new.defaultBranch, changes)
        compare("topics", old.topics.joinToString(","), new.topics.joinToString(","), changes)
        compare("archived", old.archived.toString(), new.archived.toString(), changes)
        compare("disabled", old.disabled.toString(), new.disabled.toString(), changes)
        compare("fork", old.fork.toString(), new.fork.toString(), changes)
        compare("sizeKb", old.sizeKb.toString(), new.sizeKb.toString(), changes)
        compare("licenseName", old.licenseName, new.licenseName, changes)
        compare("lastBuildState", old.lastBuildState.name, new.lastBuildState.name, changes)
        compare("branchCount", old.branchCount.toString(), new.branchCount.toString(), changes)
        compare("pullRequestCount", old.pullRequestCount.toString(), new.pullRequestCount.toString(), changes)
        compare("releaseCount", old.releaseCount.toString(), new.releaseCount.toString(), changes)
        compare("contributorCount", old.contributorCount.toString(), new.contributorCount.toString(), changes)
        return DiffReport(new.id, changes, comparedAtMillis)
    }

    fun diffSnapshots(old: RepositorySnapshot, new: RepositorySnapshot, comparedAtMillis: Long): DiffReport {
        val base = ArrayList<ChangeEntry>()
        base.addAll(diff(old.repository, new.repository, comparedAtMillis).changes)
        compare("pipelineRuns", old.pipelineRuns.size.toString(), new.pipelineRuns.size.toString(), base)
        compare("metrics", old.metrics.size.toString(), new.metrics.size.toString(), base)
        compare("events", old.events.size.toString(), new.events.size.toString(), base)
        return DiffReport(new.repository.id, base, comparedAtMillis)
    }

    fun significantChanges(report: DiffReport): List<ChangeEntry> {
        val result = ArrayList<ChangeEntry>()
        for (change in report.changes) {
            if (change.changeType != ChangeType.UNCHANGED && isSignificantField(change.field)) {
                result.add(change)
            }
        }
        return result
    }

    private fun compare(field: String, oldValue: String?, newValue: String?, changes: MutableList<ChangeEntry>) {
        val type = if (oldValue == null && newValue != null) {
            ChangeType.ADDED
        } else if (oldValue != null && newValue == null) {
            ChangeType.REMOVED
        } else if (oldValue != newValue) {
            ChangeType.UPDATED
        } else {
            ChangeType.UNCHANGED
        }
        changes.add(ChangeEntry(field, type, oldValue, newValue))
    }

    private fun isSignificantField(field: String): Boolean {
        return field == "lastBuildState" ||
                field == "openIssues" ||
                field == "archived" ||
                field == "disabled" ||
                field == "licenseName" ||
                field == "visibility" ||
                field == "defaultBranch"
    }
}
