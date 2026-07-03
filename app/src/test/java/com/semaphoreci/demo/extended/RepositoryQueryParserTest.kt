package com.semaphoreci.demo.extended

import org.junit.Assert.assertEquals
import org.junit.Assert.assertNotNull
import org.junit.Assert.assertTrue
import org.junit.Test

class RepositoryQueryParserTest {
    @Test
    fun verifiesCoreBehavior() {
        val query = RepositoryQueryParser().parse("language:Kotlin stars>10 sort:stars desc limit:3"); assertEquals(2, query.terms.size); assertEquals("stars", query.sortField); assertEquals(3, query.limit)
    }
}
