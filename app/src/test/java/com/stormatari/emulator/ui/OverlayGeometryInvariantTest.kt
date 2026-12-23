package com.stormatari.emulator.ui

import com.stormatari.emulator.model.ConsoleSystem
import com.stormatari.emulator.model.SystemOverlayProfile
import com.stormatari.emulator.ui.emulator.overlay.AtariOverlayCatalog
import com.stormatari.emulator.ui.emulator.overlay.computeOverlayControlRects
import com.stormatari.emulator.ui.emulator.overlay.consoleSystemToAtariKey
import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test
import kotlin.math.hypot

class OverlayGeometryInvariantTest {
    private val viewports = listOf(
        Triple(360f * 2f, 640f * 2f, 2f),
        Triple(360f * 3f, 800f * 3f, 3f),
        Triple(412f * 2.625f, 915f * 2.625f, 2.625f),
        Triple(915f * 2.625f, 412f * 2.625f, 2.625f),
        Triple(800f * 2f, 360f * 2f, 2f),
        Triple(1024f * 2f, 768f * 2f, 2f),
    )

    @Test
    fun allPlatformsStayInBoundsAndAvoidOverlap() {
        val profile = SystemOverlayProfile()
        for (system in listOf(ConsoleSystem.ATARI_2600, ConsoleSystem.COLECO_GEMINI, ConsoleSystem.ATARI_5200, ConsoleSystem.ATARI_7800, ConsoleSystem.ATARI_XEGS)) {
            val spec = AtariOverlayCatalog.forPlatformKey(consoleSystemToAtariKey(system))
            assertTrue("Spec name non-blank for $system", spec.displayName.isNotBlank())
            for ((w, h, d) in viewports) {
                val r = computeOverlayControlRects(w, h, system, profile, densityPx = d)
                assertTrue("Dpad in X bounds ($system ${w}x${h})", r.dpadCenter.x - r.dpadRadius >= -2f && r.dpadCenter.x + r.dpadRadius <= w + 2f)
                assertTrue("Dpad in Y bounds ($system ${w}x${h})", r.dpadCenter.y - r.dpadRadius >= -2f && r.dpadCenter.y + r.dpadRadius <= h + 2f)
                assertTrue("A in X bounds ($system ${w}x${h})", r.btnACenter.x - r.btnARadius >= -2f && r.btnACenter.x + r.btnARadius <= w + 2f)
                assertTrue("A in Y bounds ($system ${w}x${h})", r.btnACenter.y - r.btnARadius >= -2f && r.btnACenter.y + r.btnARadius <= h + 2f)
                val dist = hypot((r.dpadCenter.x - r.btnACenter.x).toDouble(), (r.dpadCenter.y - r.btnACenter.y).toDouble()).toFloat()
                assertTrue("Dpad and A must not overlap ($system ${w}x${h})", dist >= (r.dpadRadius + r.btnARadius) * 0.85f)
            }
        }
    }

    @Test
    fun atariCatalogDefinesKeypadAndKeyboardSpecs() {
        assertEquals(12, AtariOverlayCatalog.ATARI_5200.keypadKeys.size)
        assertTrue(AtariOverlayCatalog.ATARI_5200.hasNumericKeypad)
        assertTrue(AtariOverlayCatalog.ATARI_XEGS.hasSoftKeyboardToggle)
        assertTrue(AtariOverlayCatalog.ATARI_2600.hasConsoleSwitches)
    }
}
