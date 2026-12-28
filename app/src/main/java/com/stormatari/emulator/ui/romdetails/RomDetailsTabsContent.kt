@file:OptIn(androidx.compose.foundation.layout.ExperimentalLayoutApi::class)

package com.stormatari.emulator.ui.romdetails

import android.content.Context
import android.content.Intent
import android.net.Uri
import android.widget.Toast
import androidx.compose.animation.AnimatedVisibility
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.horizontalScroll
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.ExperimentalLayoutApi
import androidx.compose.foundation.layout.FlowRow
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.layout.widthIn
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.text.BasicTextField
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.CircularProgressIndicator
import androidx.compose.material.Icon
import androidx.compose.material.IconButton
import androidx.compose.material.LinearProgressIndicator
import androidx.compose.material.Switch
import androidx.compose.material.SwitchDefaults
import androidx.compose.material.Text
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.KeyboardArrowRight
import androidx.compose.material.icons.filled.Add
import androidx.compose.material.icons.filled.AspectRatio
import androidx.compose.material.icons.filled.Bolt
import androidx.compose.material.icons.filled.CheckCircle
import androidx.compose.material.icons.filled.Close
import androidx.compose.material.icons.filled.CloudSync
import androidx.compose.material.icons.filled.Delete
import androidx.compose.material.icons.filled.Edit
import androidx.compose.material.icons.filled.EmojiEvents
import androidx.compose.material.icons.filled.Palette
import androidx.compose.material.icons.filled.Refresh
import androidx.compose.material.icons.filled.RestartAlt
import androidx.compose.material.icons.filled.Search
import androidx.compose.material.icons.filled.Star
import androidx.compose.material.icons.filled.Tune
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.rememberCoroutineScope
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.alpha
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.SolidColor
import androidx.compose.ui.graphics.luminance
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.TextStyle
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.stormatari.emulator.R
import com.stormatari.emulator.data.AtariPrefs
import com.stormatari.emulator.ui.emulator.overlay.ButtonThemeManager
import com.stormatari.emulator.ui.common.StormHintTrigger
import com.stormatari.emulator.model.OverlayLayoutPreset
import com.stormatari.emulator.data.ShaderRepository
import com.stormatari.emulator.data.PerGameSettingsStore
import com.stormatari.emulator.data.PerGameOverrides
import com.stormatari.emulator.data.RaAchievementBadge
import com.stormatari.emulator.data.RaGameSession
import com.stormatari.emulator.data.RetroAchievementsClient
import com.stormatari.emulator.data.RomRepository
import com.stormatari.emulator.model.CheatItem
import com.stormatari.emulator.model.RomEntry
import com.stormatari.emulator.ui.common.StormChoiceOption
import com.stormatari.emulator.ui.common.StormDsCompactConfirmDialog
import com.stormatari.emulator.ui.common.StormDsDialogScaffold
import com.stormatari.emulator.ui.common.StormDsSwitchPreferenceCard
import com.stormatari.emulator.ui.common.StormSettingsChoiceDialog
import com.stormatari.emulator.ui.common.WatermelonCard
import com.stormatari.emulator.ui.common.WatermelonRowSeparator
import com.stormatari.emulator.ui.common.WatermelonSectionLabel
import com.stormatari.emulator.ui.common.WatermelonSwitch
import com.stormatari.emulator.ui.emulator.overlay.OverlayPickerDialog
import com.stormatari.emulator.ui.emulator.skin.BezelRepository
import com.stormatari.emulator.ui.emulator.skin.SystemBezelStyle
import com.stormatari.emulator.ui.emulator.skin.UnifiedSkinBezelDialog
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.result.contract.ActivityResultContracts
import com.stormatari.emulator.ui.ra.AchievementDetailOverlay
import com.stormatari.emulator.ui.ra.WatermelonAchievementList
import com.stormatari.emulator.ui.theme.Manrope
import com.stormatari.emulator.ui.theme.SpaceGrotesk
import com.stormatari.emulator.ui.theme.WatermelonColors
import com.stormatari.emulator.ui.theme.WatermelonMono
import com.stormatari.emulator.ui.theme.watermelon
import kotlinx.coroutines.launch
import org.json.JSONArray
import ru.stormgames.atari.NativeCore
import java.util.Locale
import java.util.UUID

private enum class RomConfigCategory(val titleRes: Int) {
    ALL(R.string.rom_config_cat_all),
    SYSTEM(R.string.rom_config_cat_system),
    VIDEO(R.string.rom_config_cat_video),
    SCREENS_SKINS(R.string.rom_config_cat_screens),
    AUDIO_CONTROLS(R.string.rom_config_cat_audio),
}

