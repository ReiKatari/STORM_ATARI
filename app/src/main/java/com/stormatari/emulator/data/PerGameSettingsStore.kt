package com.stormatari.emulator.data

import android.content.Context
import android.content.SharedPreferences
import com.stormatari.emulator.model.AtariCoreConfig
import com.stormatari.emulator.model.RomEntry
import com.stormatari.emulator.model.SystemOverlayProfile
import ru.stormgames.atari.NativeCore

/**
 * Single Source of Truth for per-game configuration overrides backed by SharedPreferences
 * ("atari_ui_prefs"), shared between RomDetailsTabsContent and EmulatorActivity.
 *
 * Sentinel values mean "follow global setting":
 * - Int overrides: -1
 * - String overrides: ""
 * - shaderPathOverride: null ("" means explicitly disabled / built-in fallback)
 */
data class PerGameOverrides(
    val videoFilter: Int = -1,
    val shaderPathOverride: String? = null,
    val aspectMode: Int = -1,
    val resolutionScale: Int = -1,
    val consoleSkinEnabled: Int = -1, // -1=global, 0=off, 1=on
    val bezelStyle: String = "",
    val audioLatencyMs: Int = -1,
    val audioStereoPanorama: Int = -1,
    val overlayLayoutPreset: String = "",
    val buttonStyle: String = "",
    val leftControlMode: Int = -1, // -1=global, 0=D-Pad, 1=Virtual Stick, 2=Floating Stick
    val compilerMode: Int = -1, // -1=global, 0..4=NativeCore.COMPILER_*
)

object PerGameSettingsStore {
    const val PREFS_NAME: String = "atari_ui_prefs"

    private fun keyFilter(romKey: String) = "rom_override_filter_$romKey"
    private fun keyShaderSet(romKey: String) = "rom_override_shader_set_$romKey"
    private fun keyShaderPath(romKey: String) = "rom_override_shader_$romKey"
    private fun keyAspect(romKey: String) = "rom_override_aspect_$romKey"
    private fun keyResolution(romKey: String) = "rom_override_resolution_$romKey"
    private fun keySkinEnabled(romKey: String) = "rom_override_skin_enabled_$romKey"
    private fun keyBezelStyle(romKey: String) = "rom_override_bezel_style_$romKey"
    private fun keyAudioLatency(romKey: String) = "rom_override_audio_latency_$romKey"
    private fun keyAudioPanorama(romKey: String) = "rom_override_audio_panorama_$romKey"
    private fun keyOverlayLayout(romKey: String) = "rom_override_overlay_layout_$romKey"
    private fun keyButtonStyle(romKey: String) = "rom_override_button_style_$romKey"
    private fun keyLeftControlMode(romKey: String) = "rom_override_left_control_mode_$romKey"
    private fun keyCompilerMode(romKey: String) = "rom_override_compiler_mode_$romKey"

    fun prefs(context: Context): SharedPreferences =
        context.applicationContext.getSharedPreferences(PREFS_NAME, Context.MODE_PRIVATE)

    fun load(context: Context, romKey: String): PerGameOverrides {
        if (romKey.isBlank()) return PerGameOverrides()
        return loadFromPrefs(prefs(context), romKey)
    }

    internal fun loadFromPrefs(sp: SharedPreferences, romKey: String): PerGameOverrides {
        val shaderSet = sp.getBoolean(keyShaderSet(romKey), false)
        val shaderOverride = if (shaderSet) sp.getString(keyShaderPath(romKey), "").orEmpty() else null
        return PerGameOverrides(
            videoFilter = sp.getInt(keyFilter(romKey), -1),
            shaderPathOverride = shaderOverride,
            aspectMode = sp.getInt(keyAspect(romKey), -1),
            resolutionScale = sp.getInt(keyResolution(romKey), -1),
            consoleSkinEnabled = sp.getInt(keySkinEnabled(romKey), -1),
            bezelStyle = sp.getString(keyBezelStyle(romKey), "").orEmpty(),
            audioLatencyMs = sp.getInt(keyAudioLatency(romKey), -1),
            audioStereoPanorama = sp.getInt(keyAudioPanorama(romKey), -1),
            overlayLayoutPreset = sp.getString(keyOverlayLayout(romKey), "").orEmpty(),
            buttonStyle = sp.getString(keyButtonStyle(romKey), "").orEmpty(),
            leftControlMode = sp.getInt(keyLeftControlMode(romKey), -1),
            compilerMode = sp.getInt(keyCompilerMode(romKey), -1),
        )
    }

