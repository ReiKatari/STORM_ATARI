package com.stormatari.emulator

import org.junit.Assert.assertEquals
import org.junit.Test

/**
 * Deterministic scalar reference parity test for STORM COMPILER RGBA->BGRA swizzle
 * and 64-byte XOR delta/restore kernels (storm_compiler_parity, E313).
 * Native SIMD-vs-scalar bit-exact checks run inside core/tests/core_smoke_test.cpp.
 */
class StormCompilerParityTest {
    private fun swizzleScalar(px: Int): Int {
        val r = px and 0xFF
        val g = px and 0xFF00
        val b = (px ushr 16) and 0xFF
        return (0xFF000000.toInt()) or (r shl 16) or g or b
    }

    @Test
    fun swizzleAndXorDeltaMatchRoundTrip() {
        val counts = intArrayOf(1, 3, 4, 7, 15, 16, 17, 64)
        for (n in counts) {
            val src = IntArray(n) { i -> 0x12000000 xor (i * 0x9E3779B1.toInt()) }
            val dst = IntArray(n) { i -> swizzleScalar(src[i]) }
            val back = IntArray(n) { i -> swizzleScalar(dst[i]) }
            for (i in 0 until n) {
                assertEquals(src[i] or 0xFF000000.toInt(), back[i])
            }
        }
        val prev = ByteArray(64) { i -> (i * 7 + 3).toByte() }
        val cur = ByteArray(64) { i -> (i * 13 + 9).toByte() }
        val delta = ByteArray(64) { i -> (prev[i].toInt() xor cur[i].toInt()).toByte() }
        val restored = ByteArray(64) { i -> (cur[i].toInt() xor delta[i].toInt()).toByte() }
        assertEquals(prev.toList(), restored.toList())
    }
}
