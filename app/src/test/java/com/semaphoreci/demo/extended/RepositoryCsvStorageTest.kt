package com.semaphoreci.demo.extended

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test

class RepositoryCsvStorageTest {
    @Test
    fun verifiesCoreBehavior() {
        val repo = RepositoryFixtureFactory().repository(2, 1000000L); val csv = RepositoryCsvExporter().export(listOf(repo)); val imported = RepositoryCsvImporter().import(csv); assertEquals(1, imported.first.size); assertEquals(repo.name, imported.first[0].name)
    }
}
