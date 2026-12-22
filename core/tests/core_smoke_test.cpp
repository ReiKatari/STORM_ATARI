#include "storm_atari_core.h"
#include "StormAudioStereoPanorama.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

// Deterministic legal 4KB Atari 2600 ROM: initializes TIA color registers & loops
static std::vector<uint8_t> make_smoke_atari2600_rom() {
    std::vector<uint8_t> rom(4096, 0xEA); // NOP
    // Reset code at offset 0x0000 (CPU addr $F000): SEI; CLD; LDX #$FF; TXS; LDA #$44; STA COLUBK ($09); LDA #$0E; STA COLUPF ($08); JMP $F00C
    const uint8_t prog[] = {
        0x78,             // SEI
        0xD8,             // CLD
        0xA2, 0xFF,       // LDX #$FF
        0x9A,             // TXS
        0xA9, 0x84,       // LDA #$84 (blue bg)
        0x85, 0x09,       // STA COLUBK
        0xA9, 0x0E,       // LDA #$0E (white playfield)
        0x85, 0x08,       // STA COLUPF
        0xA9, 0xAA,       // LDA #$AA
        0x85, 0x0E,       // STA PF1
        0x4C, 0x11, 0xF0, // JMP $F011
    };
    std::memcpy(rom.data(), prog, sizeof(prog));
    // Reset & IRQ vectors at $FFFC/$FFFE -> $F000
    rom[0x0FFC] = 0x00; rom[0x0FFD] = 0xF0;
    rom[0x0FFE] = 0x00; rom[0x0FFF] = 0xF0;
    return rom;
}

// Deterministic legal 16KB Atari 5200 ROM
static std::vector<uint8_t> make_smoke_atari5200_rom() {
    std::vector<uint8_t> rom(16384, 0xEA);
    rom[0x3FFD] = 0x80; // start vector $8000
    rom[0x3FFE] = 0x00;
    rom[0x3FFF] = 0x80;
    return rom;
}

// Deterministic legal A78-headered Atari 7800 ROM (16KB + 128B header)
static std::vector<uint8_t> make_smoke_atari7800_rom() {
    std::vector<uint8_t> rom(128 + 16384, 0x00);
    rom[0] = 3; // header version
    std::memcpy(rom.data() + 1, "ATARI7800", 9);
    std::memcpy(rom.data() + 17, "STORM ATARI 7800 SMOKE", 22);
    rom[49] = 0x00; rom[50] = 0x00; rom[51] = 0x40; rom[52] = 0x00; // 16KB
    rom[55] = 1; rom[56] = 1; // ProLine controllers
    rom[57] = 0; // NTSC
    std::memcpy(rom.data() + 100, "ACTUAL CART DATA STARTS HERE", 28);
    rom[128 + 0x3FFC] = 0x00; rom[128 + 0x3FFD] = 0xC0;
    return rom;
}

} // namespace


static bool test_e319_stereo_panorama() {
    auto measure_sep = [](int level) -> double {
        std::vector<int16_t> buf(2048 * 2);
        for (size_t i = 0; i < 2048; ++i) {
            const float s = 0.4f * std::sin(6.2831853f * 440.0f * static_cast<float>(i) / 48000.0f);
            const int16_t v = static_cast<int16_t>(s * 32767.0f);
            buf[i * 2] = v;
            buf[i * 2 + 1] = v;
        }
        const auto orig = buf;
        storm::audio::storm_apply_stereo_panorama_s16(buf.data(), 2048, level);
        if (level == 0) return (buf == orig) ? 0.0 : 999.0;
        double acc = 0.0;
        for (size_t i = 512; i < 2048; ++i) {
            acc += std::fabs(static_cast<double>(buf[i * 2]) - static_cast<double>(buf[i * 2 + 1]));
        }
        return acc / 1536.0;
    };
    const double l0 = measure_sep(0), l1 = measure_sep(1), l3 = measure_sep(3), l6 = measure_sep(6), l12 = measure_sep(12);
    if (l0 != 0.0 || !(l1 > 0.0 && l1 < l3 && l3 < l6 && l6 < l12)) {
        std::printf("[FAIL] E319 StereoPanorama check failed: L0=%.2f L1=%.2f L3=%.2f L6=%.2f L12=%.2f\n", l0, l1, l3, l6, l12);
        return false;
    }
    std::printf("[PASS] E319 StereoPanorama monotonic (L0=0, L1=%.1f < L3=%.1f < L6=%.1f < L12=%.1f)\n", l1, l3, l6, l12);
    return true;
}