@Composable
fun RomConfigTab(
    rom: RomEntry,
    hasCustomCover: Boolean,
    hasSaveFile: Boolean,
    onToggleFavorite: () -> Unit,
    onSetCustomName: (String) -> Unit,
    onSetCoreOverride: (Int) -> Unit,
    onPickSoftPatch: () -> Unit,
    onClearSoftPatch: () -> Unit,
    onPickCustomCover: () -> Unit,
    onRefreshAutoCover: () -> Unit,
    onResetCustomCover: () -> Unit,
    onSendSaveFile: () -> Unit,
    onImportSaveFile: () -> Unit,
    onResetPlayStats: () -> Unit,
    onDeleteRom: () -> Unit = {},
    modifier: Modifier = Modifier,
) {
    val colors = watermelon
    val context = LocalContext.current
    val cfg = AtariPrefs.coreConfigState.value
    val globalOverlay = AtariPrefs.getOverlayProfile(rom.consoleSystem)
    val romKey = remember(rom.uriString) { RomRepository.getRomStorageKey(rom) }
    val prefsRev = AtariPrefs.prefsRevisionState.intValue

    var overrides by remember(romKey) { mutableStateOf(PerGameSettingsStore.load(context, romKey)) }
    var romCheats by remember(romKey, prefsRev) { mutableStateOf(AtariPrefs.getCheatsForRom(romKey)) }
    var selectedCategory by remember { mutableStateOf(RomConfigCategory.ALL) }

    var showRenameDialog by remember { mutableStateOf(false) }
    var showCoreDialog by remember { mutableStateOf(false) }
    var showCompilerDialog by remember { mutableStateOf(false) }
    var showVideoFilterDialog by remember { mutableStateOf(false) }
    var showShaderDialog by remember { mutableStateOf(false) }
    var showAspectDialog by remember { mutableStateOf(false) }
    var showResolutionDialog by remember { mutableStateOf(false) }
    var showSkinEnabledDialog by remember { mutableStateOf(false) }
    var showBezelStyleDialog by remember { mutableStateOf(false) }
    var showOverlayLayoutDialog by remember { mutableStateOf(false) }
    var showButtonStyleDialog by remember { mutableStateOf(false) }
    var showDpadStyleDialog by remember { mutableStateOf(false) }
    var showAudioLatencyDialog by remember { mutableStateOf(false) }
    var showAudioPanoramaDialog by remember { mutableStateOf(false) }
    var showDisableCheatsDialog by remember { mutableStateOf(false) }
    var showResetStatsDialog by remember { mutableStateOf(false) }
    var showResetConfigDialog by remember { mutableStateOf(false) }
    var showSkinPicker by remember { mutableStateOf(false) }
    var showOverlayPicker by remember { mutableStateOf(false) }
    var pendingBezelSystem by remember { mutableStateOf(rom.consoleSystem) }
    val bezelScope = rememberCoroutineScope()
    val bezelImportLauncher = rememberLauncherForActivityResult(ActivityResultContracts.OpenDocument()) { uri ->
        if (uri != null) {
            val targetSys = pendingBezelSystem
            bezelScope.launch {
                BezelRepository.importCustomBezel(context, uri, targetSys)?.let { path ->
                    AtariPrefs.updateOverlayProfile(targetSys) {
                        it.copy(bezelStyle = SystemBezelStyle.CUSTOM.key, customBezelPath = path)
                    }
                }
            }
        }
    }

    fun updateOverrides(transform: (PerGameOverrides) -> PerGameOverrides) {
        overrides = PerGameSettingsStore.update(context, romKey, transform)
    }

    val coreOptions = listOf(
        -1 to R.string.use_global_setting,
        NativeCore.CORE_UNIFIED to R.string.rom_config_core_unified,
    )
    val compilerOptions = listOf(
        -1 to R.string.use_global_setting,
        NativeCore.COMPILER_AUTO to R.string.storm_compiler_mode_auto,
        NativeCore.COMPILER_COMPATIBILITY to R.string.storm_compiler_mode_compatibility,
        NativeCore.COMPILER_BALANCED to R.string.storm_compiler_mode_balanced,
        NativeCore.COMPILER_PERFORMANCE to R.string.storm_compiler_mode_performance,
        NativeCore.COMPILER_ULTRA to R.string.storm_compiler_mode_ultra,
    )
    val filterOptions = listOf(
        -1 to R.string.use_global_setting,
        NativeCore.FILTER_NEAREST to R.string.filter_nearest,
        NativeCore.FILTER_BILINEAR to R.string.filter_bilinear,
        NativeCore.FILTER_LCD_GRID to R.string.filter_lcd_grid,
        NativeCore.FILTER_CRT_SCANLINES to R.string.filter_crt_scanlines,
        NativeCore.FILTER_RGB_SUBPIXEL to R.string.filter_rgb_subpixel,
        NativeCore.FILTER_XBRZ_LITE to R.string.filter_xbrz_lite,
        NativeCore.FILTER_SHARP_BILINEAR to R.string.filter_sharp_bilinear,
        NativeCore.FILTER_FSR1 to R.string.filter_fsr1,
        NativeCore.FILTER_FSR3 to R.string.filter_fsr3,
    )
    val aspectOptions = listOf(
        -1 to R.string.use_global_setting,
        0 to R.string.vid_aspect_orig,
        1 to R.string.vid_aspect_int,
        2 to R.string.vid_aspect_full,
    )
    val resolutionOptions = listOf(-1, 1, 2, 3, 4)
    val skinEnabledOptions = listOf(
        -1 to R.string.use_global_setting,
        1 to R.string.rom_config_on,
        0 to R.string.rom_config_off,
    )
    val bezelStyleOptions = listOf("") + SystemBezelStyle.entries.map { it.key }
    val layoutPresetOptions = listOf("") + OverlayLayoutPreset.entries.map { it.key }
    val buttonStyleOptions = listOf("") + ButtonThemeManager.STYLES.map { it.key }
    val dpadOptions = listOf(
        -1 to R.string.use_global_setting,
        0 to R.string.left_mode_dpad,
        1 to R.string.left_mode_stick,
        2 to R.string.left_mode_floating_stick,
    )
    val latencyOptions = listOf(-1, 6, 12, 24, 48, 64, 96)
    val panoramaOptions = listOf(-1) + (0..12).toList()
    val shaderPresets = remember(showShaderDialog) {
        if (showShaderDialog) ShaderRepository.listPresets(context) else emptyList()
    }

    @Composable
    fun layoutPresetLabel(key: String): String = when (OverlayLayoutPreset.fromKey(key)) {
        OverlayLayoutPreset.CLASSIC_HANDHELD -> stringResource(R.string.layout_preset_classic)
        OverlayLayoutPreset.WIDE_GRIP -> stringResource(R.string.layout_preset_wide)
        OverlayLayoutPreset.COMPACT_MINIMAL -> stringResource(R.string.layout_preset_compact)
        OverlayLayoutPreset.FLOATING_GLASS -> stringResource(R.string.layout_preset_glass)
        OverlayLayoutPreset.CUSTOM -> stringResource(R.string.layout_preset_custom)
    }

    @Composable
    fun latencyLabel(ms: Int): String = when (ms) {
        6 -> stringResource(R.string.audio_latency_6ms)
        12 -> stringResource(R.string.audio_latency_12ms)
        else -> stringResource(R.string.aud_latency_ms_fmt, ms)
    }

    @Composable
    fun panoramaLabel(level: Int): String =
        if (level <= 0) stringResource(R.string.audio_stereo_panorama_off)
        else stringResource(R.string.audio_stereo_panorama_level, level)

    val globalCompilerMode = if (cfg.enableStormCompiler) cfg.stormCompilerMode.coerceIn(0, 4) else NativeCore.COMPILER_COMPATIBILITY
    val globalCompilerRes = compilerOptions.firstOrNull { it.first == globalCompilerMode }?.second ?: R.string.storm_compiler_mode_auto
    val globalFilterRes = filterOptions.firstOrNull { it.first == cfg.videoFilter }?.second ?: R.string.filter_rgb_subpixel
    val globalAspectRes = aspectOptions.firstOrNull { it.first == cfg.aspectMode }?.second ?: R.string.vid_aspect_orig
    val globalDpadRes = dpadOptions.firstOrNull { it.first == globalOverlay.leftControlMode }?.second ?: R.string.left_mode_dpad

    val coreSummary = if (rom.coreOverride == -1) {
        stringResource(R.string.use_global_with_value_fmt, stringResource(R.string.rom_config_core_unified))
    } else {
        stringResource(R.string.rom_config_core_unified)
    }
    val compilerSummary = if (overrides.compilerMode == -1) {
        stringResource(R.string.use_global_with_value_fmt, stringResource(globalCompilerRes))
    } else {
        stringResource(compilerOptions.firstOrNull { it.first == overrides.compilerMode }?.second ?: globalCompilerRes)
    }
    val filterSummary = if (overrides.videoFilter == -1) {
        stringResource(R.string.use_global_with_value_fmt, stringResource(globalFilterRes))
    } else {
        stringResource(filterOptions.firstOrNull { it.first == overrides.videoFilter }?.second ?: globalFilterRes)
    }
    val globalShaderLabel = globalOverlay.retroArchShaderPath
        .substringAfterLast('/').substringAfterLast('\\')
        .ifBlank { stringResource(R.string.rom_config_none) }
    val shaderSummary = when (val sp = overrides.shaderPathOverride) {
        null -> stringResource(R.string.use_global_with_value_fmt, globalShaderLabel)
        "" -> stringResource(R.string.rom_config_off)
        else -> sp.substringAfterLast('/').substringAfterLast('\\')
    }
    val aspectSummary = if (overrides.aspectMode == -1) {
        stringResource(R.string.use_global_with_value_fmt, stringResource(globalAspectRes))
    } else {
        stringResource(aspectOptions.firstOrNull { it.first == overrides.aspectMode }?.second ?: globalAspectRes)
    }
    val resolutionSummary = if (overrides.resolutionScale == -1) {
        stringResource(R.string.use_global_with_value_fmt, "${cfg.resolutionScale}x")
    } else {
        "${overrides.resolutionScale}x"
    }
    val globalSkinText = stringResource(if (cfg.consoleSkinEnabled) R.string.rom_config_on else R.string.rom_config_off)
    val skinEnabledSummary = when (overrides.consoleSkinEnabled) {
        0 -> stringResource(R.string.rom_config_off)
        1 -> stringResource(R.string.rom_config_on)
        else -> stringResource(R.string.use_global_with_value_fmt, globalSkinText)
    }
    val globalBezelLabel = stringResource(SystemBezelStyle.fromKey(globalOverlay.bezelStyle).labelRes)
    val bezelStyleSummary = if (overrides.bezelStyle.isBlank()) {
        stringResource(R.string.use_global_with_value_fmt, globalBezelLabel)
    } else {
        stringResource(SystemBezelStyle.fromKey(overrides.bezelStyle).labelRes)
    }
    val overlayLayoutSummary = if (overrides.overlayLayoutPreset.isBlank()) {
        stringResource(R.string.use_global_with_value_fmt, layoutPresetLabel(globalOverlay.layoutPreset))
    } else {
        layoutPresetLabel(overrides.overlayLayoutPreset)
    }
    val buttonStyleSummary = if (overrides.buttonStyle.isBlank()) {
        stringResource(R.string.use_global_with_value_fmt, ButtonThemeManager.resolve(globalOverlay.buttonStyle).localizedLabel())
    } else {
        ButtonThemeManager.resolve(overrides.buttonStyle).localizedLabel()
    }
    val dpadSummary = if (overrides.leftControlMode == -1) {
        stringResource(R.string.use_global_with_value_fmt, stringResource(globalDpadRes))
    } else {
        stringResource(dpadOptions.firstOrNull { it.first == overrides.leftControlMode }?.second ?: globalDpadRes)
    }
    val audioLatencySummary = if (overrides.audioLatencyMs == -1) {
        stringResource(R.string.use_global_with_value_fmt, latencyLabel(cfg.audioLatencyMs))
    } else {
        latencyLabel(overrides.audioLatencyMs)
    }
    val audioPanoramaSummary = if (overrides.audioStereoPanorama == -1) {
        stringResource(R.string.use_global_with_value_fmt, panoramaLabel(cfg.audioStereoPanorama))
    } else {
        panoramaLabel(overrides.audioStereoPanorama)
    }
    val activeCheatsCount = romCheats.count { it.enabled }

    val activeOverridesCount = PerGameSettingsStore.activeCount(rom, overrides)

    val showSystem = selectedCategory == RomConfigCategory.ALL || selectedCategory == RomConfigCategory.SYSTEM
    val showVideo = selectedCategory == RomConfigCategory.ALL || selectedCategory == RomConfigCategory.VIDEO
    val showScreens = selectedCategory == RomConfigCategory.ALL || selectedCategory == RomConfigCategory.SCREENS_SKINS
    val showAudio = selectedCategory == RomConfigCategory.ALL || selectedCategory == RomConfigCategory.AUDIO_CONTROLS

    Column(
        modifier = modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(vertical = 10.dp),
        verticalArrangement = Arrangement.spacedBy(8.dp),
    ) {
        // Summary Banner Card
        Box(
            modifier = Modifier
                .fillMaxWidth()
                .padding(horizontal = 16.dp, vertical = 4.dp)
                .clip(RoundedCornerShape(12.dp))
                .background(if (activeOverridesCount > 0) colors.green.copy(alpha = 0.12f) else colors.surface2)
                .border(
                    width = 1.dp,
                    color = if (activeOverridesCount > 0) colors.green.copy(alpha = 0.45f) else colors.line,
                    shape = RoundedCornerShape(12.dp),
                )
                .padding(horizontal = 14.dp, vertical = 10.dp),
        ) {
            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(10.dp),
                modifier = Modifier.fillMaxWidth(),
            ) {
                Box(
                    modifier = Modifier
                        .size(32.dp)
                        .clip(RoundedCornerShape(8.dp))
                        .background(if (activeOverridesCount > 0) colors.green.copy(alpha = 0.22f) else colors.surface3),
                    contentAlignment = Alignment.Center,
                ) {
                    Icon(
                        imageVector = if (activeOverridesCount > 0) Icons.Filled.CheckCircle else Icons.Filled.Tune,
                        contentDescription = null,
                        tint = if (activeOverridesCount > 0) colors.green else colors.text3,
                        modifier = Modifier.size(18.dp),
                    )
                }
                Column(modifier = Modifier.weight(1f)) {
                    Text(
                        text = if (activeOverridesCount > 0) {
                            stringResource(R.string.rom_config_overrides_active, activeOverridesCount)
                        } else {
                            stringResource(R.string.rom_config_overrides_none)
                        },
                        color = colors.text,
                        fontFamily = SpaceGrotesk,
                        fontSize = 13.5.sp,
                        fontWeight = FontWeight.Bold,
                    )
                }
                StormHintTrigger(
                    title = stringResource(R.string.rom_details_configuration_tab),
                    message = stringResource(R.string.hint_pergame_reset_all),
                    iconSize = 15.dp,
                )
            }
        }

        // Category Filter Chip Strip
        FlowRow(
            modifier = Modifier
                .fillMaxWidth()
                .padding(horizontal = 16.dp, vertical = 2.dp),
            horizontalArrangement = Arrangement.spacedBy(6.dp),
            verticalArrangement = Arrangement.spacedBy(6.dp),
        ) {
            RomConfigCategory.entries.forEach { cat ->
                val isSelected = selectedCategory == cat
                Box(
                    modifier = Modifier
                        .clip(RoundedCornerShape(8.dp))
                        .background(if (isSelected) colors.green.copy(alpha = 0.22f) else colors.surface2)
                        .border(
                            width = if (isSelected) 1.dp else 0.5.dp,
                            color = if (isSelected) colors.green else colors.line,
                            shape = RoundedCornerShape(8.dp),
                        )
                        .clickable { selectedCategory = cat }
                        .padding(horizontal = 10.dp, vertical = 6.dp),
                    contentAlignment = Alignment.Center,
                ) {
                    Text(
                        text = stringResource(cat.titleRes),
                        color = if (isSelected) colors.green else colors.text2,
                        fontSize = 11.5.sp,
                        fontFamily = SpaceGrotesk,
                        fontWeight = if (isSelected) FontWeight.Bold else FontWeight.Medium,
                    )
                }
            }
        }

        if (showSystem) {
            ConfigSection(title = stringResource(R.string.rom_config_section_profile)) {
                if (!rom.isCloudSgw) {
                    ConfigRow(
                        title = stringResource(R.string.rom_config_custom_name),
                        value = rom.customName.ifBlank { rom.displayTitle },
                        hintText = stringResource(R.string.hint_pergame_custom_name),
                        showDivider = false,
                        onClick = { showRenameDialog = true },
                    )
                }
                ConfigToggleRow(
                    title = stringResource(R.string.filter_favorites),
                    subtitle = stringResource(R.string.v870_ctx_sub_pin),
                    isOn = rom.isFavorite,
                    hintText = stringResource(R.string.hint_pergame_favorite),
                    showDivider = !rom.isCloudSgw,
                    onToggle = { onToggleFavorite() },
                )
                ConfigRow(
                    title = stringResource(R.string.custom_cover_pick),
                    value = stringResource(R.string.v870_ctx_sub_set_cover),
                    hintText = stringResource(R.string.hint_pergame_cover_pick),
                    showDivider = true,
                    onClick = onPickCustomCover,
                )
                ConfigRow(
                    title = stringResource(R.string.ctx_refresh_cover),
                    value = stringResource(R.string.ctx_sub_refresh_cover),
                    hintText = stringResource(R.string.hint_pergame_cover_refresh),
                    showDivider = true,
                    onClick = onRefreshAutoCover,
                )
                if (hasCustomCover) {
                    ConfigRow(
                        title = stringResource(R.string.custom_cover_reset),
                        value = stringResource(R.string.reset),
                        hintText = stringResource(R.string.hint_pergame_cover_reset),
                        showDivider = true,
                        onClick = onResetCustomCover,
                    )
                }
            }

            ConfigSection(title = stringResource(R.string.rom_config_section_system)) {
                ConfigRow(
                    title = stringResource(R.string.rom_config_core_engine),
                    value = coreSummary,
                    hintText = stringResource(R.string.hint_pergame_core_engine),
                    showDivider = false,
                    onClick = { showCoreDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.storm_compiler_mode_title),
                    value = compilerSummary,
                    hintText = stringResource(R.string.hint_pergame_compiler),
                    showDivider = true,
                    onClick = { showCompilerDialog = true },
                )
                if (!rom.isCloudSgw) {
                    ConfigRow(
                        title = stringResource(R.string.ctx_patch),
                        value = if (rom.softPatchUri.isNotBlank()) {
                            rom.softPatchUri.substringAfterLast('/')
                        } else {
                            stringResource(R.string.rom_config_patch_none)
                        },
                        hintText = stringResource(R.string.hint_pergame_patch),
                        showDivider = true,
                        onClick = onPickSoftPatch,
                    )
                    if (rom.softPatchUri.isNotBlank()) {
                        ConfigRow(
                            title = stringResource(R.string.rom_config_clear_patch),
                            value = ".ips / .ups / .bps",
                            hintText = stringResource(R.string.hint_pergame_patch),
                            showDivider = true,
                            onClick = onClearSoftPatch,
                        )
                    }
                }
            }
        }

        if (showVideo) {
            ConfigSection(title = stringResource(R.string.set_video_title)) {
                ConfigRow(
                    title = stringResource(R.string.vid_builtin_filter),
                    value = filterSummary,
                    hintText = stringResource(R.string.hint_pergame_filter),
                    showDivider = false,
                    onClick = { showVideoFilterDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.vid_shader_preset),
                    value = shaderSummary,
                    hintText = stringResource(R.string.hint_pergame_shader),
                    showDivider = true,
                    onClick = { showShaderDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.vid_aspect),
                    value = aspectSummary,
                    hintText = stringResource(R.string.hint_pergame_aspect),
                    showDivider = true,
                    onClick = { showAspectDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_resolution),
                    value = resolutionSummary,
                    hintText = stringResource(R.string.hint_pergame_resolution),
                    showDivider = true,
                    onClick = { showResolutionDialog = true },
                )
            }
        }

        if (showScreens) {
            ConfigSection(title = stringResource(R.string.rom_config_cat_screens)) {
                ConfigRow(
                    title = stringResource(R.string.rom_config_skin_enabled),
                    value = skinEnabledSummary,
                    hintText = stringResource(R.string.hint_pergame_skin_enabled),
                    showDivider = false,
                    onClick = { showSkinEnabledDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_bezel_style),
                    value = bezelStyleSummary,
                    hintText = stringResource(R.string.hint_pergame_bezel_style),
                    showDivider = true,
                    onClick = { showBezelStyleDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.skin_bezel_unified_title),
                    value = "${rom.consoleSystem.label} / $globalBezelLabel",
                    hintText = stringResource(R.string.hint_pause_skins),
                    showDivider = true,
                    onClick = { showSkinPicker = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_overlay_layout),
                    value = overlayLayoutSummary,
                    hintText = stringResource(R.string.hint_pergame_overlay_layout),
                    showDivider = true,
                    onClick = { showOverlayLayoutDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_button_style),
                    value = buttonStyleSummary,
                    hintText = stringResource(R.string.hint_pergame_button_style),
                    showDivider = true,
                    onClick = { showButtonStyleDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_dpad_style),
                    value = dpadSummary,
                    hintText = stringResource(R.string.hint_pergame_dpad_style),
                    showDivider = true,
                    onClick = { showDpadStyleDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.ctrl_overlay_fmt, rom.consoleSystem.label),
                    value = stringResource(R.string.overlay_subtitle),
                    hintText = stringResource(R.string.hint_pause_overlay),
                    showDivider = true,
                    onClick = { showOverlayPicker = true },
                )
            }
        }

        if (showAudio) {
            ConfigSection(title = stringResource(R.string.set_audio_title)) {
                ConfigRow(
                    title = stringResource(R.string.aud_latency_title),
                    value = audioLatencySummary,
                    hintText = stringResource(R.string.hint_pergame_audio_latency),
                    showDivider = false,
                    onClick = { showAudioLatencyDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.audio_stereo_panorama_title),
                    value = audioPanoramaSummary,
                    hintText = stringResource(R.string.hint_pergame_audio_panorama),
                    showDivider = true,
                    onClick = { showAudioPanoramaDialog = true },
                )
                ConfigRow(
                    title = stringResource(R.string.rom_details_cheats_tab),
                    value = stringResource(R.string.rom_config_cheats_summary_fmt, activeCheatsCount, romCheats.size),
                    enabled = activeCheatsCount > 0,
                    hintText = stringResource(R.string.hint_pergame_cheats),
                    showDivider = true,
                    onClick = { showDisableCheatsDialog = true },
                )
            }

            ConfigSection(title = stringResource(R.string.rom_config_section_saves)) {
                ConfigRow(
                    title = stringResource(R.string.rom_action_send_save_file),
                    value = stringResource(if (hasSaveFile) R.string.v870_ctx_sub_backup_sav else R.string.rom_save_file_missing),
                    hintText = stringResource(R.string.hint_pergame_saves),
                    showDivider = false,
                    onClick = onSendSaveFile,
                )
                ConfigRow(
                    title = stringResource(R.string.rom_action_import_save_file),
                    value = stringResource(R.string.v870_ctx_sub_restore_sav),
                    hintText = stringResource(R.string.hint_pergame_saves),
                    showDivider = true,
                    onClick = onImportSaveFile,
                )
                ConfigRow(
                    title = stringResource(R.string.rom_config_reset_stats),
                    value = stringResource(R.string.reset),
                    hintText = stringResource(R.string.hint_pergame_saves),
                    showDivider = true,
                    onClick = { showResetStatsDialog = true },
                )
            }
        }

        if (activeOverridesCount > 0 || selectedCategory == RomConfigCategory.ALL || !rom.isCloudSgw) {
            ConfigSection(title = stringResource(R.string.reset)) {
                if (activeOverridesCount > 0 || selectedCategory == RomConfigCategory.ALL) {
                    ConfigRow(
                        title = stringResource(R.string.rom_config_reset_all),
                        value = stringResource(R.string.reset),
                        enabled = activeOverridesCount > 0,
                        hintText = stringResource(R.string.hint_pergame_reset_all),
                        showDivider = false,
                        onClick = { showResetConfigDialog = true },
                    )
                }
                if (!rom.isCloudSgw) {
                    ConfigRow(
                        title = stringResource(R.string.rom_action_delete),
                        value = stringResource(R.string.rom_action_delete_sub),
                        hintText = stringResource(R.string.hint_pergame_delete),
                        showDivider = (activeOverridesCount > 0 || selectedCategory == RomConfigCategory.ALL),
                        onClick = onDeleteRom,
                    )
                }
            }
        }

        Spacer(Modifier.height(16.dp))
    }

    if (showSkinPicker) {
        UnifiedSkinBezelDialog(
            initialSystem = rom.consoleSystem,
            initialSection = 0,
            onDismiss = { showSkinPicker = false },
            onImportCustomPng = { targetSys ->
                pendingBezelSystem = targetSys
                bezelImportLauncher.launch(arrayOf("image/*"))
            },
        )
    }

    if (showOverlayPicker) {
        OverlayPickerDialog(
            initialSystem = rom.consoleSystem,
            onDismiss = { showOverlayPicker = false },
        )
    }

    if (showRenameDialog) {
        var draftName by remember(rom.customName) { mutableStateOf(rom.customName.ifBlank { rom.displayTitle }) }
        val onAccent = if (colors.green.luminance() > 0.45f) Color(0xFF0B0F14) else Color.White
        StormDsDialogScaffold(
            onDismiss = { showRenameDialog = false },
            title = stringResource(R.string.rom_config_custom_name),
            icon = Icons.Filled.Edit,
            maxWidth = 420.dp,
            maxHeightFraction = 0.85f,
            fillHeight = false,
        ) {
            Column(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(16.dp),
                verticalArrangement = Arrangement.spacedBy(12.dp),
            ) {
                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.surface2)
                        .border(1.2.dp, colors.green.copy(alpha = 0.5f), RoundedCornerShape(12.dp))
                        .padding(horizontal = 14.dp, vertical = 13.dp),
                ) {
                    if (draftName.isEmpty()) {
                        Text(
                            text = stringResource(R.string.rom_config_custom_name_hint),
                            color = colors.text3,
                            fontFamily = SpaceGrotesk,
                            fontSize = 14.sp,
                        )
                    }
                    BasicTextField(
                        value = draftName,
                        onValueChange = { draftName = it },
                        singleLine = true,
                        textStyle = TextStyle(
                            color = colors.text,
                            fontFamily = SpaceGrotesk,
                            fontSize = 14.5.sp,
                            fontWeight = FontWeight.Medium,
                        ),
                        cursorBrush = SolidColor(colors.green),
                        modifier = Modifier.fillMaxWidth(),
                    )
                }
                Row(horizontalArrangement = Arrangement.spacedBy(10.dp), modifier = Modifier.fillMaxWidth()) {
                    Box(
                        modifier = Modifier
                            .weight(1f)
                            .clip(RoundedCornerShape(12.dp))
                            .background(colors.surface2)
                            .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                            .clickable {
                                onSetCustomName("")
                                showRenameDialog = false
                            }
                            .padding(vertical = 11.dp),
                        contentAlignment = Alignment.Center,
                    ) {
                        Text(
                            text = stringResource(R.string.rom_config_reset_name),
                            color = colors.text2,
                            fontFamily = SpaceGrotesk,
                            fontSize = 13.sp,
                            fontWeight = FontWeight.Bold,
                        )
                    }
                    Box(
                        modifier = Modifier
                            .weight(1f)
                            .clip(RoundedCornerShape(12.dp))
                            .background(colors.green)
                            .clickable {
                                val clean = draftName.trim()
                                onSetCustomName(if (clean == rom.displayTitle) "" else clean)
                                showRenameDialog = false
                            }
                            .padding(vertical = 11.dp),
                        contentAlignment = Alignment.Center,
                    ) {
                        Text(
                            text = stringResource(R.string.save),
                            color = onAccent,
                            fontFamily = SpaceGrotesk,
                            fontSize = 13.sp,
                            fontWeight = FontWeight.Bold,
                        )
                    }
                }
            }
        }
    }

    if (showCoreDialog) {
        val currentIdx = coreOptions.indexOfFirst { it.first == rom.coreOverride }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_core_engine),
            icon = Icons.Filled.Tune,
            options = coreOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, stringResource(R.string.rom_config_core_unified))
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                onSetCoreOverride(coreOptions.getOrElse(idx) { coreOptions.first() }.first)
            },
            onDismiss = { showCoreDialog = false },
        )
    }

    if (showCompilerDialog) {
        val currentIdx = compilerOptions.indexOfFirst { it.first == overrides.compilerMode }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.storm_compiler_mode_title),
            icon = Icons.Filled.Bolt,
            options = compilerOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, stringResource(globalCompilerRes))
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = compilerOptions.getOrElse(idx) { compilerOptions.first() }.first
                updateOverrides { it.copy(compilerMode = chosen) }
            },
            onDismiss = { showCompilerDialog = false },
        )
    }

    if (showVideoFilterDialog) {
        val currentIdx = filterOptions.indexOfFirst { it.first == overrides.videoFilter }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.vid_builtin_filter),
            icon = Icons.Filled.Palette,
            options = filterOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, stringResource(globalFilterRes))
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = filterOptions.getOrElse(idx) { filterOptions.first() }.first
                updateOverrides { it.copy(videoFilter = chosen) }
            },
            onDismiss = { showVideoFilterDialog = false },
        )
    }

    if (showShaderDialog) {
        val shaderEntries = listOf(null to stringResource(R.string.use_global_with_value_fmt, globalShaderLabel)) +
            shaderPresets.map { p ->
                val label = if (p.path.isBlank()) stringResource(R.string.rom_config_off) else p.localizedName()
                p.path to label
            }
        val currentIdx = shaderEntries.indexOfFirst { it.first == overrides.shaderPathOverride }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.vid_shader_preset),
            icon = Icons.Filled.Palette,
            options = shaderEntries.map { StormChoiceOption(title = it.second) },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = shaderEntries.getOrElse(idx) { shaderEntries.first() }.first
                updateOverrides { it.copy(shaderPathOverride = chosen) }
            },
            onDismiss = { showShaderDialog = false },
        )
    }

    if (showAspectDialog) {
        val currentIdx = aspectOptions.indexOfFirst { it.first == overrides.aspectMode }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.vid_aspect),
            icon = Icons.Filled.AspectRatio,
            options = aspectOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, stringResource(globalAspectRes))
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = aspectOptions.getOrElse(idx) { aspectOptions.first() }.first
                updateOverrides { it.copy(aspectMode = chosen) }
            },
            onDismiss = { showAspectDialog = false },
        )
    }

    if (showResolutionDialog) {
        val currentIdx = resolutionOptions.indexOf(overrides.resolutionScale).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_resolution),
            icon = Icons.Filled.AspectRatio,
            options = resolutionOptions.map { sc ->
                val title = if (sc == -1) {
                    stringResource(R.string.use_global_with_value_fmt, "${cfg.resolutionScale}x")
                } else {
                    "${sc}x"
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = resolutionOptions.getOrElse(idx) { -1 }
                updateOverrides { it.copy(resolutionScale = chosen) }
            },
            onDismiss = { showResolutionDialog = false },
        )
    }

    if (showSkinEnabledDialog) {
        val currentIdx = skinEnabledOptions.indexOfFirst { it.first == overrides.consoleSkinEnabled }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_skin_enabled),
            icon = Icons.Filled.Palette,
            options = skinEnabledOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, globalSkinText)
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = skinEnabledOptions.getOrElse(idx) { skinEnabledOptions.first() }.first
                updateOverrides { it.copy(consoleSkinEnabled = chosen) }
            },
            onDismiss = { showSkinEnabledDialog = false },
        )
    }

    if (showBezelStyleDialog) {
        val currentIdx = bezelStyleOptions.indexOf(overrides.bezelStyle).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_bezel_style),
            icon = Icons.Filled.Palette,
            options = bezelStyleOptions.map { key ->
                val title = if (key.isBlank()) {
                    stringResource(R.string.use_global_with_value_fmt, globalBezelLabel)
                } else {
                    stringResource(SystemBezelStyle.fromKey(key).labelRes)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = bezelStyleOptions.getOrElse(idx) { "" }
                updateOverrides { it.copy(bezelStyle = chosen) }
            },
            onDismiss = { showBezelStyleDialog = false },
        )
    }

    if (showOverlayLayoutDialog) {
        val currentIdx = layoutPresetOptions.indexOf(overrides.overlayLayoutPreset).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_overlay_layout),
            icon = Icons.Filled.Tune,
            options = layoutPresetOptions.map { key ->
                val title = if (key.isBlank()) {
                    stringResource(R.string.use_global_with_value_fmt, layoutPresetLabel(globalOverlay.layoutPreset))
                } else {
                    layoutPresetLabel(key)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = layoutPresetOptions.getOrElse(idx) { "" }
                updateOverrides { it.copy(overlayLayoutPreset = chosen) }
            },
            onDismiss = { showOverlayLayoutDialog = false },
        )
    }

    if (showButtonStyleDialog) {
        val currentIdx = buttonStyleOptions.indexOf(overrides.buttonStyle).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_button_style),
            icon = Icons.Filled.Palette,
            options = buttonStyleOptions.map { key ->
                val title = if (key.isBlank()) {
                    stringResource(R.string.use_global_with_value_fmt, ButtonThemeManager.resolve(globalOverlay.buttonStyle).localizedLabel())
                } else {
                    ButtonThemeManager.resolve(key).localizedLabel()
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = buttonStyleOptions.getOrElse(idx) { "" }
                updateOverrides { it.copy(buttonStyle = chosen) }
            },
            onDismiss = { showButtonStyleDialog = false },
        )
    }

    if (showDpadStyleDialog) {
        val currentIdx = dpadOptions.indexOfFirst { it.first == overrides.leftControlMode }.coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.rom_config_dpad_style),
            icon = Icons.Filled.Tune,
            options = dpadOptions.map { (id, resId) ->
                val title = if (id == -1) {
                    stringResource(R.string.use_global_with_value_fmt, stringResource(globalDpadRes))
                } else {
                    stringResource(resId)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = dpadOptions.getOrElse(idx) { dpadOptions.first() }.first
                updateOverrides { it.copy(leftControlMode = chosen) }
            },
            onDismiss = { showDpadStyleDialog = false },
        )
    }

    if (showAudioLatencyDialog) {
        val currentIdx = latencyOptions.indexOf(overrides.audioLatencyMs).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.aud_latency_title),
            icon = Icons.Filled.Tune,
            options = latencyOptions.map { ms ->
                val title = if (ms == -1) {
                    stringResource(R.string.use_global_with_value_fmt, latencyLabel(cfg.audioLatencyMs))
                } else {
                    latencyLabel(ms)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = latencyOptions.getOrElse(idx) { -1 }
                updateOverrides { it.copy(audioLatencyMs = chosen) }
            },
            onDismiss = { showAudioLatencyDialog = false },
        )
    }

    if (showAudioPanoramaDialog) {
        val currentIdx = panoramaOptions.indexOf(overrides.audioStereoPanorama).coerceAtLeast(0)
        StormSettingsChoiceDialog(
            title = stringResource(R.string.audio_stereo_panorama_title),
            icon = Icons.Filled.Tune,
            options = panoramaOptions.map { lv ->
                val title = if (lv == -1) {
                    stringResource(R.string.use_global_with_value_fmt, panoramaLabel(cfg.audioStereoPanorama))
                } else {
                    panoramaLabel(lv)
                }
                StormChoiceOption(title = title)
            },
            selectedIndex = currentIdx,
            onSelect = { idx ->
                val chosen = panoramaOptions.getOrElse(idx) { -1 }
                updateOverrides { it.copy(audioStereoPanorama = chosen) }
            },
            onDismiss = { showAudioPanoramaDialog = false },
        )
    }

    if (showDisableCheatsDialog) {
        StormDsCompactConfirmDialog(
            onDismiss = { showDisableCheatsDialog = false },
            onConfirm = {
                val updated = romCheats.map { it.copy(enabled = false) }
                AtariPrefs.saveCheatsForRom(romKey, updated)
                romCheats = updated
                showDisableCheatsDialog = false
            },
            title = stringResource(R.string.rom_details_cheats_tab),
            message = stringResource(R.string.rom_config_cheats_disable_all),
            icon = Icons.Filled.RestartAlt,
            iconTint = colors.red,
            cancelLabel = stringResource(R.string.cancel),
            confirmLabel = stringResource(R.string.ok),
            confirmColor = colors.red,
        )
    }

    if (showResetStatsDialog) {
        StormDsCompactConfirmDialog(
            onDismiss = { showResetStatsDialog = false },
            onConfirm = {
                onResetPlayStats()
                showResetStatsDialog = false
                Toast.makeText(context, context.getString(R.string.rom_config_stats_reset_done), Toast.LENGTH_SHORT).show()
            },
            title = stringResource(R.string.rom_config_reset_stats),
            message = stringResource(R.string.rom_config_reset_stats_confirm),
            icon = Icons.Filled.RestartAlt,
            iconTint = colors.red,
            cancelLabel = stringResource(R.string.cancel),
            confirmLabel = stringResource(R.string.ok),
            confirmColor = colors.red,
        )
    }

    if (showResetConfigDialog) {
        StormDsCompactConfirmDialog(
            onDismiss = { showResetConfigDialog = false },
            onConfirm = {
                onSetCoreOverride(-1)
                if (rom.softPatchUri.isNotBlank()) onClearSoftPatch()
                PerGameSettingsStore.reset(context, romKey)
                overrides = PerGameOverrides()
                showResetConfigDialog = false
            },
            title = stringResource(R.string.rom_config_reset_all),
            message = stringResource(R.string.rom_config_reset_all_confirm),
            icon = Icons.Filled.RestartAlt,
            iconTint = colors.red,
            cancelLabel = stringResource(R.string.cancel),
            confirmLabel = stringResource(R.string.reset),
            confirmColor = colors.red,
        )
    }
}

