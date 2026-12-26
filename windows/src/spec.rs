// Generated per emulator by the STORM Rust migration generator.
// Do not put secrets or personal tokens in this file.

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
#[allow(dead_code)]
pub enum AbiKind {
    Standard,
    Saturn,
    Spectrum,
    Windos,
    StormDs,
    Libretro3ds,
}

#[derive(Debug, Clone, Copy)]
#[allow(dead_code)]
pub struct EmulatorSpec {
    pub abi_kind: AbiKind,
    pub app_name: &'static str,
    pub slug: &'static str,
    pub gh_repo: &'static str,
    pub sgw_slug: &'static str,
    pub dll_name: &'static str,
    pub companion_dlls: &'static [&'static str],
    pub symbol_prefix: &'static str,
    pub platforms: &'static [&'static str],
    pub sgw_platform_ids: &'static [u32],
    pub libretro_systems: &'static [&'static str],
    pub rom_extensions: &'static [&'static str],
    pub has_dual_screen: bool,
    pub has_touch: bool,
    pub has_lightgun: bool,
    pub has_mic: bool,
    pub has_nfc: bool,
    pub has_disc_swap: bool,
    pub has_rumble: bool,
    pub has_vmu: bool,
    pub has_keyboard: bool,
    pub has_12key: bool,
    pub has_turbo: bool,
    pub has_lid_close: bool,
    pub default_aspect: &'static str,
    pub buttons_spec_json: &'static str,
}

pub const APP_NAME: &str = "STORM ATARI";
pub const SLUG: &str = "ATARI";
pub const GH_REPO: &str = "STORM_ATARI";
pub const SGW_SLUG: &str = "STORM_ATARI";

pub const SPEC: EmulatorSpec = EmulatorSpec {
    abi_kind: AbiKind::Standard,
    app_name: "STORM ATARI",
    slug: "ATARI",
    gh_repo: "STORM_ATARI",
    sgw_slug: "STORM_ATARI",
    dll_name: "storm_atari_core.dll",
    companion_dlls: &["storm_atari_stella.dll", "storm_atari_atari800.dll", "storm_atari_prosystem.dll"],
    symbol_prefix: "storm_atari",
    platforms: &["Atari 2600", "Atari 5200", "Atari 7800", "Atari 8-bit", "Atari XEGS"],
    sgw_platform_ids: &[41, 508, 43, 50],
    libretro_systems: &["Atari_-_2600", "Atari_-_5200", "Atari_-_7800", "Atari_-_8-bit"],
    rom_extensions: &["a26", "a52", "a78", "xex", "atr", "car", "bin", "rom", "zip", "7z"],
    has_dual_screen: false,
    has_touch: false,
    has_lightgun: false,
    has_mic: false,
    has_nfc: false,
    has_disc_swap: false,
    has_rumble: true,
    has_vmu: false,
    has_keyboard: true,
    has_12key: true,
    has_turbo: false,
    has_lid_close: false,
    default_aspect: "4:3",
    buttons_spec_json: r#"{"short_name": "ATARI", "buttons": ["UP", "DOWN", "LEFT", "RIGHT", "SELECT", "START", "FIRE", "FIRE2"], "has_turbo": false, "has_keypad": true, "has_dual_screen": false, "has_vmu": false}"#,
};
