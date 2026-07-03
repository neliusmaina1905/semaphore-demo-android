package com.semaphoreci.demo.nativebridge

class NativeAnalysisBridge {
    external fun analyzeBundleNative(payload: ByteArray): String

    fun analyzeBundle(payload: ByteArray): String {
        return try {
            analyzeBundleNative(payload)
        } catch (error: UnsatisfiedLinkError) {
            "{\"native_available\":false,\"reason\":\"${error.javaClass.simpleName}\"}"
        }
    }

    companion object {
        init {
            try {
                System.loadLibrary("semaphore_native")
            } catch (_: UnsatisfiedLinkError) {
                // The pure JVM tests can still run without loading the Android native library.
            }
        }
    }
}