@Composable
fun RomCheatsTab(
    rom: RomEntry,
    modifier: Modifier = Modifier,
) {
    val colors = watermelon
    val romKey = remember(rom.uriString, rom.md5) { RomRepository.getRomStorageKey(rom) }
    var cheats by remember(romKey) { mutableStateOf(AtariPrefs.getCheatsForRom(romKey)) }
    var searchQuery by remember(romKey) { mutableStateOf("") }
    var editingCheat by remember { mutableStateOf<CheatItem?>(null) }
    var showEditor by remember { mutableStateOf(false) }

    fun persist(next: List<CheatItem>) {
        cheats = next
        AtariPrefs.saveCheatsForRom(romKey, next)
    }

    val filteredCheats = remember(cheats, searchQuery) {
        val q = searchQuery.trim().lowercase(Locale.ROOT)
        if (q.isEmpty()) cheats
        else cheats.filter {
            it.name.lowercase(Locale.ROOT).contains(q) || it.code.lowercase(Locale.ROOT).contains(q)
        }
    }

    LazyColumn(
        modifier = modifier
            .fillMaxSize()
            .background(colors.bg)
            .padding(horizontal = 16.dp, vertical = 10.dp),
        verticalArrangement = Arrangement.spacedBy(8.dp),
        contentPadding = PaddingValues(bottom = 24.dp),
    ) {
        // STORM ATARI Pink-Magenta Gradient Header Card
        item(key = "cheats_header") {
            Box(
                modifier = Modifier
                    .fillMaxWidth()
                    .clip(RoundedCornerShape(14.dp))
                    .background(Brush.horizontalGradient(listOf(Color(0xFF831843), Color(0xFF4C0519))))
                    .padding(16.dp),
            ) {
                Column {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Icon(
                            imageVector = Icons.Filled.Bolt,
                            contentDescription = null,
                            tint = Color(0xFFFF0055),
                            modifier = Modifier.size(26.dp).padding(end = 8.dp),
                        )
                        Column(modifier = Modifier.weight(1f)) {
                            Text(
                                text = rom.displayTitle,
                                fontFamily = SpaceGrotesk,
                                fontWeight = FontWeight.Bold,
                                fontSize = 13.5.sp,
                                color = Color.White,
                                maxLines = 1,
                                overflow = TextOverflow.Ellipsis,
                            )
                            Text(
                                text = stringResource(R.string.rom_cheats_count_fmt, cheats.count { it.enabled }, cheats.size),
                                fontFamily = WatermelonMono,
                                fontSize = 10.sp,
                                color = Color.White.copy(alpha = 0.78f),
                            )
                        }
                    }

                    Spacer(Modifier.height(10.dp))

                    Row(
                        horizontalArrangement = Arrangement.spacedBy(8.dp),
                        modifier = Modifier.fillMaxWidth(),
                    ) {
                        Box(
                            modifier = Modifier
                                .weight(1f)
                                .clip(RoundedCornerShape(8.dp))
                                .background(Color(0xFFFF0055).copy(alpha = 0.45f))
                                .clickable {
                                    editingCheat = null
                                    showEditor = true
                                }
                                .padding(vertical = 8.dp, horizontal = 10.dp),
                            contentAlignment = Alignment.Center,
                        ) {
                            Row(verticalAlignment = Alignment.CenterVertically) {
                                Icon(Icons.Filled.Add, contentDescription = null, tint = Color.White, modifier = Modifier.size(16.dp))
                                Spacer(Modifier.width(6.dp))
                                Text(
                                    text = stringResource(R.string.rom_cheats_add),
                                    fontFamily = SpaceGrotesk,
                                    fontSize = 11.5.sp,
                                    fontWeight = FontWeight.Bold,
                                    color = Color.White,
                                )
                            }
                        }

                        if (cheats.any { it.enabled }) {
                            Box(
                                modifier = Modifier
                                    .weight(1f)
                                    .clip(RoundedCornerShape(8.dp))
                                    .background(Color.White.copy(alpha = 0.16f))
                                    .clickable { persist(cheats.map { it.copy(enabled = false) }) }
                                    .padding(vertical = 8.dp, horizontal = 10.dp),
                                contentAlignment = Alignment.Center,
                            ) {
                                Text(
                                    text = stringResource(R.string.rom_cheats_disable_all),
                                    fontFamily = SpaceGrotesk,
                                    fontSize = 11.5.sp,
                                    fontWeight = FontWeight.SemiBold,
                                    color = Color.White,
                                )
                            }
                        }
                    }
                }
            }
        }

        // Search Filter Bar
        if (cheats.isNotEmpty()) {
            item(key = "cheats_search") {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.surface2)
                        .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                        .padding(horizontal = 12.dp, vertical = 10.dp),
                    verticalAlignment = Alignment.CenterVertically,
                ) {
                    Icon(
                        imageVector = Icons.Filled.Search,
                        contentDescription = null,
                        tint = colors.text3,
                        modifier = Modifier.size(18.dp),
                    )
                    Spacer(Modifier.width(8.dp))
                    Box(modifier = Modifier.weight(1f)) {
                        if (searchQuery.isEmpty()) {
                            Text(
                                text = stringResource(R.string.rom_cheats_search_hint),
                                color = colors.text3,
                                fontSize = 13.sp,
                            )
                        }
                        BasicTextField(
                            value = searchQuery,
                            onValueChange = { searchQuery = it },
                            singleLine = true,
                            textStyle = TextStyle(color = colors.text, fontSize = 13.sp, fontFamily = SpaceGrotesk),
                            cursorBrush = SolidColor(Color(0xFFFF0055)),
                            modifier = Modifier.fillMaxWidth(),
                        )
                    }
                    if (searchQuery.isNotEmpty()) {
                        Icon(
                            imageVector = Icons.Filled.Close,
                            contentDescription = null,
                            tint = colors.text3,
                            modifier = Modifier
                                .size(18.dp)
                                .clickable { searchQuery = "" },
                        )
                    }
                }
            }
        }

        if (filteredCheats.isEmpty()) {
            item(key = "cheats_empty") {
                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.surface.copy(alpha = 0.6f))
                        .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                        .padding(24.dp),
                    contentAlignment = Alignment.Center,
                ) {
                    Column(horizontalAlignment = Alignment.CenterHorizontally) {
                        Icon(
                            Icons.Filled.Bolt,
                            contentDescription = null,
                            tint = Color(0xFFFF0055),
                            modifier = Modifier.size(36.dp),
                        )
                        Spacer(Modifier.height(8.dp))
                        Text(
                            text = stringResource(R.string.rom_cheats_empty_title),
                            fontFamily = SpaceGrotesk,
                            fontWeight = FontWeight.Bold,
                            fontSize = 14.sp,
                            color = colors.text,
                            textAlign = TextAlign.Center,
                        )
                        Spacer(Modifier.height(4.dp))
                        Text(
                            text = stringResource(R.string.rom_cheats_empty_desc),
                            fontFamily = Manrope,
                            fontSize = 12.sp,
                            color = colors.text3,
                            textAlign = TextAlign.Center,
                        )
                    }
                }
            }
        } else {
            items(filteredCheats, key = { it.id }) { cheat ->
                RealCheatCard(
                    cheat = cheat,
                    onToggle = { checked ->
                        persist(cheats.map { if (it.id == cheat.id) it.copy(enabled = checked) else it })
                    },
                    onEdit = {
                        editingCheat = cheat
                        showEditor = true
                    },
                    onDelete = {
                        persist(cheats.filterNot { it.id == cheat.id })
                    },
                )
            }
        }
    }

    if (showEditor) {
        var name by remember(editingCheat) { mutableStateOf(editingCheat?.name ?: "") }
        var code by remember(editingCheat) { mutableStateOf(editingCheat?.code ?: "") }
        val onAccent = if (colors.green.luminance() > 0.45f) Color(0xFF0B0F14) else Color.White

        StormDsDialogScaffold(
            onDismiss = { showEditor = false },
            title = stringResource(if (editingCheat == null) R.string.rom_cheats_add else R.string.rom_cheats_edit),
            icon = Icons.Filled.Bolt,
            iconTint = Color(0xFFFF0055),
            maxWidth = 460.dp,
            maxHeightFraction = 0.85f,
            fillHeight = false,
        ) {
            Column(
                modifier = Modifier
                    .fillMaxWidth()
                    .verticalScroll(rememberScrollState())
                    .padding(16.dp),
                verticalArrangement = Arrangement.spacedBy(12.dp),
            ) {
                Text(
                    text = stringResource(R.string.rom_cheats_name_label),
                    color = colors.text2,
                    fontFamily = SpaceGrotesk,
                    fontSize = 12.sp,
                    fontWeight = FontWeight.SemiBold,
                )
                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.surface2)
                        .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                        .padding(horizontal = 14.dp, vertical = 12.dp),
                ) {
                    if (name.isEmpty()) {
                        Text(stringResource(R.string.rom_cheats_name_label), color = colors.text3, fontSize = 14.sp)
                    }
                    BasicTextField(
                        value = name,
                        onValueChange = { name = it },
                        singleLine = true,
                        textStyle = TextStyle(color = colors.text, fontFamily = SpaceGrotesk, fontSize = 14.5.sp),
                        cursorBrush = SolidColor(colors.green),
                        modifier = Modifier.fillMaxWidth(),
                    )
                }

                Text(
                    text = stringResource(R.string.rom_cheats_code_label),
                    color = colors.text2,
                    fontFamily = SpaceGrotesk,
                    fontSize = 12.sp,
                    fontWeight = FontWeight.SemiBold,
                )
                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.surface2)
                        .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                        .padding(horizontal = 14.dp, vertical = 12.dp),
                ) {
                    if (code.isEmpty()) {
                        Text(stringResource(R.string.rom_cheats_code_label), color = colors.text3, fontSize = 13.sp)
                    }
                    BasicTextField(
                        value = code,
                        onValueChange = { code = it },
                        textStyle = TextStyle(color = Color(0xFF4ADE80), fontFamily = FontFamily.Monospace, fontSize = 13.sp),
                        cursorBrush = SolidColor(colors.green),
                        modifier = Modifier.fillMaxWidth(),
                    )
                }

                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .clip(RoundedCornerShape(12.dp))
                        .background(colors.green)
                        .clickable {
                            val cleanCode = code.trim()
                            if (cleanCode.isBlank()) return@clickable
                            val cleanName = name.trim().ifBlank { cleanCode.take(24) }
                            val existing = editingCheat
                            val updatedList = if (existing == null) {
                                cheats + CheatItem(
                                    id = UUID.randomUUID().toString(),
                                    name = cleanName,
                                    code = cleanCode,
                                    enabled = true,
                                )
                            } else {
                                cheats.map {
                                    if (it.id == existing.id) it.copy(name = cleanName, code = cleanCode) else it
                                }
                            }
                            persist(updatedList)
                            showEditor = false
                        }
                        .padding(vertical = 12.dp),
                    contentAlignment = Alignment.Center,
                ) {
                    Text(
                        text = stringResource(R.string.save),
                        color = onAccent,
                        fontFamily = SpaceGrotesk,
                        fontSize = 14.sp,
                        fontWeight = FontWeight.Bold,
                    )
                }
            }
        }
    }
}

