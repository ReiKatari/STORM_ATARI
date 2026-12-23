package com.stormatari.emulator.ui.emulator.overlay

import androidx.compose.animation.AnimatedVisibility
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.gestures.detectTapGestures
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.ExperimentalLayoutApi
import androidx.compose.foundation.layout.FlowRow
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.sizeIn
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.input.pointer.pointerInput
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import com.stormatari.emulator.model.ConsoleSystem
import com.stormatari.emulator.ui.theme.WatermelonMono

/**
 * Collapsible Atari platform-specific switches & keypad dock (E312 / Phase-2 controls).
 * Default collapsed on narrow viewports so gameplay controls never overlap.
 */
fun consoleSystemToAtariKey(system: ConsoleSystem): String = when (system) {
    ConsoleSystem.COLECO_GEMINI -> "coleco_gemini"
    ConsoleSystem.ATARI_2600_JR -> "atari_2600"
    ConsoleSystem.ATARI_5200 -> "atari_5200"
    ConsoleSystem.ATARI_7800 -> "atari_7800"
    ConsoleSystem.ATARI_XEGS -> "atari_xegs"
    else -> "atari_2600"
}

@OptIn(ExperimentalLayoutApi::class)
@Composable
fun AtariExtraControlsDock(
    system: ConsoleSystem,
    accent: Color,
    onExtraKeyChanged: (bit: Int, pressed: Boolean) -> Unit,
    modifier: Modifier = Modifier,
) {
    val spec = remember(system) { AtariOverlayCatalog.forPlatformKey(consoleSystemToAtariKey(system)) }
    if (!spec.hasNumericKeypad && !spec.hasConsoleSwitches && !spec.hasSoftKeyboardToggle) return

    var expanded by remember(spec.platformKey) { mutableStateOf(false) }
    val toggleLabel = when {
        spec.hasNumericKeypad -> if (expanded) "KEYPAD -" else "KEYPAD +"
        spec.hasSoftKeyboardToggle -> if (expanded) "KBD -" else "KBD +"
        else -> if (expanded) "SW -" else "SW +"
    }

    Column(
        modifier = modifier,
        horizontalAlignment = Alignment.CenterHorizontally,
        verticalArrangement = Arrangement.spacedBy(4.dp),
    ) {
        Box(
            modifier = Modifier
                .clip(RoundedCornerShape(10.dp))
                .background(if (expanded) accent.copy(alpha = 0.28f) else Color(0xCC111827))
                .border(1.dp, accent.copy(alpha = 0.65f), RoundedCornerShape(10.dp))
                .pointerInput(Unit) {
                    detectTapGestures(onTap = { expanded = !expanded })
                }
                .padding(horizontal = 10.dp, vertical = 5.dp),
            contentAlignment = Alignment.Center,
        ) {
            Text(
                text = toggleLabel,
                color = Color.White,
                fontFamily = WatermelonMono,
                fontSize = 10.sp,
                fontWeight = FontWeight.Bold,
                maxLines = 1,
                overflow = TextOverflow.Ellipsis,
            )
        }

        AnimatedVisibility(visible = expanded) {
            FlowRow(
                modifier = Modifier
                    .clip(RoundedCornerShape(12.dp))
                    .background(Color(0xE60B0F1A))
                    .border(1.dp, accent.copy(alpha = 0.45f), RoundedCornerShape(12.dp))
                    .padding(6.dp),
                horizontalArrangement = Arrangement.spacedBy(4.dp),
                verticalArrangement = Arrangement.spacedBy(4.dp),
                maxItemsInEachRow = if (spec.hasNumericKeypad) 3 else 4,
            ) {
                spec.primarySwitches.forEach { key ->
                    AtariDockKeyChip(key = key, accent = accent, onExtraKeyChanged = onExtraKeyChanged)
                }
                if (spec.hasNumericKeypad) {
                    spec.keypadKeys.forEach { key ->
                        AtariDockKeyChip(key = key, accent = accent, onExtraKeyChanged = onExtraKeyChanged)
                    }
                }
            }
        }
    }
}

@Composable
private fun AtariDockKeyChip(
    key: AtariControlKey,
    accent: Color,
    onExtraKeyChanged: (bit: Int, pressed: Boolean) -> Unit,
) {
    var pressed by remember(key.bit) { mutableStateOf(false) }
    Box(
        modifier = Modifier
            .sizeIn(minWidth = 34.dp, minHeight = 30.dp)
            .clip(RoundedCornerShape(7.dp))
            .background(if (pressed) accent.copy(alpha = 0.48f) else Color(0xCC1E293B))
            .border(1.dp, if (pressed) Color.White else accent.copy(alpha = 0.50f), RoundedCornerShape(7.dp))
            .pointerInput(key.bit) {
                detectTapGestures(
                    onPress = {
                        pressed = true
                        onExtraKeyChanged(key.bit, true)
                        try {
                            tryAwaitRelease()
                        } finally {
                            pressed = false
                            onExtraKeyChanged(key.bit, false)
                        }
                    }
                )
            }
            .padding(horizontal = 6.dp, vertical = 4.dp),
        contentAlignment = Alignment.Center,
    ) {
        Text(
            text = key.label,
            color = Color.White,
            fontFamily = WatermelonMono,
            fontSize = 9.5.sp,
            fontWeight = FontWeight.Bold,
            maxLines = 1,
            overflow = TextOverflow.Ellipsis,
        )
    }
}
