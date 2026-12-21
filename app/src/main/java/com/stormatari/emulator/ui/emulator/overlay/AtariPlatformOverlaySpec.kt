package com.stormatari.emulator.ui.emulator.overlay

/**
 * Authentic per-platform Atari controller layout specifications (E254).
 * Kept modular (<= 650 LOC) with edge-hugging bezel-invariant rails (E295).
 */
enum class AtariControlKey(val bit: Int, val label: String) {
    FIRE(1 shl 0, "FIRE"),
    FIRE2(1 shl 1, "FIRE 2"),
    SELECT(1 shl 2, "SELECT"),
    START(1 shl 3, "START"),
    RIGHT(1 shl 4, "RIGHT"),
    LEFT(1 shl 5, "LEFT"),
    UP(1 shl 6, "UP"),
    DOWN(1 shl 7, "DOWN"),
    RESET(1 shl 8, "RESET"),
    PAUSE(1 shl 9, "PAUSE"),
    COLOR_BW(1 shl 10, "COLOR/BW"),
    DIFF_A(1 shl 11, "DIFF A"),
    DIFF_B(1 shl 12, "DIFF B"),
    KEYPAD_0(1 shl 16, "0"),
    KEYPAD_1(1 shl 17, "1"),
    KEYPAD_2(1 shl 18, "2"),
    KEYPAD_3(1 shl 19, "3"),
    KEYPAD_4(1 shl 20, "4"),
    KEYPAD_5(1 shl 21, "5"),
    KEYPAD_6(1 shl 22, "6"),
    KEYPAD_7(1 shl 23, "7"),
    KEYPAD_8(1 shl 24, "8"),
    KEYPAD_9(1 shl 25, "9"),
    KEYPAD_STAR(1 shl 26, "*"),
    KEYPAD_HASH(1 shl 27, "#"),
}

data class AtariPlatformOverlaySpec(
    val platformKey: String,
    val displayName: String,
    val hasDualFire: Boolean,
    val hasAnalogStick: Boolean,
    val hasNumericKeypad: Boolean,
    val hasConsoleSwitches: Boolean,
    val hasSoftKeyboardToggle: Boolean,
    val primarySwitches: List<AtariControlKey>,
    val keypadKeys: List<AtariControlKey> = emptyList(),
)

object AtariOverlayCatalog {
    val NUMERIC_KEYPAD_12 = listOf(
        AtariControlKey.KEYPAD_1, AtariControlKey.KEYPAD_2, AtariControlKey.KEYPAD_3,
        AtariControlKey.KEYPAD_4, AtariControlKey.KEYPAD_5, AtariControlKey.KEYPAD_6,
        AtariControlKey.KEYPAD_7, AtariControlKey.KEYPAD_8, AtariControlKey.KEYPAD_9,
        AtariControlKey.KEYPAD_STAR, AtariControlKey.KEYPAD_0, AtariControlKey.KEYPAD_HASH,
    )

    val ATARI_2600 = AtariPlatformOverlaySpec(
        platformKey = "atari_2600",
        displayName = "Atari 2600 CX40",
        hasDualFire = false,
        hasAnalogStick = false,
        hasNumericKeypad = false,
        hasConsoleSwitches = true,
        hasSoftKeyboardToggle = false,
        primarySwitches = listOf(
            AtariControlKey.RESET,
            AtariControlKey.SELECT,
            AtariControlKey.COLOR_BW,
            AtariControlKey.DIFF_A,
            AtariControlKey.DIFF_B,
        ),
    )

    val COLECO_GEMINI = AtariPlatformOverlaySpec(
        platformKey = "coleco_gemini",
        displayName = "Coleco Gemini Dual-Stick",
        hasDualFire = false,
        hasAnalogStick = false,
        hasNumericKeypad = false,
        hasConsoleSwitches = true,
        hasSoftKeyboardToggle = false,
        primarySwitches = ATARI_2600.primarySwitches,
    )

    val ATARI_5200 = AtariPlatformOverlaySpec(
        platformKey = "atari_5200",
        displayName = "Atari 5200 SuperSystem",
        hasDualFire = true,
        hasAnalogStick = true,
        hasNumericKeypad = true,
        hasConsoleSwitches = false,
        hasSoftKeyboardToggle = false,
        primarySwitches = listOf(
            AtariControlKey.START,
            AtariControlKey.PAUSE,
            AtariControlKey.RESET,
        ),
        keypadKeys = NUMERIC_KEYPAD_12,
    )

    val ATARI_7800 = AtariPlatformOverlaySpec(
        platformKey = "atari_7800",
        displayName = "Atari 7800 ProLine",
        hasDualFire = true,
        hasAnalogStick = false,
        hasNumericKeypad = false,
        hasConsoleSwitches = true,
        hasSoftKeyboardToggle = false,
        primarySwitches = listOf(
            AtariControlKey.PAUSE,
            AtariControlKey.SELECT,
            AtariControlKey.RESET,
        ),
    )

    val ATARI_XEGS = AtariPlatformOverlaySpec(
        platformKey = "atari_xegs",
        displayName = "Atari XEGS",
        hasDualFire = false,
        hasAnalogStick = false,
        hasNumericKeypad = false,
        hasConsoleSwitches = false,
        hasSoftKeyboardToggle = true,
        primarySwitches = listOf(
            AtariControlKey.START,
            AtariControlKey.SELECT,
            AtariControlKey.RESET,
        ),
    )

    fun forPlatformKey(key: String?): AtariPlatformOverlaySpec = when (key?.lowercase()) {
        "coleco_gemini" -> COLECO_GEMINI
        "atari_5200" -> ATARI_5200
        "atari_7800" -> ATARI_7800
        "atari_xegs" -> ATARI_XEGS
        else -> ATARI_2600
    }
}