@Composable
private fun RealCheatCard(
    cheat: CheatItem,
    onToggle: (Boolean) -> Unit,
    onEdit: () -> Unit,
    onDelete: () -> Unit,
) {
    val colors = watermelon
    var showCode by remember { mutableStateOf(false) }

    Box(
        modifier = Modifier
            .fillMaxWidth()
            .clip(RoundedCornerShape(12.dp))
            .background(colors.surface)
            .border(
                width = 1.dp,
                color = if (cheat.enabled) Color(0xFFFF0055).copy(alpha = 0.55f) else colors.line,
                shape = RoundedCornerShape(12.dp),
            )
            .clickable { showCode = !showCode }
            .padding(14.dp),
    ) {
        Column {
            Row(
                modifier = Modifier.fillMaxWidth(),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.SpaceBetween,
            ) {
                Column(modifier = Modifier.weight(1f).padding(end = 8.dp)) {
                    Text(
                        text = cheat.name,
                        fontFamily = SpaceGrotesk,
                        fontWeight = FontWeight.Bold,
                        fontSize = 13.sp,
                        color = if (cheat.enabled) Color(0xFFFF0055) else colors.text,
                        maxLines = 2,
                        overflow = TextOverflow.Ellipsis,
                    )
                }
                IconButton(onClick = onEdit, modifier = Modifier.size(30.dp)) {
                    Icon(Icons.Filled.Edit, contentDescription = stringResource(R.string.a11y_edit), tint = colors.text3, modifier = Modifier.size(16.dp))
                }
                IconButton(onClick = onDelete, modifier = Modifier.size(30.dp)) {
                    Icon(Icons.Filled.Delete, contentDescription = stringResource(R.string.a11y_delete), tint = colors.red, modifier = Modifier.size(16.dp))
                }
                Spacer(Modifier.width(4.dp))
                Switch(
                    checked = cheat.enabled,
                    onCheckedChange = onToggle,
                    colors = SwitchDefaults.colors(
                        checkedThumbColor = Color.White,
                        checkedTrackColor = Color(0xFFFF0055),
                        uncheckedThumbColor = colors.text.copy(alpha = 0.6f),
                        uncheckedTrackColor = colors.bg,
                    ),
                )
            }

            AnimatedVisibility(visible = showCode) {
                Column(modifier = Modifier.padding(top = 10.dp)) {
                    Box(
                        modifier = Modifier
                            .fillMaxWidth()
                            .clip(RoundedCornerShape(8.dp))
                            .background(Color.Black.copy(alpha = 0.35f))
                            .padding(10.dp),
                    ) {
                        Text(
                            text = cheat.code,
                            fontFamily = FontFamily.Monospace,
                            fontSize = 9.5.sp,
                            color = Color(0xFF4ADE80),
                            lineHeight = 14.sp,
                        )
                    }
                }
            }
        }
    }
}

