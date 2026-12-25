package com.stormatari.emulator.data

import com.stormatari.emulator.model.AtariCoreConfig
import com.stormatari.emulator.model.RomEntry
import com.stormatari.emulator.model.SystemOverlayProfile
import org.junit.Assert.assertEquals
import org.junit.Assert.assertFalse
import org.junit.Assert.assertTrue
import org.junit.Test
import ru.stormgames.atari.NativeCore

class PerGameSettingsStoreTest {

    private fun sampleRom(
        coreOverride: Int = -1,
        customName: String = "",
        softPatchUri: String = "",
    ) = RomEntry(
        uriString = "file:///roms/pitfall.a26",
        fileName = "Pitfall.a26",
        internalTitle = "Pitfall",
        platform = 1,
        gameCode = "ATARI",
        region = "USA",
        crc32 = 1234L,
        md5 = "abcd",
        romSize = 4096L,
        hwFlags = 0,
        coreOverride = coreOverride,
        customName = customName,
        softPatchUri = softPatchUri,
    )

    @Test
    fun unsetOverridesPreserveGlobalConfigAndOverlayProfile() {
        val globalCfg = AtariCoreConfig(
            videoFilter = NativeCore.FILTER_CRT_SCANLINES,
            aspectMode = 1,
            resolutionScale = 2,
            consoleSkinEnabled = true,
            audioLatencyMs = 24,
            audioStereoPanorama = 4,
            enableStormCompiler = true,
            stormCompilerMode = NativeCore.COMPILER_BALANCED,
        )
        val globalOverlay = SystemOverlayProfile(
            shaderOverlay = NativeCore.FILTER_CRT_SCANLINES,
            retroArchShaderPath = "shaders/crt.slangp",
            bezelStyle = "hardware_art",
            layoutPreset = "wide_grip",
            buttonStyle = "cyberpunk",
            leftControlMode = 1,
            useAnalogStick = true,
        )
        val ov = PerGameOverrides()
        assertEquals(0, PerGameSettingsStore.activeCount(sampleRom(), ov))
        assertEquals(globalCfg, PerGameSettingsStore.applyToCoreConfig(globalCfg, ov))
        assertEquals(globalOverlay, PerGameSettingsStore.applyToOverlayProfile(globalOverlay, ov))
    }

    @Test
    fun overridesApplyEveryUnifiedFieldAndCountAccurately() {
        val globalCfg = AtariCoreConfig(consoleSkinEnabled = true, enableStormCompiler = true)
        val globalOverlay = SystemOverlayProfile(retroArchShaderPath = "shaders/global.slangp")
        val ov = PerGameOverrides(
            videoFilter = NativeCore.FILTER_FSR3,
            shaderPathOverride = "",
            aspectMode = 2,
            resolutionScale = 4,
            consoleSkinEnabled = 0,
            bezelStyle = "museum_dark",
            audioLatencyMs = 12,
            audioStereoPanorama = 8,
            overlayLayoutPreset = "compact_minimal",
            buttonStyle = "matte_dark",
            leftControlMode = 2,
            compilerMode = NativeCore.COMPILER_COMPATIBILITY,
        )
        val rom = sampleRom(coreOverride = NativeCore.CORE_UNIFIED, customName = "Pitfall!", softPatchUri = "content://p.ips")
        assertEquals(15, PerGameSettingsStore.activeCount(rom, ov))

        val effCfg = PerGameSettingsStore.applyToCoreConfig(globalCfg, ov)
        assertEquals(NativeCore.FILTER_FSR3, effCfg.videoFilter)
        assertEquals(2, effCfg.aspectMode)
        assertEquals(4, effCfg.resolutionScale)
        assertFalse(effCfg.consoleSkinEnabled)
        assertEquals(12, effCfg.audioLatencyMs)
        assertEquals(8, effCfg.audioStereoPanorama)
        assertFalse(effCfg.enableStormCompiler)
        assertEquals(NativeCore.COMPILER_COMPATIBILITY, effCfg.stormCompilerMode)

        val effOv = PerGameSettingsStore.applyToOverlayProfile(globalOverlay, ov)
        assertEquals(NativeCore.FILTER_FSR3, effOv.shaderOverlay)
        assertEquals("", effOv.retroArchShaderPath)
        assertEquals("museum_dark", effOv.bezelStyle)
        assertEquals("compact_minimal", effOv.layoutPreset)
        assertEquals("matte_dark", effOv.buttonStyle)
        assertEquals(2, effOv.leftControlMode)
        assertTrue(effOv.useAnalogStick)
    }
}
