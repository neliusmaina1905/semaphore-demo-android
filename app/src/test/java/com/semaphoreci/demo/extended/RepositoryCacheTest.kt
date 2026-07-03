package com.semaphoreci.demo.extended

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test

class RepositoryCacheTest {
    @Test
    fun verifiesCoreBehavior() {
        val cache = RepositoryCache { 1000L }; val repo = RepositoryFixtureFactory().repository(1, 1000L); cache.put(repo); assertEquals(repo.id, cache.get(repo.id)?.id); assertEquals(1, cache.size())
    }
}