@Composable
fun RomRetroAchievementsTab(
    isLoggedIn: Boolean,
    isLoading: Boolean,
    session: RaGameSession?,
    onOpenLogin: () -> Unit,
    onRetry: () -> Unit,
    modifier: Modifier = Modifier,
) {
    val colors = watermelon
    val context = LocalContext.current
    val scope = rememberCoroutineScope()
    var pendingQueueCount by remember { mutableIntStateOf(AtariPrefs.getRaPendingQueueCount()) }
    var syncingPending by remember { mutableStateOf(false) }
    var detailAchievement by remember { mutableStateOf<RaAchievementBadge?>(null) }

    if (!isLoggedIn) {
        Box(modifier = modifier.fillMaxSize().padding(24.dp), contentAlignment = Alignment.Center) {
            Column(
                horizontalAlignment = Alignment.CenterHorizontally,
                verticalArrangement = Arrangement.spacedBy(12.dp),
                modifier = Modifier
                    .fillMaxWidth()
                    .clip(RoundedCornerShape(16.dp))
                    .background(colors.surface)
                    .border(1.dp, colors.line, RoundedCornerShape(16.dp))
                    .padding(22.dp),
            ) {
                Icon(Icons.Filled.EmojiEvents, contentDescription = null, tint = WatermelonColors.gold, modifier = Modifier.size(38.dp))
                Text(
                    text = stringResource(R.string.ra_not_logged_in),
                    color = colors.text,
                    fontFamily = SpaceGrotesk,
                    fontSize = 15.sp,
                    fontWeight = FontWeight.Bold,
                    textAlign = TextAlign.Center,
                )
                val onAccent = if (colors.green.luminance() > 0.45f) Color(0xFF0B0F14) else Color.White
                Box(
                    modifier = Modifier
                        .clip(RoundedCornerShape(10.dp))
                        .background(colors.green)
                        .clickable(onClick = onOpenLogin)
                        .padding(horizontal = 18.dp, vertical = 10.dp),
                ) {
                    Text(
                        text = stringResource(R.string.ra_sign_in),
                        color = onAccent,
                        fontFamily = SpaceGrotesk,
                        fontSize = 13.sp,
                        fontWeight = FontWeight.Bold,
                    )
                }
            }
        }
        return
    }

    if (isLoading) {
        Box(modifier = modifier.fillMaxSize(), contentAlignment = Alignment.Center) {
            CircularProgressIndicator(color = colors.green)
        }
        return
    }

    if (session == null || session.achievements.isEmpty()) {
        Box(modifier = modifier.fillMaxSize().padding(24.dp), contentAlignment = Alignment.Center) {
            Column(
                horizontalAlignment = Alignment.CenterHorizontally,
                verticalArrangement = Arrangement.spacedBy(12.dp),
                modifier = Modifier
                    .fillMaxWidth()
                    .clip(RoundedCornerShape(16.dp))
                    .background(colors.surface)
                    .border(1.dp, colors.line, RoundedCornerShape(16.dp))
                    .padding(22.dp),
            ) {
                Icon(Icons.Filled.EmojiEvents, contentDescription = null, tint = colors.text3, modifier = Modifier.size(36.dp))
                Text(
                    text = stringResource(R.string.rom_ra_no_set),
                    color = colors.text2,
                    fontFamily = Manrope,
                    fontSize = 13.5.sp,
                    textAlign = TextAlign.Center,
                )
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    modifier = Modifier
                        .clip(RoundedCornerShape(10.dp))
                        .background(colors.surface2)
                        .border(1.dp, colors.line, RoundedCornerShape(10.dp))
                        .clickable(onClick = onRetry)
                        .padding(horizontal = 14.dp, vertical = 8.dp),
                ) {
                    Icon(Icons.Filled.Refresh, contentDescription = null, tint = colors.green, modifier = Modifier.size(16.dp))
                    Spacer(Modifier.width(6.dp))
                    Text(stringResource(R.string.retry), color = colors.text, fontFamily = SpaceGrotesk, fontWeight = FontWeight.SemiBold, fontSize = 12.5.sp)
                }
            }
        }
        return
    }

    Box(modifier = modifier.fillMaxSize()) {
        Column(modifier = Modifier.fillMaxSize()) {
            if (pendingQueueCount > 0) {
                Box(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(horizontal = 14.dp, vertical = 6.dp)
                        .clip(RoundedCornerShape(10.dp))
                        .background(Color(0xFF0284C7).copy(alpha = 0.2f))
                        .border(1.dp, Color(0xFF38BDF8).copy(alpha = 0.5f), RoundedCornerShape(10.dp))
                        .clickable(enabled = !syncingPending) {
                            scope.launch {
                                syncingPending = true
                                val flushed = RetroAchievementsClient.syncPendingSubmissions()
                                pendingQueueCount = AtariPrefs.getRaPendingQueueCount()
                                syncingPending = false
                                val msg = if (flushed > 0) {
                                    context.getString(R.string.rom_offline_sync_done, flushed)
                                } else {
                                    context.getString(R.string.rom_offline_sync_none)
                                }
                                Toast.makeText(context, msg, Toast.LENGTH_SHORT).show()
                            }
                        }
                        .padding(horizontal = 12.dp, vertical = 8.dp),
                ) {
                    Row(
                        modifier = Modifier.fillMaxWidth(),
                        verticalAlignment = Alignment.CenterVertically,
                        horizontalArrangement = Arrangement.SpaceBetween,
                    ) {
                        Text(
                            text = stringResource(R.string.ra_pending_count_fmt, pendingQueueCount),
                            fontFamily = SpaceGrotesk,
                            fontWeight = FontWeight.Bold,
                            fontSize = 11.5.sp,
                            color = colors.text,
                        )
                        Row(verticalAlignment = Alignment.CenterVertically) {
                            if (syncingPending) {
                                CircularProgressIndicator(
                                    color = Color(0xFF38BDF8),
                                    modifier = Modifier.size(12.dp),
                                    strokeWidth = 2.dp,
                                )
                                Spacer(Modifier.width(6.dp))
                            }
                            Text(
                                text = stringResource(R.string.rom_offline_sync_now),
                                fontFamily = SpaceGrotesk,
                                fontWeight = FontWeight.Bold,
                                fontSize = 11.sp,
                                color = Color(0xFF38BDF8),
                            )
                        }
                    }
                }
            }

            WatermelonAchievementList(
                session = session,
                modifier = Modifier.weight(1f).fillMaxWidth(),
                onAchievementSelected = { detailAchievement = it },
                onOpenWeb = {
                    runCatching {
                        context.startActivity(Intent(Intent.ACTION_VIEW, Uri.parse(session.webUrl)))
                    }
                },
            )
        }

        detailAchievement?.let { ach ->
            AchievementDetailOverlay(
                achievement = ach,
                onClose = { detailAchievement = null },
            )
        }
    }
}

