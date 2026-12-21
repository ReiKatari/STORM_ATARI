# STORM ATARI 1.0.0

Multi-system classic Atari emulator for Android (ARM64, ARMv7a, x86_64) and Windows x64.

## Supported Platforms

| Platform | SGW Key | Core Engine | File Extensions |
| --- | --- | --- | --- |
| Atari 2600 | `atari_2600` | Stella (`7d1361e407e6`) | `.a26`, `.bin`, `.rom` |
| Coleco Gemini | `coleco_gemini` | Stella (`7d1361e407e6`) | `.a26`, `.bin`, `.rom` |
| Atari 5200 | `atari_5200` | Atari800 (`05debffb99f6`) | `.a52`, `.bin`, `.rom` |
| Atari 7800 | `atari_7800` | ProSystem (`8a88014287c7`) | `.a78`, `.bin`, `.rom` |
| Atari XEGS | `atari_xegs` | Atari800 (`05debffb99f6`) | `.xex`, `.atr`, `.xfd`, `.atx`, `.car`, `.cas` |

## Optional BIOS Files

Atari 5200 and Atari XEGS ship with Altirra clean-room OS ROMs inside Atari800 and boot without external files. Optional real hardware dumps are also supported:
- `5200.rom` (Atari 5200 SuperSystem)
- `ATARIOSA.ROM`, `ATARIOSB.ROM`, `ATARIXL.ROM`, `ATARIBAS.ROM` (Atari 8-bit / XEGS)
- `7800 BIOS (U).rom` (Atari 7800)

## Features

- Dual-stage Stereo Panorama DSP (`Off / 1-12`), `6/12/24/48/64/96 ms` low-latency audio, WSOLA fast-forward, and clean rewind mute
- Authentic per-platform overlays (CX40 + switches, 5200 keypad, 7800 dual fire, XEGS keyboard toggle)
- 5 unique portrait 3D skins and 5 unique landscape bezels per platform (Android + Windows)
- Full 12-locale interface (`en`, `ru`, `es`, `fr`, `de`, `it`, `pt-BR`, `id`, `ja`, `ko`, `zh-Hans`, `hi`)
- RetroAchievements (`rcheevos`, Hardcore Mode gatekeeper, console IDs 25 / 50 / 51)
- STORM GAMES WORLD integration, TV Calibration (white noise + 7 classic test cards), Cyber Dark theme

## Build

- Android: `gradlew assembleRelease` (CMake C11/C++17, ARM64 + ARMv7a + x86_64, 16 KB page alignment)
- Windows: `windows\Build_Installer.ps1` (MSVC `/MP2` DLLs + signed `STORM_ATARI_1.0.0_Setup.exe` and `STORM_ATARI_1.0.0_Windows.zip`)

## Credits

See [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) for all upstream open-source authors and licenses.
