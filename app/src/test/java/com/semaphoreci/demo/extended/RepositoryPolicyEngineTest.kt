package com.semaphoreci.demo.extended

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test

class RepositoryPolicyEngineTest {
    @Test
    fun verifiesCoreBehavior() {
        val repo = RepositoryFixtureFactory().repository(7, 1000000L); val engine = RepositoryPolicyEngine(DefaultRepositoryPolicies.relaxed()); val violations = engine.evaluate(repo); assertTrue(violations.isNotEmpty())
    }
}