@Composable
fun RomOfflineAchievementsTab(
    isRaLoggedIn: Boolean = AtariPrefs.getRaUsername().isNotBlank() && AtariPrefs.getRaToken().isNotBlank(),
    hasCachedAchievements: Boolean = AtariPrefs.getCachedRaGameIds().isNotEmpty(),
    modifier: Modifier = Modifier,
) {
    val colors = watermelon
    val context = LocalContext.current
    val scope = rememberCoroutineScope()
    var offlineSoftcore by remember { mutableStateOf(AtariPrefs.isRaOfflineSoftcore()) }
    var queueCount by remember { mutableIntStateOf(AtariPrefs.getRaPendingQueueCount()) }
    var queueRaw by remember { mutableStateOf(AtariPrefs.getRaPendingQueueJson()) }
    var syncing by remember { mutableStateOf(false) }

    val queueEntries = remember(queueRaw) {
        val arr = runCatching { JSONArray(queueRaw) }.getOrNull() ?: JSONArray()
        (0 until arr.length()).mapNotNull { i ->
            val obj = arr.optJSONObject(i) ?: return@mapNotNull null
            val kind = obj.optString("kind", "achievement")
            val id = obj.optInt("id", 0)
            val hc = obj.optBoolean("hardcore", false)
            Triple(kind, id, hc)
        }
    }
    val softcoreQueuedCount = remember(queueEntries) { queueEntries.count { !it.third } }
    val hardcoreQueuedCount = remember(queueEntries) { queueEntries.count { it.third } }

    val isEnabled = isRaLoggedIn && hasCachedAchievements
    val bannerTitleRes = when {
        !isRaLoggedIn -> R.string.offline_ach_status_not_logged_in
        !hasCachedAchievements -> R.string.offline_ach_status_no_cache
        else -> R.string.offline_ach_status_enabled
    }

    Column(
        modifier = modifier
            .fillMaxSize()
            .verticalScroll(rememberScrollState())
            .padding(16.dp),
        verticalArrangement = Arrangement.spacedBy(12.dp),
    ) {
        // Status Hero Gradient Banner (1:1 STORM ATARI OfflineAchievementsStatusUi)
        Box(
            modifier = Modifier
                .fillMaxWidth()
                .clip(RoundedCornerShape(14.dp))
                .background(
                    Brush.horizontalGradient(
                        if (isEnabled) listOf(Color(0xFF064E3B), Color(0xFF022C22))
                        else listOf(Color(0xFF451A03), Color(0xFF1C1917)),
                    ),
                )
                .border(
                    1.dp,
                    if (isEnabled) Color(0xFF10B981).copy(alpha = 0.5f) else Color(0xFFF59E0B).copy(alpha = 0.5f),
                    RoundedCornerShape(14.dp),
                )
                .padding(16.dp),
        ) {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Box(
                    modifier = Modifier
                        .size(12.dp)
                        .clip(RoundedCornerShape(6.dp))
                        .background(if (isEnabled) Color(0xFF10B981) else Color(0xFFF59E0B)),
                )
                Spacer(Modifier.width(10.dp))
                Column {
                    Text(
                        text = stringResource(bannerTitleRes),
                        fontFamily = SpaceGrotesk,
                        fontWeight = FontWeight.Bold,
                        fontSize = 12.5.sp,
                        color = Color.White,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                    )
                    Text(
                        text = stringResource(R.string.rom_offline_queue_title),
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        fontFamily = WatermelonMono,
                        fontSize = 9.5.sp,
                        color = Color.White.copy(alpha = 0.75f),
                    )
                }
            }
        }

        // 2-Column Softcore (#38BDF8) vs Hardcore (#FBBF24) Ledger Cards
        Row(
            modifier = Modifier.fillMaxWidth(),
            horizontalArrangement = Arrangement.spacedBy(8.dp),
        ) {
            Box(
                modifier = Modifier
                    .weight(1f)
                    .clip(RoundedCornerShape(12.dp))
                    .background(colors.surface)
                    .border(1.dp, Color(0xFF0284C7).copy(alpha = 0.35f), RoundedCornerShape(12.dp))
                    .padding(12.dp),
            ) {
                Column {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Box(
                            modifier = Modifier
                                .size(8.dp)
                                .clip(RoundedCornerShape(4.dp))
                                .background(Color(0xFF38BDF8)),
                        )
                        Spacer(Modifier.width(6.dp))
                        Text(
                            text = stringResource(R.string.ra_mode_softcore),
                            fontFamily = SpaceGrotesk,
                            fontSize = 10.sp,
                            fontWeight = FontWeight.Bold,
                            color = Color(0xFF38BDF8),
                        )
                    }
                    Spacer(Modifier.height(6.dp))
                    Text(
                        text = softcoreQueuedCount.toString(),
                        fontFamily = WatermelonMono,
                        fontSize = 15.sp,
                        fontWeight = FontWeight.Bold,
                        color = colors.text,
                    )
                    Text(
                        text = stringResource(R.string.ra_softcore_badge),
                        fontFamily = WatermelonMono,
                        fontSize = 8.5.sp,
                        color = colors.text3,
                    )
                }
            }

            Box(
                modifier = Modifier
                    .weight(1f)
                    .clip(RoundedCornerShape(12.dp))
                    .background(colors.surface)
                    .border(1.dp, Color(0xFFD97706).copy(alpha = 0.35f), RoundedCornerShape(12.dp))
                    .padding(12.dp),
            ) {
                Column {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Box(
                            modifier = Modifier
                                .size(8.dp)
                                .clip(RoundedCornerShape(4.dp))
                                .background(Color(0xFFFBBF24)),
                        )
                        Spacer(Modifier.width(6.dp))
                        Text(
                            text = stringResource(R.string.ra_mode_hardcore),
                            fontFamily = SpaceGrotesk,
                            fontSize = 10.sp,
                            fontWeight = FontWeight.Bold,
                            color = Color(0xFFFBBF24),
                        )
                    }
                    Spacer(Modifier.height(6.dp))
                    Text(
                        text = hardcoreQueuedCount.toString(),
                        fontFamily = WatermelonMono,
                        fontSize = 15.sp,
                        fontWeight = FontWeight.Bold,
                        color = colors.text,
                    )
                    Text(
                        text = stringResource(R.string.ra_mode_hardcore).uppercase(),
                        fontFamily = WatermelonMono,
                        fontSize = 8.5.sp,
                        color = colors.text3,
                    )
                }
            }
        }

        // Cache Status & Offline Queue Toggle Card
        StormDsSwitchPreferenceCard(
            title = stringResource(R.string.ra_offline_softcore),
            summary = if (queueCount == 0) {
                stringResource(R.string.rom_offline_queue_empty)
            } else {
                stringResource(R.string.rom_offline_queue_count, queueCount)
            },
            checked = offlineSoftcore,
            onCheckedChange = {
                offlineSoftcore = it
                AtariPrefs.setRaOfflineSoftcore(it)
            },
            icon = Icons.Filled.CloudSync,
            horizontalPadding = 0.dp,
        )

        if (queueEntries.isNotEmpty()) {
            Column(
                modifier = Modifier
                    .fillMaxWidth()
                    .clip(RoundedCornerShape(12.dp))
                    .background(colors.surface)
                    .border(1.dp, colors.line, RoundedCornerShape(12.dp))
                    .padding(12.dp),
                verticalArrangement = Arrangement.spacedBy(6.dp),
            ) {
                queueEntries.forEachIndexed { idx, (kind, id, hc) ->
                    Row(
                        modifier = Modifier
                            .fillMaxWidth()
                            .clip(RoundedCornerShape(8.dp))
                            .background(colors.surface2)
                            .padding(horizontal = 10.dp, vertical = 8.dp),
                        horizontalArrangement = Arrangement.SpaceBetween,
                        verticalAlignment = Alignment.CenterVertically,
                    ) {
                        val kindLabel = if (kind.equals("leaderboard", ignoreCase = true)) {
                            stringResource(R.string.ra_kind_leaderboard)
                        } else {
                            stringResource(R.string.ra_kind_achievement)
                        }
                        Text(
                            text = "${idx + 1}. $kindLabel #$id",
                            color = colors.text,
                            fontFamily = WatermelonMono,
                            fontSize = 11.5.sp,
                        )
                        Text(
                            text = stringResource(if (hc) R.string.ra_mode_hardcore else R.string.ra_softcore_badge),
                            color = if (hc) WatermelonColors.gold else colors.green,
                            fontFamily = WatermelonMono,
                            fontSize = 10.sp,
                            fontWeight = FontWeight.Bold,
                        )
                    }
                }
            }
        }

        if (syncing) {
            LinearProgressIndicator(
                modifier = Modifier.fillMaxWidth(),
                color = Color(0xFFFF0055),
            )
        }

        // Full-Width Pink-Crimson Sync Action Button (0xFFFF0055 -> 0xFFBE123C)
        Box(
            modifier = Modifier
                .fillMaxWidth()
                .clip(RoundedCornerShape(10.dp))
                .background(Brush.horizontalGradient(listOf(Color(0xFFFF0055), Color(0xFFBE123C))))
                .clickable(enabled = !syncing) {
                    scope.launch {
                        syncing = true
                        val flushed = RetroAchievementsClient.syncPendingSubmissions()
                        queueCount = AtariPrefs.getRaPendingQueueCount()
                        queueRaw = AtariPrefs.getRaPendingQueueJson()
                        syncing = false
                        val msg = if (flushed > 0) {
                            context.getString(R.string.rom_offline_sync_done, flushed)
                        } else {
                            context.getString(R.string.rom_offline_sync_none)
                        }
                        Toast.makeText(context, msg, Toast.LENGTH_SHORT).show()
                    }
                }
                .padding(vertical = 12.dp),
            contentAlignment = Alignment.Center,
        ) {
            Row(verticalAlignment = Alignment.CenterVertically) {
                if (syncing) {
                    CircularProgressIndicator(color = Color.White, modifier = Modifier.size(16.dp), strokeWidth = 2.dp)
                    Spacer(Modifier.width(8.dp))
                }
                Text(
                    text = if (syncing) "..." else stringResource(R.string.rom_offline_sync_now),
                    fontFamily = SpaceGrotesk,
                    fontWeight = FontWeight.Bold,
                    fontSize = 12.5.sp,
                    color = Color.White,
                )
            }
        }
    }
}