int main() {
    std::printf("STORM ATARI Core Version: %s\n", storm_atari_version());
    if (std::strcmp(storm_atari_version(), "1.0.4") != 0) {
        std::printf("[FAIL] Expected version 1.0.4\n");
        return 1;
    }

    auto r2600 = make_smoke_atari2600_rom();
    auto r5200 = make_smoke_atari5200_rom();
    auto r7800 = make_smoke_atari7800_rom();

    StormAtariRomInfo info{};
    if (storm_atari_inspect_rom_buffer(r2600.data(), r2600.size(), "smoke.a26", &info) != 0 || info.platform != STORM_PLATFORM_ATARI_2600) {
        std::printf("[FAIL] 2600 inspection failed\n");
        return 1;
    }
    if (storm_atari_inspect_rom_buffer(r5200.data(), r5200.size(), "smoke.a52", &info) != 0 || info.platform != STORM_PLATFORM_ATARI_5200) {
        std::printf("[FAIL] 5200 inspection failed\n");
        return 1;
    }
    if (storm_atari_inspect_rom_buffer(r7800.data(), r7800.size(), "smoke.a78", &info) != 0 || info.platform != STORM_PLATFORM_ATARI_7800) {
        std::printf("[FAIL] 7800 inspection failed\n");
        return 1;
    }

    char hash[33] = {};
    if (storm_atari_compute_ra_hash_buffer(r2600.data(), r2600.size(), STORM_PLATFORM_ATARI_2600, hash) != 0 || std::strlen(hash) != 32) {
        std::printf("[FAIL] RA hash failed\n");
        return 1;
    }
    std::printf("[PASS] Inspection + RA hash OK (2600=%s)\n", hash);

    StormAtariContext* ctx = storm_atari_create();
    if (!ctx) return 1;
    int hw = 0;
    const char* simd = storm_atari_b2_detect_simd(&hw);
    std::printf("[PASS] Context + SIMD (%s, hw=%d) OK\n", simd ? simd : "?", hw);

    // Try live Stella load if core DLL/SO is colocated
    if (storm_atari_load_rom_buffer(ctx, r2600.data(), r2600.size(), "smoke.a26") == 0) {
        for (int i = 0; i < 10; ++i) storm_atari_run_frame(ctx);
        int w = 0, h = 0; float fps = 0.0f;
        storm_atari_get_video_info(ctx, &w, &h, &fps);
        std::printf("[PASS] Stella live smoke: %dx%d @ %.2f fps\n", w, h, fps);
        storm_atari_unload_rom(ctx);
    } else {
        std::printf("[INFO] Stella core DLL not colocated during static smoke check\n");
    }


    // Bit-exact SIMD vs scalar parity check (E313)
    const int counts[] = {1, 3, 4, 7, 15, 16, 17, 64, 160 * 16};
    for (int cnt : counts) {
        std::vector<uint32_t> src(static_cast<size_t>(cnt));
        for (int i = 0; i < cnt; ++i) {
            src[static_cast<size_t>(i)] = 0x12000000u ^ (static_cast<uint32_t>(i) * 2654435761u);
        }
        std::vector<uint32_t> dst_scalar(static_cast<size_t>(cnt), 0);
        std::vector<uint32_t> dst_simd(static_cast<size_t>(cnt), 0);
        storm_atari_b2_swizzle_rgba_to_bgra(src.data(), dst_scalar.data(), cnt, 0);
        storm_atari_b2_swizzle_rgba_to_bgra(src.data(), dst_simd.data(), cnt, 1);
        if (std::memcmp(dst_scalar.data(), dst_simd.data(), static_cast<size_t>(cnt) * sizeof(uint32_t)) != 0) {
            std::printf("[FAIL] SIMD vs scalar swizzle mismatch at count=%d\n", cnt);
            return 1;
        }
    }
    {
        const int sw = 19, sh = 11, scale = 3;
        std::vector<uint32_t> src(sw * sh);
        for (int i = 0; i < sw * sh; ++i) src[static_cast<size_t>(i)] = 0xFF000000u | (static_cast<uint32_t>(i) * 0x010307u);
        std::vector<uint32_t> up_scalar(sw * scale * sh * scale, 0);
        std::vector<uint32_t> up_simd(sw * scale * sh * scale, 0);
        storm_atari_b2_upscale_nearest(src.data(), sw, sh, scale, up_scalar.data(), sw * scale, 0);
        storm_atari_b2_upscale_nearest(src.data(), sw, sh, scale, up_simd.data(), sw * scale, 1);
        if (std::memcmp(up_scalar.data(), up_simd.data(), up_scalar.size() * sizeof(uint32_t)) != 0) {
            std::printf("[FAIL] SIMD vs scalar upscale_nearest mismatch\n");
            return 1;
        }
    }
    std::printf("[PASS] storm_compiler SIMD vs scalar bit-exact parity OK\n");

    storm_atari_destroy(ctx);
    if (!test_e319_stereo_panorama()) return 1;
    return 0;
}
