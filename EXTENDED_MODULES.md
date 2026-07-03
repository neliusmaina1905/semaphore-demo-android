# Extended Repository Dashboard Modules

This fork adds a set of Kotlin-first repository analysis modules around the original Android demo application. The new code is intentionally implemented as ordinary Kotlin source under `com.semaphoreci.demo.extended` so it can be exercised by unit tests and future UI screens without changing the original list/details demo flow.

Added areas include repository health analysis, query parsing, CSV import/export, cache and diff logic, sync planning, policy evaluation, release gates, recommendations, event simulation, reporting, and fixture generation. The code is not generated build output and is not vendored dependency code.