@Composable
private fun ConfigSection(
    title: String? = null,
    modifier: Modifier = Modifier,
    content: @Composable androidx.compose.foundation.layout.ColumnScope.() -> Unit,
) {
    Column(modifier = modifier.fillMaxWidth().padding(horizontal = 16.dp)) {
        if (title != null) {
            WatermelonSectionLabel(title)
        } else {
            Spacer(Modifier.size(12.dp))
        }
        WatermelonCard(content = content)
    }
}

@Composable
private fun ConfigRow(
    title: String,
    value: String,
    enabled: Boolean = true,
    showDivider: Boolean = false,
    hintText: String? = null,
    onClick: () -> Unit,
) {
    val colors = watermelon
    if (showDivider) {
        WatermelonRowSeparator()
    }
    Row(
        modifier = Modifier
            .fillMaxWidth()
            .let { if (enabled) it.clickable(onClick = onClick) else it }
            .alpha(if (enabled) 1f else 0.45f)
            .heightIn(min = 48.dp)
            .padding(horizontal = 15.dp, vertical = 13.dp),
        verticalAlignment = Alignment.CenterVertically,
    ) {
        Row(
            verticalAlignment = Alignment.CenterVertically,
            modifier = Modifier.weight(1f),
        ) {
            Text(
                text = title,
                color = colors.text,
                fontSize = 13.5.sp,
                lineHeight = 17.sp,
                fontWeight = FontWeight.Medium,
                maxLines = 2,
                overflow = TextOverflow.Ellipsis,
                modifier = Modifier.weight(1f, fill = false),
            )
            if (!hintText.isNullOrBlank()) {
                Spacer(Modifier.width(4.dp))
                StormHintTrigger(
                    title = title,
                    message = hintText,
                    iconSize = 14.dp,
                    modifier = Modifier.size(22.dp),
                )
            }
        }
        Spacer(Modifier.width(10.dp))
        Row(
            verticalAlignment = Alignment.CenterVertically,
            modifier = Modifier.widthIn(max = 200.dp),
        ) {
            Text(
                text = value,
                color = colors.text2,
                fontSize = 12.5.sp,
                lineHeight = 15.sp,
                textAlign = TextAlign.End,
                maxLines = 2,
                overflow = TextOverflow.Ellipsis,
            )
            Icon(
                imageVector = Icons.AutoMirrored.Filled.KeyboardArrowRight,
                contentDescription = null,
                tint = colors.text3,
                modifier = Modifier.size(17.dp).padding(start = 1.dp),
            )
        }
    }
}