    fun save(context: Context, romKey: String, ov: PerGameOverrides) {
        if (romKey.isBlank()) return
        val ed = prefs(context).edit()
        writeIntOrRemove(ed, keyFilter(romKey), ov.videoFilter)
        if (ov.shaderPathOverride == null) {
            ed.remove(keyShaderSet(romKey)).remove(keyShaderPath(romKey))
        } else {
            ed.putBoolean(keyShaderSet(romKey), true).putString(keyShaderPath(romKey), ov.shaderPathOverride)
        }
        writeIntOrRemove(ed, keyAspect(romKey), ov.aspectMode)
        writeIntOrRemove(ed, keyResolution(romKey), ov.resolutionScale)
        writeIntOrRemove(ed, keySkinEnabled(romKey), ov.consoleSkinEnabled)
        writeStringOrRemove(ed, keyBezelStyle(romKey), ov.bezelStyle)
        writeIntOrRemove(ed, keyAudioLatency(romKey), ov.audioLatencyMs)
        writeIntOrRemove(ed, keyAudioPanorama(romKey), ov.audioStereoPanorama)
        writeStringOrRemove(ed, keyOverlayLayout(romKey), ov.overlayLayoutPreset)
        writeStringOrRemove(ed, keyButtonStyle(romKey), ov.buttonStyle)
        writeIntOrRemove(ed, keyLeftControlMode(romKey), ov.leftControlMode)
        writeIntOrRemove(ed, keyCompilerMode(romKey), ov.compilerMode)
        ed.apply()
        AtariPrefs.prefsRevisionState.intValue += 1
    }

    fun update(context: Context, romKey: String, transform: (PerGameOverrides) -> PerGameOverrides): PerGameOverrides {
        val next = transform(load(context, romKey))
        save(context, romKey, next)
        return next
    }

    fun reset(context: Context, romKey: String) {
        if (romKey.isBlank()) return
        prefs(context).edit()
            .remove(keyFilter(romKey))
            .remove(keyShaderSet(romKey))
            .remove(keyShaderPath(romKey))
            .remove(keyAspect(romKey))
            .remove(keyResolution(romKey))
            .remove(keySkinEnabled(romKey))
            .remove(keyBezelStyle(romKey))
            .remove(keyAudioLatency(romKey))
            .remove(keyAudioPanorama(romKey))
            .remove(keyOverlayLayout(romKey))
            .remove(keyButtonStyle(romKey))
            .remove(keyLeftControlMode(romKey))
            .remove(keyCompilerMode(romKey))
            .apply()
        AtariPrefs.prefsRevisionState.intValue += 1
    }

    fun activeCount(rom: RomEntry, ov: PerGameOverrides): Int = listOf(
        rom.customName.isNotBlank(),
        rom.coreOverride != -1,
        rom.softPatchUri.isNotBlank(),
        ov.videoFilter != -1,
        ov.shaderPathOverride != null,
        ov.aspectMode != -1,
        ov.resolutionScale != -1,
        ov.consoleSkinEnabled != -1,
        ov.bezelStyle.isNotBlank(),
        ov.audioLatencyMs != -1,
        ov.audioStereoPanorama != -1,
        ov.overlayLayoutPreset.isNotBlank(),
        ov.buttonStyle.isNotBlank(),
        ov.leftControlMode != -1,
        ov.compilerMode != -1,
    ).count { it }

    fun applyToCoreConfig(global: AtariCoreConfig, ov: PerGameOverrides): AtariCoreConfig {
        val effCompilerEnabled = when {
            ov.compilerMode == NativeCore.COMPILER_COMPATIBILITY -> false
            ov.compilerMode in 1..4 -> true
            else -> global.enableStormCompiler
        }
        val effCompilerMode = if (ov.compilerMode in 0..4) ov.compilerMode else global.stormCompilerMode
        return global.copy(
            videoFilter = if (ov.videoFilter != -1) ov.videoFilter else global.videoFilter,
            aspectMode = if (ov.aspectMode != -1) ov.aspectMode else global.aspectMode,
            resolutionScale = if (ov.resolutionScale in 1..4) ov.resolutionScale else global.resolutionScale,
            consoleSkinEnabled = when (ov.consoleSkinEnabled) {
                0 -> false
                1 -> true
                else -> global.consoleSkinEnabled
            },
            audioLatencyMs = if (ov.audioLatencyMs > 0) ov.audioLatencyMs else global.audioLatencyMs,
            audioStereoPanorama = if (ov.audioStereoPanorama in 0..12) ov.audioStereoPanorama else global.audioStereoPanorama,
            enableStormCompiler = effCompilerEnabled,
            stormCompilerMode = effCompilerMode,
        )
    }

    fun applyToOverlayProfile(global: SystemOverlayProfile, ov: PerGameOverrides): SystemOverlayProfile {
        val effLeftMode = if (ov.leftControlMode in 0..2) ov.leftControlMode else global.leftControlMode
        return global.copy(
            shaderOverlay = if (ov.videoFilter != -1) ov.videoFilter else global.shaderOverlay,
            retroArchShaderPath = ov.shaderPathOverride ?: global.retroArchShaderPath,
            bezelStyle = ov.bezelStyle.ifBlank { global.bezelStyle },
            layoutPreset = ov.overlayLayoutPreset.ifBlank { global.layoutPreset },
            buttonStyle = ov.buttonStyle.ifBlank { global.buttonStyle },
            leftControlMode = effLeftMode,
            useAnalogStick = effLeftMode != 0,
        )
    }

    private fun writeIntOrRemove(ed: SharedPreferences.Editor, key: String, value: Int) {
        if (value == -1) ed.remove(key) else ed.putInt(key, value)
    }

    private fun writeStringOrRemove(ed: SharedPreferences.Editor, key: String, value: String) {
        if (value.isBlank()) ed.remove(key) else ed.putString(key, value)
    }
}
