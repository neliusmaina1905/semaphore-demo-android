package com.semaphoreci.demo.extended

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test

class RepositoryMetricsEngineTest {
    @Test
    fun verifiesCoreBehavior() {
        val repo = RepositoryFixtureFactory().repository(3, 1000000L); val metrics = RepositoryMetricsEngine().metricsFor(repo, 1000000L); assertTrue(metrics.isNotEmpty()); assertNotNull(metrics.firstOrNull { it.name == "engagement" })
    }
}