@Composable
private fun ConfigToggleRow(
    title: String,
    subtitle: String? = null,
    isOn: Boolean,
    enabled: Boolean = true,
    showDivider: Boolean = false,
    hintText: String? = null,
    onToggle: (Boolean) -> Unit,
) {
    val colors = watermelon
    if (showDivider) {
        WatermelonRowSeparator()
    }
    Row(
        modifier = Modifier
            .fillMaxWidth()
            .let { if (enabled) it.clickable { onToggle(!isOn) } else it }
            .alpha(if (enabled) 1f else 0.45f)
            .heightIn(min = 48.dp)
            .padding(horizontal = 15.dp, vertical = 13.dp),
        verticalAlignment = Alignment.CenterVertically,
    ) {
        Column(modifier = Modifier.weight(1f), verticalArrangement = Arrangement.Center) {
            Row(verticalAlignment = Alignment.CenterVertically) {
                Text(
                    text = title,
                    color = colors.text,
                    fontSize = 13.5.sp,
                    lineHeight = 17.sp,
                    fontWeight = FontWeight.Medium,
                    maxLines = 2,
                    overflow = TextOverflow.Ellipsis,
                    modifier = Modifier.weight(1f, fill = false),
                )
                val resolvedHint = hintText?.takeIf { it.isNotBlank() } ?: subtitle?.takeIf { it.isNotBlank() }
                if (resolvedHint != null) {
                    Spacer(Modifier.width(4.dp))
                    StormHintTrigger(
                        title = title,
                        message = resolvedHint,
                        iconSize = 14.dp,
                        modifier = Modifier.size(22.dp),
                    )
                }
            }
            if (subtitle != null) {
                Text(
                    text = subtitle,
                    color = colors.text3,
                    fontSize = 11.5.sp,
                    lineHeight = 14.sp,
                    maxLines = 2,
                    overflow = TextOverflow.Ellipsis,
                    modifier = Modifier.padding(top = 2.dp),
                )
            }
        }
        Spacer(Modifier.width(12.dp))
        WatermelonSwitch(
            checked = isOn,
            onCheckedChange = if (enabled) onToggle else null,
            enabled = enabled,
        )
    }
}
