#include "storm_atari_core.h"
#include "storm_internal.hpp"
#include "storm_multiplayer.hpp"
#include "storm_netplay_transport.hpp"

extern "C" {
#include "libretro.h"
#include "rc_hash.h"
#include "rc_consoles.h"
}

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#if defined(__aarch64__)
#include <arm_neon.h>
#elif defined(_M_X64) || defined(__x86_64__) || defined(__SSE2__)
#include <emmintrin.h>
#endif

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif

namespace {

static FILE* storm_fopen_utf8(const char* path, const char* mode) {
    if (!path || !path[0] || !mode) return nullptr;
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, path, -1, nullptr, 0);
    int mlen = MultiByteToWideChar(CP_UTF8, 0, mode, -1, nullptr, 0);
    if (wlen > 0 && mlen > 0) {
        std::wstring wp(static_cast<size_t>(wlen), L'\0');
        std::wstring wm(static_cast<size_t>(mlen), L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path, -1, &wp[0], wlen);
        MultiByteToWideChar(CP_UTF8, 0, mode, -1, &wm[0], mlen);
        FILE* f = _wfopen(wp.c_str(), wm.c_str());
        if (f) return f;
    }
#endif
    return std::fopen(path, mode);
}

static std::string to_lower_ext(const char* path) {
    if (!path) return {};
    std::string s(path);
    auto dot = s.rfind('.');
    if (dot == std::string::npos) return {};
    std::string ext = s.substr(dot);
    for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return ext;
}

static bool read_file_bytes(const char* path, std::vector<uint8_t>& out) {
    if (!path || !path[0]) return false;
    FILE* f = storm_fopen_utf8(path, "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    if (sz <= 0) { std::fclose(f); return false; }
    std::fseek(f, 0, SEEK_SET);
    out.resize(static_cast<size_t>(sz));
    size_t got = std::fread(out.data(), 1, out.size(), f);
    std::fclose(f);
    out.resize(got);
    return got > 0;
}

static bool write_file_bytes(const char* path, const void* data, size_t size) {
    if (!path || !path[0] || !data) return false;
    FILE* f = storm_fopen_utf8(path, "wb");
    if (!f) return false;
    size_t wr = std::fwrite(data, 1, size, f);
    std::fclose(f);
    return wr == size;
}

/* Minimal self-contained RFC 1321 MD5 for ROM inspection (no external deps) */
static void compute_md5_hex(const uint8_t* data, size_t len, char out_hex[33]) {
    static const uint32_t k[64] = {
        0xd76aa478,0xe8c7b756,0x242070db,0xc1bdceee,0xf57c0faf,0x4787c62a,0xa8304613,0xfd469501,
        0x698098d8,0x8b44f7af,0xffff5bb1,0x895cd7be,0x6b901122,0xfd987193,0xa679438e,0x49b40821,
        0xf61e2562,0xc040b340,0x265e5a51,0xe9b6c7aa,0xd62f105d,0x02441453,0xd8a1e681,0xe7d3fbc8,
        0x21e1cde6,0xc33707d6,0xf4d50d87,0x455a14ed,0xa9e3e905,0xfcefa3f8,0x676f02d9,0x8d2a4c8a,
        0xfffa3942,0x8771f681,0x6d9d6122,0xfde5380c,0xa4beea44,0x4bdecfa9,0xf6bb4b60,0xbebfbc70,
        0x289b7ec6,0xeaa127fa,0xd4ef3085,0x04881d05,0xd9d4d039,0xe6db99e5,0x1fa27cf8,0xc4ac5665,
        0xf4292244,0x432aff97,0xab9423a7,0xfc93a039,0x655b59c3,0x8f0ccc92,0xffeff47d,0x85845dd1,
        0x6fa87e4f,0xfe2ce6e0,0xa3014314,0x4e0811a1,0xf7537e82,0xbd3af235,0x2ad7d2bb,0xeb86d391
    };
    static const uint32_t s[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5,9,14,20,5,9,14,20,5,9,14,20,5,9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
    };
    uint32_t h0 = 0x67452301u, h1 = 0xefcdab89u, h2 = 0x98badcfeu, h3 = 0x10325476u;
    size_t padded_len = ((len + 8) / 64 + 1) * 64;
    std::vector<uint8_t> msg(padded_len, 0);
    if (data && len > 0) std::memcpy(msg.data(), data, len);
    msg[len] = 0x80u;
    uint64_t bit_len = static_cast<uint64_t>(len) * 8u;
    for (int i = 0; i < 8; ++i) msg[padded_len - 8 + i] = static_cast<uint8_t>((bit_len >> (i * 8)) & 0xFFu);
    for (size_t off = 0; off < padded_len; off += 64) {
        uint32_t w[16];
        for (int i = 0; i < 16; ++i) {
            const uint8_t* p = msg.data() + off + i * 4;
            w[i] = uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24);
        }
        uint32_t a = h0, b = h1, c = h2, d = h3;
        for (uint32_t i = 0; i < 64; ++i) {
            uint32_t f, g;
            if (i < 16)      { f = (b & c) | ((~b) & d); g = i; }
            else if (i < 32) { f = (d & b) | ((~d) & c); g = (5 * i + 1) % 16; }
            else if (i < 48) { f = b ^ c ^ d;            g = (3 * i + 5) % 16; }
            else             { f = c ^ (b | (~d));       g = (7 * i) % 16; }
            uint32_t tmp = d;
            d = c; c = b;
            uint32_t x = a + f + k[i] + w[g];
            b = b + ((x << s[i]) | (x >> (32 - s[i])));
            a = tmp;
        }
        h0 += a; h1 += b; h2 += c; h3 += d;
    }
    uint32_t hs[4] = {h0, h1, h2, h3};
    for (int i = 0; i < 4; ++i) {
        std::snprintf(out_hex + i * 8, 9, "%02x%02x%02x%02x",
                      hs[i] & 0xFFu, (hs[i] >> 8) & 0xFFu, (hs[i] >> 16) & 0xFFu, (hs[i] >> 24) & 0xFFu);
    }
    out_hex[32] = '\0';
}

static bool is_known_atari7800_md5(const uint8_t* data, size_t size) {
    if (!data || size < 16384u) return false;
    char md5[33] = {};
    compute_md5_hex(data, size, md5);
    static const char* const kKnown7800[] = {
        "00688131ee74f6c84048c7fa5c71114a", "017066f522908081ec3ee624f5e4a8aa", "045fd12050b7f2b842d5970f2414e912", "05f43244465943ce819780a71a5b572a",
        "05fb699db9eef564e2fe45c568746dbc", "06204dadc975be5e5e37e7cc66f984cf", "07342c78619ba6ffcc61c10e907e3b50", "07dbbfe612a0a28e283c01545e59f25e",
        "098b209aac126f2c2edbc982df09cd1b", "0baec96787ce17f390e204de1a136e59", "0be996d25144966d5541c9eb4919b289", "162f9c953f0657689cc74ab20b40280f",
        "1745feadabb24e7cefc375904c73fa4c", "179b76ff729d4849b8f66a502398acae", "17b3b764d33eae9b5260f01df7bb9d2f", "19f1ee292a23636bd57d408b62de79c7",
        "1a5207870dec6fae9111cb747e20d8e3", "1af475ff6429a160752b592f0f92b287", "208ef955fa90a29815eb097bce89bace", "220121f771fc4b98cef97dc040e8d378",
        "2251a6a0f3aec84cc0aff66fc9fa91e8", "23505651ac2e47f3637152066c3aa62f", "2837a8fd49b7fc7ccd70fd45b69c5099", "2931b75811ad03f3ac9330838f3d231b",
        "2d5d99b993a885b063f9f22ce5e6523d", "2d643ac548c40e58c99d0fe433ba4ba0", "2e8e28f6ad8b9b9267d518d880c73ebb", "2e9dbad6c0fa381a6cd1bb9abf98a104",
        "32a37244a9c6cc928dcdf02b45365aa8", "33aea1e2b6634a1dec8c7006d9afda22", "3799d72f78dda2ee87b0ef8bf7b91186", "37b5692e33a98115e574185fa8398c22",
        "383ed9bd1efb9b6cb3388a777678c928", "386bded4a944bae455fedf56206dd1dd", "38c056a48472d9a9e16ebda5ed91dae7", "3bb9c8d9adc912dd7f8471c97445cd8d",
        "3bc8f554cf86f8132a623cc2201a564b", "404f95103b70975a42cb09946dc3adca", "408dca9fc40e2b5d805f403fa0509436", "41b1dfe4174ad5434f1ef1aeeac90592",
        "42682415906c21c6af80e4198403ffda", "427cb05d0a1abb068998e2760d77f4fb", "431ca060201ee1f9eb49d44962874049", "4332c24e4f3bc72e7fe1b77adf66c2b7",
        "442761655bb25ddfe5f7ab16bf591c6f", "44f862bca77d68b56b32534eda5c198d", "4dc5f88243250461bd61053b13777060", "4fc0b16e3a5c463790a04fb42a1e4c40",
        "5330bfe428a6b601b7e76c2cfc4cd049", "53db322c201323fe2ca8f074c0a2bf86", "543484c00ba233736bcaba2da20eeea9", "5469b4de0608f23a5c4f98f331c9e75f",
        "55da6c6c3974d013f517e725aa60f48e", "56469e8c5ff8983c6cb8dadc64eb0363", "584582bb09ee8122e7fc09dc7d1ed813", "59b5793bece1c80f77b55d60fb39cb94",
        "59ca19c4b024fdfcd25b75ac836c7749", "59d4edb0230b5acc918b94f6bc94779f", "5a09946e57dbe30408a8f253a28d07db", "5c4f752371a523f15e9980fea73b874d",
        "5d9ac066e685432825d968f166b042ec", "5e0a1e832bbcea6facb832fde23a440a", "5e332fbfc1e0fc74223d2e73271ce650", "63db371d67a98daec547b2abd5e7aa95",
        "66ecaafe1b82ae68ffc96267aaf7a4d7", "6794ea31570eba0b88a0bf1ead3f3f1b", "6819c37b96063b024898a19dbae2df54", "682338364243b023ecc9d24f0abfc9a7",
        "70937c3184f0be33d06f7f4382ca54de", "731879ea82fc0ca245e39e036fe293e6", "74569571a208f8b0b1ccfb22d7c914e1", "7cbe78fa06f47ba6516a67a4b003c9ee",
        "80dead01ea2db5045f6f4443faa6fce8", "865457e0e0f48253b08f77b9e18f93b2", "86546808dc60961cdb1b20e761c50ab1", "877dcc97a775ed55081864b2dbf5f1e2",
        "8c2c2a1ea6e9a928a44c3151ba5c1ce3", "8d64763db3100aadc552db5e6868506a", "8dba0425f0262e5704581d8757a1a6e3", "8e96ef14ce9b5d84bcbc996b66d6d4c7",
        "8f7eb10ad0bd75474abf0c6c36c08486", "8fc3a695eaea3984912d98ed4a543376", "93e4387864b014c155d7c17877990d1e", "95ac811c7d27af0032ba090f28c107bd",
        "95d7c321dce8f57623a9c5b4947bb375", "980c35ae9625773a450aa7ef51751c04", "a2b8e2f159642c4b91de82e9a2928494", "a94e4560b6ad053a1c24e096f1262ebf",
        "aadde920b3aaba03bc10b40bd0619c94", "ac03806cef2558fc795a7d5d8dba7bc0", "acf63758ecf3f3dd03e9d654ae6b69b7", "aefb78276913e8a166e460222e378fec",
        "b1a9f196ce5f47ca8caf8fa7bc4ca46c", "b3bc889e9cc498636990c5a4d980e85c", "b558814d54904ce0582e2f6a801d03af", "b697d9c2d1b9f6cb21041286d1bbfa7f",
        "babe2bc2976688bafb8b23c192658126", "baebc9246c087e893dfa489632157180", "bc1e905db1008493a9632aa83ab4682b", "bedc30ec43587e0c98fc38c39c1ef9d0",
        "bfad016d6e77eaccec74c0340aded8b9", "c3672482ca93f70eafd9134b936c3feb", "c3903ab01a51222a52197dbfe6538ecf", "c3a5a8692a423d43d9d28dd5b7d109d9",
        "c80155d7eec9e3dcb79aa6b83c9ccd1e", "cb6f27c7bcbe65b60595d6f54bd39348", "cbb0746192540a13b4c7775c7ce2021f", "cc18e3b37a507c4217eb6cb1de8c8538",
        "cf76b00244105b8e03cdc37677ec1073", "d12e665347f354048b9d13092f7868c9", "d25d5d19188e9f149977c49eb0367cd1", "d2e861306be78e44248bb71d7475d8a3",
        "d7dc17379aa25e5ae3c14b9e780c6f6d", "db691469128d9a4217ec7e315930b646", "de0d4f5a9bf1c1bddee3ed2f7ec51209", "de2ebafcf0e37aaa9d0e9525a7f4dd62",
        "de3e9496cb7341f865f27e5a72c7f2f5", "dfb86f4d06f05ad00cf418f0a59a24f7", "e7709da8e49d3767301947a0a0b9d2e6", "e80f24e953563e6b61556737d67d3836",
        "ea0c859aa54fe5eaf4c1f327fab06221", "ec206c8db4316eb1ebce9fc960da7d8f", "f18b3b897a25ab3885b43b4bd141b396", "f2dae0264a4b4a73762b9d7177e989f6",
        "f2f5e5841e4dda89a2faf8933dc33ea6", "f57d0af323d4e173fb49ed447f0563d7", "f5dc7dc8e38072d3d65bd90a660148ce", "f5f6b69c5eb4b55fc163158d1a6b423e",
        "fb8d803b328b2e442548f7799cfa9a4a", "fba002089fcfa176454ab507e0eb76cb", "fc0ea52a9fac557251b65ee680d951e5", "fd9e78e201b6baafddfd3e1fbfe6ba31",
    };
    const size_t n = sizeof(kKnown7800) / sizeof(kKnown7800[0]);
    return std::binary_search(kKnown7800, kKnown7800 + n, static_cast<const char*>(md5),
                              [](const char* a, const char* b) { return std::strcmp(a, b) < 0; });
}

static bool has_a78_header(const uint8_t* data, size_t size) {
    return size >= 128 && std::memcmp(data + 1, "ATARI7800", 9) == 0;
}

static int detect_platform_from_buffer(const uint8_t* data, size_t size, const char* name_hint) {
    std::string ext = to_lower_ext(name_hint);
    std::string lower_name = name_hint ? name_hint : "";
    for (char& c : lower_name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

    if (ext == ".a78" || has_a78_header(data, size)) return STORM_PLATFORM_ATARI_7800;
    if (ext == ".a52") return STORM_PLATFORM_ATARI_5200;
    if (ext == ".xex" || ext == ".atr" || ext == ".xfd" || ext == ".atx" || ext == ".car" || ext == ".cas") {
        return STORM_PLATFORM_ATARI_XEGS;
    }
    if (ext == ".a26") {
        if (lower_name.find("gemini") != std::string::npos || lower_name.find("coleco gemini") != std::string::npos) {
            return STORM_PLATFORM_COLECO_GEMINI;
        }
        return STORM_PLATFORM_ATARI_2600;
    }
    if (ext == ".bin" || ext == ".rom") {
        if (lower_name.find("5200") != std::string::npos) return STORM_PLATFORM_ATARI_5200;
        if (lower_name.find("7800") != std::string::npos) return STORM_PLATFORM_ATARI_7800;
        if (lower_name.find("xegs") != std::string::npos || lower_name.find("800") != std::string::npos) return STORM_PLATFORM_ATARI_XEGS;
        if (lower_name.find("gemini") != std::string::npos) return STORM_PLATFORM_COLECO_GEMINI;
        if (is_known_atari7800_md5(data, size)) return STORM_PLATFORM_ATARI_7800;
        return STORM_PLATFORM_ATARI_2600;
    }
    return STORM_PLATFORM_NONE;
}

static int platform_to_core_id(int platform) {
    switch (platform) {
        case STORM_PLATFORM_ATARI_2600:
        case STORM_PLATFORM_COLECO_GEMINI:
            return STORM_CORE_STELLA;
        case STORM_PLATFORM_ATARI_5200:
        case STORM_PLATFORM_ATARI_XEGS:
            return STORM_CORE_ATARI800;
        case STORM_PLATFORM_ATARI_7800:
            return STORM_CORE_PROSYSTEM;
        default:
            return STORM_CORE_STELLA;
    }
}

static const char* core_lib_base_name(int core_id) {
    switch (core_id) {
        case STORM_CORE_STELLA:    return "storm_atari_stella";
        case STORM_CORE_ATARI800:  return "storm_atari_atari800";
        case STORM_CORE_PROSYSTEM: return "storm_atari_prosystem";
        default:                   return "storm_atari_stella";
    }
}

static int platform_to_rc_console(int platform) {
    switch (platform) {
        case STORM_PLATFORM_ATARI_2600:
        case STORM_PLATFORM_COLECO_GEMINI:
            return RC_CONSOLE_ATARI_2600;
        case STORM_PLATFORM_ATARI_5200:
            return RC_CONSOLE_ATARI_5200;
        case STORM_PLATFORM_ATARI_7800:
            return RC_CONSOLE_ATARI_7800;
        default:
            return RC_CONSOLE_ATARI_2600;
    }
}

static void fill_rom_info(const uint8_t* data, size_t size, const char* name_hint, StormAtariRomInfo* out) {
    std::memset(out, 0, sizeof(*out));
    if (!data || size == 0) return;
    out->platform = detect_platform_from_buffer(data, size, name_hint);
    out->rom_size = static_cast<uint32_t>(size);
    out->crc32 = storm::calc_crc32(data, size);
    compute_md5_hex(data, size, out->md5);
    std::snprintf(out->active_core, sizeof(out->active_core), "%s", STORM_CORE_BRAND_NAME);
    std::snprintf(out->region, sizeof(out->region), "NTSC");

    std::string base = name_hint ? name_hint : "Atari ROM";
    size_t slash = base.find_last_of("/\\");
    if (slash != std::string::npos) base = base.substr(slash + 1);
    size_t dot = base.rfind('.');
    if (dot != std::string::npos) base = base.substr(0, dot);
    std::snprintf(out->title, sizeof(out->title), "%s", base.c_str());

    if (out->platform == STORM_PLATFORM_ATARI_7800 && has_a78_header(data, size)) {
        char hdr_title[33] = {};
        std::memcpy(hdr_title, data + 17, 32);
        hdr_title[32] = '\0';
        for (int i = 31; i >= 0 && (hdr_title[i] == ' ' || hdr_title[i] == '\0'); --i) hdr_title[i] = '\0';
        if (hdr_title[0]) std::snprintf(out->title, sizeof(out->title), "%s", hdr_title);
        std::snprintf(out->region, sizeof(out->region), (data[57] == 1) ? "PAL" : "NTSC");
        out->hw_flags |= STORM_HW_DUAL_FIRE;
        if (data[54] & 0x01) out->hw_flags |= STORM_HW_POKEY_AUDIO;
    } else if (out->platform == STORM_PLATFORM_ATARI_5200) {
        out->hw_flags |= STORM_HW_KEYPAD | STORM_HW_DUAL_FIRE | STORM_HW_POKEY_AUDIO;
    } else if (out->platform == STORM_PLATFORM_ATARI_XEGS) {
        out->hw_flags |= STORM_HW_KEYBOARD | STORM_HW_POKEY_AUDIO;
    } else {
        out->hw_flags |= STORM_HW_PALETTE_SWITCH;
    }
    std::string low = name_hint ? name_hint : "";
    for (char& c : low) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (low.find("(pal)") != std::string::npos || low.find("(e)") != std::string::npos) {
        std::snprintf(out->region, sizeof(out->region), "PAL");
    }
}

struct LibretroApi {
    void* handle = nullptr;
    int core_id = -1;
    void (*set_environment)(retro_environment_t) = nullptr;
    void (*set_video_refresh)(retro_video_refresh_t) = nullptr;
    void (*set_audio_sample)(retro_audio_sample_t) = nullptr;
    void (*set_audio_sample_batch)(retro_audio_sample_batch_t) = nullptr;
    void (*set_input_poll)(retro_input_poll_t) = nullptr;
    void (*set_input_state)(retro_input_state_t) = nullptr;
    void (*init)(void) = nullptr;
    void (*deinit)(void) = nullptr;
    void (*reset)(void) = nullptr;
    void (*run)(void) = nullptr;
    size_t (*serialize_size)(void) = nullptr;
    bool (*serialize)(void*, size_t) = nullptr;
    bool (*unserialize)(const void*, size_t) = nullptr;
    bool (*load_game)(const struct retro_game_info*) = nullptr;
    void (*unload_game)(void) = nullptr;
    void (*get_system_av_info)(struct retro_system_av_info*) = nullptr;
    void* (*get_memory_data)(unsigned) = nullptr;
    size_t (*get_memory_size)(unsigned) = nullptr;
    void (*cheat_reset)(void) = nullptr;
    void (*cheat_set)(unsigned, bool, const char*) = nullptr;
    void (*set_controller_port_device)(unsigned, unsigned) = nullptr;

    void close() {
        if (handle) {
#ifdef _WIN32
            FreeLibrary(reinterpret_cast<HMODULE>(handle));
#else
            dlclose(handle);
#endif
            handle = nullptr;
        }
        core_id = -1;
    }

    template <typename Fn>
    bool sym(const char* name, Fn& out) {
#ifdef _WIN32
        void* p = reinterpret_cast<void*>(GetProcAddress(reinterpret_cast<HMODULE>(handle), name));
#else
        void* p = dlsym(handle, name);
#endif
        out = reinterpret_cast<Fn>(p);
        return p != nullptr;
    }

    bool open(int cid, const std::string& lib_dir) {
        close();
        std::string base = core_lib_base_name(cid);
        std::vector<std::string> candidates;
#ifdef _WIN32
        std::string file = base + ".dll";
        if (!lib_dir.empty()) candidates.push_back(lib_dir + "\\" + file);
        candidates.push_back(file);
#else
        std::string file = "lib" + base + ".so";
        if (!lib_dir.empty()) candidates.push_back(lib_dir + "/" + file);
        candidates.push_back(file);
#endif
        for (const auto& path : candidates) {
#ifdef _WIN32
            handle = reinterpret_cast<void*>(LoadLibraryA(path.c_str()));
#else
            handle = dlopen(path.c_str(), RTLD_NOW | RTLD_LOCAL);
#endif
            if (handle) break;
        }
        if (!handle) return false;
        bool ok = sym("retro_set_environment", set_environment)
               && sym("retro_set_video_refresh", set_video_refresh)
               && sym("retro_set_audio_sample", set_audio_sample)
               && sym("retro_set_audio_sample_batch", set_audio_sample_batch)
               && sym("retro_set_input_poll", set_input_poll)
               && sym("retro_set_input_state", set_input_state)
               && sym("retro_init", init)
               && sym("retro_deinit", deinit)
               && sym("retro_reset", reset)
               && sym("retro_run", run)
               && sym("retro_serialize_size", serialize_size)
               && sym("retro_serialize", serialize)
               && sym("retro_unserialize", unserialize)
               && sym("retro_load_game", load_game)
               && sym("retro_unload_game", unload_game)
               && sym("retro_get_system_av_info", get_system_av_info)
               && sym("retro_get_memory_data", get_memory_data)
               && sym("retro_get_memory_size", get_memory_size);
        sym("retro_cheat_reset", cheat_reset);
        sym("retro_cheat_set", cheat_set);
        sym("retro_set_controller_port_device", set_controller_port_device);
        if (!ok) { close(); return false; }
        core_id = cid;
        return true;
    }
};

struct CheatEntry {
    std::string name;
    std::string raw_code;
    int enabled = 1;
};

static thread_local StormAtariContext* g_active_ctx = nullptr;

} // namespace

struct StormAtariContext {
    mutable std::recursive_mutex mutex;
    StormAtariConfig cfg{};
    StormAtariRomInfo rom_info{};
    std::vector<uint8_t> rom_bytes;
    std::string rom_virtual_name;
    std::string system_dir;
    std::string save_dir;
    std::string ra_hash;
    bool rom_loaded = false;
    bool sram_dirty = false;
    int hardcore_mode = 0;

    LibretroApi api;
    int pixel_format = RETRO_PIXEL_FORMAT_RGB565;
    int frame_w = 160;
    int frame_h = 192;
    float display_aspect = 4.0f / 3.0f;
    float target_fps = 60.0f;
    double sample_rate = 48000.0;
    std::vector<uint32_t> frame_rgba;
    std::vector<uint32_t> upscale_scratch;
    std::vector<uint8_t> rewind_scratch;

    uint32_t keys[4] = {};
    uint8_t kb_state[512] = {};
    float fast_forward_mult = 1.0f;
    float rewind_accum = 0.0f;
    int upscale_scale = 1;
    int upscale_mode = STORM_UPSCALE_NONE;
    int cpu_overclock_pct = 100;
    int frame_skip = 0;
    int compiler_enabled = 1;
    int compiler_mode = STORM_COMPILER_AUTO;
    uint64_t frame_counter = 0;
    double avg_frame_time_us = 0.0;

    storm::VideoPostProcessor vpp;
    storm::AudioDsp audio_dsp;
    storm::RewindRingBuffer rewind;
    storm::MemSearchSession mem_search;
    storm::MultiplayerManager mp;
    storm::StormNetplayTransport netplay;
    storm::StormRaState* ra = nullptr;
    std::vector<CheatEntry> cheats;

    StormAtariContext() {
        storm_atari_get_default_config(&cfg);
        ra = storm::ra_create();
        rewind.configure(cfg.rewind_enabled != 0, cfg.rewind_buffer_mb, cfg.rewind_interval);
    }

    ~StormAtariContext() {
        unload_locked();
        storm::ra_destroy(ra);
        ra = nullptr;
    }

    void unload_locked() {
        if (rom_loaded && api.handle) {
            g_active_ctx = this;
            api.unload_game();
            api.deinit();
            g_active_ctx = nullptr;
        }
        api.close();
        rom_loaded = false;
        rom_bytes.clear();
        ra_hash.clear();
        rewind.reset();
        vpp.reset();
        audio_dsp.reset();
        std::memset(&rom_info, 0, sizeof(rom_info));
    }

    StormAtariAudioConfig make_audio_cfg() const {
        StormAtariAudioConfig ac{};
        ac.highpass_mode = cfg.audio_highpass_mode;
        ac.interp_mode = cfg.audio_interp_mode;
        for (int i = 0; i < 6; ++i) ac.channel_volumes[i] = cfg.channel_volumes[i];
        ac.master_volume = cfg.master_volume;
        ac.dynamic_rate_control = cfg.dynamic_rate_control;
        ac.drc_max_skew = cfg.drc_max_skew;
        ac.target_sample_rate = 48000;
        ac.audio_latency_ms = cfg.audio_latency_ms;
        ac.audio_stereo_panorama = cfg.audio_stereo_panorama;
        return ac;
    }
};

namespace storm {
StormRaState* ra_state_from_ctx(const StormAtariContext* ctx) { return ctx ? ctx->ra : nullptr; }
std::recursive_mutex& core_mutex_from_ctx(const StormAtariContext* ctx) {
    static std::recursive_mutex dummy;
    return ctx ? ctx->mutex : dummy;
}
bool is_hardcore_from_ctx(const StormAtariContext* ctx) { return ctx && ctx->hardcore_mode != 0; }
uint32_t ra_peek_core_memory(const StormAtariContext* ctx, uint32_t address, uint8_t* buffer, uint32_t num_bytes) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.handle || !ctx->api.get_memory_data) return 0;
    const uint8_t* ram = static_cast<const uint8_t*>(ctx->api.get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    const size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    if (!ram || address >= sz) return 0;
    uint32_t avail = static_cast<uint32_t>(std::min<size_t>(num_bytes, sz - address));
    std::memcpy(buffer, ram + address, avail);
    return avail;
}
} // namespace storm

namespace {

static bool RETRO_CALLCONV cb_environment(unsigned cmd, void* data) {
    StormAtariContext* ctx = g_active_ctx;
    if (!ctx) return false;
    switch (cmd) {
        case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: {
            if (!data) return false;
            int fmt = *static_cast<const int*>(data);
            if (fmt == RETRO_PIXEL_FORMAT_0RGB1555 || fmt == RETRO_PIXEL_FORMAT_XRGB8888 || fmt == RETRO_PIXEL_FORMAT_RGB565) {
                ctx->pixel_format = fmt;
                return true;
            }
            return false;
        }
        case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
            if (data) *static_cast<const char**>(data) = ctx->system_dir.empty() ? "." : ctx->system_dir.c_str();
            return true;
        case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
            if (data) *static_cast<const char**>(data) = ctx->save_dir.empty() ? "." : ctx->save_dir.c_str();
            return true;
        case RETRO_ENVIRONMENT_GET_CAN_DUPE:
            if (data) *static_cast<bool*>(data) = true;
            return true;
        case RETRO_ENVIRONMENT_GET_INPUT_BITMASKS:
            return true;
        case RETRO_ENVIRONMENT_GET_VARIABLE: {
            auto* var = static_cast<struct retro_variable*>(data);
            if (!var || !var->key) return false;
            if (std::strcmp(var->key, "atari800_system") == 0) {
                var->value = (ctx->rom_info.platform == STORM_PLATFORM_ATARI_5200) ? "5200" : "130XE (128K)";
                return true;
            }
            if (std::strcmp(var->key, "stella_phosphor") == 0) { var->value = "auto"; return true; }
            if (std::strcmp(var->key, "stella_crop_hoverscan") == 0) { var->value = "enabled"; return true; }
            if (std::strcmp(var->key, "atari800_artifacting") == 0) { var->value = "enabled"; return true; }
            if (std::strcmp(var->key, "atari800_ntscpal") == 0) {
                var->value = (ctx->cfg.tv_standard == 2) ? "PAL" : "NTSC";
                return true;
            }
            var->value = nullptr;
            return false;
        }
        case RETRO_ENVIRONMENT_GET_VARIABLE_UPDATE:
            if (data) *static_cast<bool*>(data) = false;
            return true;
        case RETRO_ENVIRONMENT_SET_VARIABLES:
        case RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS:
        case RETRO_ENVIRONMENT_SET_CONTROLLER_INFO:
        case RETRO_ENVIRONMENT_SET_SUPPORT_NO_GAME:
            return true;
        default:
            return false;
    }
}

static void RETRO_CALLCONV cb_video_refresh(const void* data, unsigned width, unsigned height, size_t pitch) {
    StormAtariContext* ctx = g_active_ctx;
    if (!ctx || !data || width == 0 || height == 0) return;
    // Stella (Atari 2600 / Coleco Gemini) exposes the authentic 8-color-clock TIA HMOVE blanking strip on x=0..7.
    // Trimming those 8px (160 -> 152, 8-byte aligned) removes the distracting left black bar in Landscape & Portrait.
    const bool is_stella = (ctx->rom_info.platform == STORM_PLATFORM_ATARI_2600 ||
                            ctx->rom_info.platform == STORM_PLATFORM_COLECO_GEMINI);
    const unsigned crop_left = (is_stella && width == 160u) ? 8u : 0u;
    const unsigned out_w = width - crop_left;
    const unsigned px_bytes = (ctx->pixel_format == RETRO_PIXEL_FORMAT_XRGB8888) ? 4u : 2u;
    ctx->frame_w = static_cast<int>(out_w);
    ctx->frame_h = static_cast<int>(height);
    ctx->frame_rgba.resize(static_cast<size_t>(out_w) * height);
    const uint8_t* src_row = static_cast<const uint8_t*>(data) + static_cast<size_t>(crop_left) * px_bytes;
    for (unsigned y = 0; y < height; ++y) {
        uint32_t* dst = ctx->frame_rgba.data() + static_cast<size_t>(y) * out_w;
        if (ctx->pixel_format == RETRO_PIXEL_FORMAT_XRGB8888) {
            const uint32_t* s = reinterpret_cast<const uint32_t*>(src_row);
            unsigned x = 0;
#if defined(__aarch64__)
            const uint8x16_t kSwizzle = {2, 1, 0, 3, 6, 5, 4, 7, 10, 9, 8, 11, 14, 13, 12, 15};
            const uint32x4_t kAlpha = vdupq_n_u32(0xFF000000u);
            for (; x + 4 <= out_w; x += 4) {
                uint8x16_t px = vreinterpretq_u8_u32(vld1q_u32(s + x));
                uint32x4_t out = vorrq_u32(vreinterpretq_u32_u8(vqtbl1q_u8(px, kSwizzle)), kAlpha);
                vst1q_u32(dst + x, out);
            }
#elif defined(_M_X64) || defined(__x86_64__) || defined(__SSE2__)
            const __m128i kAlpha = _mm_set1_epi32(static_cast<int>(0xFF000000u));
            const __m128i kMaskRB = _mm_set1_epi32(0x00FF00FF);
            const __m128i kMaskG = _mm_set1_epi32(0x0000FF00);
            for (; x + 4 <= out_w; x += 4) {
                __m128i p = _mm_loadu_si128(reinterpret_cast<const __m128i*>(s + x));
                __m128i rb = _mm_and_si128(p, kMaskRB);
                __m128i r_to_b = _mm_srli_epi32(rb, 16);
                __m128i b_to_r = _mm_slli_epi32(rb, 16);
                __m128i swapped = _mm_and_si128(_mm_or_si128(r_to_b, b_to_r), kMaskRB);
                __m128i out = _mm_or_si128(_mm_or_si128(swapped, _mm_and_si128(p, kMaskG)), kAlpha);
                _mm_storeu_si128(reinterpret_cast<__m128i*>(dst + x), out);
            }
#endif
            for (; x < out_w; ++x) {
                uint32_t p = s[x];
                uint8_t r = static_cast<uint8_t>((p >> 16) & 0xFFu);
                uint8_t g = static_cast<uint8_t>((p >> 8) & 0xFFu);
                uint8_t b = static_cast<uint8_t>(p & 0xFFu);
                dst[x] = 0xFF000000u | (uint32_t(b) << 16) | (uint32_t(g) << 8) | uint32_t(r);
            }
        } else if (ctx->pixel_format == RETRO_PIXEL_FORMAT_RGB565) {
            const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
            for (unsigned x = 0; x < out_w; ++x) {
                uint16_t p = s[x];
                uint8_t r = static_cast<uint8_t>(((p >> 11) & 0x1Fu) * 255u / 31u);
                uint8_t g = static_cast<uint8_t>(((p >> 5) & 0x3Fu) * 255u / 63u);
                uint8_t b = static_cast<uint8_t>((p & 0x1Fu) * 255u / 31u);
                dst[x] = 0xFF000000u | (uint32_t(b) << 16) | (uint32_t(g) << 8) | uint32_t(r);
            }
        } else {
            const uint16_t* s = reinterpret_cast<const uint16_t*>(src_row);
            for (unsigned x = 0; x < out_w; ++x) {
                uint16_t p = s[x];
                uint8_t r = static_cast<uint8_t>(((p >> 10) & 0x1Fu) * 255u / 31u);
                uint8_t g = static_cast<uint8_t>(((p >> 5) & 0x1Fu) * 255u / 31u);
                uint8_t b = static_cast<uint8_t>((p & 0x1Fu) * 255u / 31u);
                dst[x] = 0xFF000000u | (uint32_t(b) << 16) | (uint32_t(g) << 8) | uint32_t(r);
            }
        }
        src_row += pitch;
    }
}

static void RETRO_CALLCONV cb_audio_sample(int16_t left, int16_t right) {
    StormAtariContext* ctx = g_active_ctx;
    if (!ctx) return;
    int16_t lr[2] = {left, right};
    ctx->audio_dsp.push_source_frames(lr, 1, ctx->sample_rate, ctx->make_audio_cfg());
}

static size_t RETRO_CALLCONV cb_audio_sample_batch(const int16_t* data, size_t frames) {
    StormAtariContext* ctx = g_active_ctx;
    if (!ctx || !data || frames == 0) return frames;
    ctx->audio_dsp.push_source_frames(data, static_cast<int>(frames), ctx->sample_rate, ctx->make_audio_cfg());
    return frames;
}

static void RETRO_CALLCONV cb_input_poll(void) {}

static int16_t build_joypad_bitmask_for_platform(const StormAtariContext* ctx, unsigned port) {
    const uint32_t m = ctx->keys[port];
    int16_t bits = 0;
    if (m & STORM_KEY_UP)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_UP);
    if (m & STORM_KEY_DOWN)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_DOWN);
    if (m & STORM_KEY_LEFT)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_LEFT);
    if (m & STORM_KEY_RIGHT) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_RIGHT);
    if (m & STORM_KEY_FIRE)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_B);

    const int plat = ctx->rom_info.platform;
    if (plat == STORM_PLATFORM_ATARI_7800) {
        // ProSystem libretro.c: B=Fire1, A=Fire2, X=Reset, SELECT=Select, START=Pause, L=LeftDiff, R=RightDiff
        if (m & STORM_KEY_FIRE2)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);
        if (m & STORM_KEY_SELECT) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT);
        if (m & STORM_KEY_PAUSE)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
        if (m & STORM_KEY_RESET)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_X);
        if (m & STORM_KEY_DIFF_A) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
        if (m & STORM_KEY_DIFF_B) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R);
    } else if (plat == STORM_PLATFORM_ATARI_5200) {
        // Atari800 5200: B=Fire1, A=Fire2, START=Start, SELECT=Pause, Y=#, X=*, L=0, R=1, L2=2, R2=3, L3=7
        // (Digits 4,5,6,8,9 and Reset are also exposed via RETRO_DEVICE_KEYBOARD in cb_input_state.)
        if (m & STORM_KEY_FIRE2)       bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);
        if (m & STORM_KEY_START)       bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
        if (m & STORM_KEY_PAUSE)       bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT);
        if (m & STORM_KEY_KEYPAD_HASH) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_Y);
        if (m & STORM_KEY_KEYPAD_STAR) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_X);
        if (m & STORM_KEY_KEYPAD_0)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
        if (m & STORM_KEY_KEYPAD_1)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R);
        if (m & STORM_KEY_KEYPAD_2)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L2);
        if (m & STORM_KEY_KEYPAD_3)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R2);
        if (m & STORM_KEY_KEYPAD_7)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L3);
    } else if (plat == STORM_PLATFORM_ATARI_XEGS) {
        // Atari800 XEGS: B=Fire1, A=Fire2, START=Start, SELECT=Select, L=Option
        if (m & STORM_KEY_FIRE2)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);
        if (m & STORM_KEY_START)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
        if (m & STORM_KEY_SELECT) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT);
        if (m & STORM_KEY_PAUSE)  bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
    } else {
        // Stella (2600 / Coleco Gemini): B=Fire, A=Genesis Fire2, SELECT=Select, START=Reset,
        // L=LeftDiffA, L2=LeftDiffB, R=RightDiffA, R2=RightDiffB, L3=Color, R3=BW
        if (m & STORM_KEY_FIRE2)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_A);
        if (m & STORM_KEY_SELECT)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_SELECT);
        if (m & STORM_KEY_RESET)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
        if (m & STORM_KEY_START)    bits |= (1 << RETRO_DEVICE_ID_JOYPAD_START);
        if (m & STORM_KEY_DIFF_A)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L);
        if (m & STORM_KEY_DIFF_B)   bits |= (1 << RETRO_DEVICE_ID_JOYPAD_R);
        if (m & STORM_KEY_COLOR_BW) bits |= (1 << RETRO_DEVICE_ID_JOYPAD_L3);
    }
    return bits;
}

static bool is_synthetic_5200_kbd_pressed(const StormAtariContext* ctx, unsigned id) {
    if (ctx->rom_info.platform != STORM_PLATFORM_ATARI_5200) return false;
    const uint32_t m = ctx->keys[0];
    switch (id) {
        case RETROK_r: return (m & STORM_KEY_RESET) != 0;
        case RETROK_p: return (m & STORM_KEY_PAUSE) != 0;
        case RETROK_0: return (m & STORM_KEY_KEYPAD_0) != 0;
        case RETROK_1: return (m & STORM_KEY_KEYPAD_1) != 0;
        case RETROK_2: return (m & STORM_KEY_KEYPAD_2) != 0;
        case RETROK_3: return (m & STORM_KEY_KEYPAD_3) != 0;
        case RETROK_4: return (m & STORM_KEY_KEYPAD_4) != 0;
        case RETROK_5: return (m & STORM_KEY_KEYPAD_5) != 0;
        case RETROK_6: return (m & STORM_KEY_KEYPAD_6) != 0;
        case RETROK_7: return (m & STORM_KEY_KEYPAD_7) != 0;
        case RETROK_8: return (m & STORM_KEY_KEYPAD_8) != 0;
        case RETROK_9: return (m & STORM_KEY_KEYPAD_9) != 0;
        case RETROK_ASTERISK: return (m & STORM_KEY_KEYPAD_STAR) != 0;
        case RETROK_HASH: return (m & STORM_KEY_KEYPAD_HASH) != 0;
        default: return false;
    }
}

static int16_t RETRO_CALLCONV cb_input_state(unsigned port, unsigned device, unsigned /*index*/, unsigned id) {
    StormAtariContext* ctx = g_active_ctx;
    if (!ctx || port >= 4) return 0;
    if (device == RETRO_DEVICE_KEYBOARD) {
        if (id < 512 && ctx->kb_state[id]) return 1;
        return (port == 0 && is_synthetic_5200_kbd_pressed(ctx, id)) ? 1 : 0;
    }
    if (device != RETRO_DEVICE_JOYPAD) return 0;
    const int16_t bits = build_joypad_bitmask_for_platform(ctx, port);
    if (id == RETRO_DEVICE_ID_JOYPAD_MASK) return bits;
    if (id >= 16u) return 0;
    return (bits & (1 << id)) ? 1 : 0;
}

} // namespace

extern "C" {

STORM_ATARI_API const char* storm_atari_version(void) { return STORM_ATARI_VERSION_STRING; }
STORM_ATARI_API StormAtariContext* storm_atari_create(void) { return new StormAtariContext(); }
STORM_ATARI_API void storm_atari_destroy(StormAtariContext* ctx) { delete ctx; }

STORM_ATARI_API void storm_atari_reset(StormAtariContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->rom_loaded && ctx->api.reset) {
        g_active_ctx = ctx;
        ctx->api.reset();
        g_active_ctx = nullptr;
    }
    ctx->rewind.reset();
    if (ctx->ra) storm_atari_ra_reset(ctx);
}

STORM_ATARI_API void storm_atari_get_default_config(StormAtariConfig* out_cfg) {
    if (!out_cfg) return;
    std::memset(out_cfg, 0, sizeof(*out_cfg));
    out_cfg->preferred_core_2600 = STORM_CORE_STELLA;
    out_cfg->preferred_core_5200 = STORM_CORE_ATARI800;
    out_cfg->preferred_core_7800 = STORM_CORE_PROSYSTEM;
    out_cfg->hardware_model = STORM_ATARI_MODEL_AUTO;
    out_cfg->color_correction_mode = STORM_COLOR_CORRECTION_DISABLED;
    out_cfg->video_filter = STORM_VIDEO_FILTER_NEAREST;
    out_cfg->tv_standard = 0;
    out_cfg->audio_highpass_mode = STORM_AUDIO_HIGHPASS_REMOVE_DC;
    out_cfg->audio_interp_mode = STORM_AUDIO_INTERP_HERMITE;
    for (int i = 0; i < 6; ++i) out_cfg->channel_volumes[i] = 1.0f;
    out_cfg->master_volume = 1.0f;
    out_cfg->rewind_enabled = 1;
    out_cfg->rewind_buffer_mb = 16;
    out_cfg->rewind_interval = 1;
    out_cfg->dynamic_rate_control = 1;
    out_cfg->drc_max_skew = 0.005f;
    out_cfg->audio_latency_ms = 48;
    out_cfg->audio_stereo_panorama = 0;
}

STORM_ATARI_API int storm_atari_set_config(StormAtariContext* ctx, const StormAtariConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->cfg = *cfg;
    ctx->rewind.configure(cfg->rewind_enabled != 0, cfg->rewind_buffer_mb, std::max(1, cfg->rewind_interval));
    ctx->audio_dsp.set_audio_latency_ms(cfg->audio_latency_ms);
    ctx->audio_dsp.set_stereo_panorama(cfg->audio_stereo_panorama);
    return 0;
}

STORM_ATARI_API int storm_atari_set_audio_config(StormAtariContext* ctx, const StormAtariAudioConfig* cfg) {
    if (!ctx || !cfg) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->cfg.audio_highpass_mode = cfg->highpass_mode;
    ctx->cfg.audio_interp_mode = cfg->interp_mode;
    for (int i = 0; i < 6; ++i) ctx->cfg.channel_volumes[i] = cfg->channel_volumes[i];
    ctx->cfg.master_volume = cfg->master_volume;
    ctx->cfg.dynamic_rate_control = cfg->dynamic_rate_control;
    ctx->cfg.drc_max_skew = cfg->drc_max_skew;
    ctx->cfg.audio_latency_ms = cfg->audio_latency_ms;
    ctx->cfg.audio_stereo_panorama = cfg->audio_stereo_panorama;
    ctx->audio_dsp.set_audio_latency_ms(cfg->audio_latency_ms);
    ctx->audio_dsp.set_stereo_panorama(cfg->audio_stereo_panorama);
    return 0;
}

STORM_ATARI_API void storm_atari_set_core_lib_dir(StormAtariContext* ctx, const char* dir_path) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    std::snprintf(ctx->cfg.core_lib_dir, sizeof(ctx->cfg.core_lib_dir), "%s", dir_path ? dir_path : "");
}

STORM_ATARI_API void storm_atari_set_system_dir(StormAtariContext* ctx, const char* dir_path) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->system_dir = dir_path ? dir_path : "";
    ctx->save_dir = ctx->system_dir;
}

STORM_ATARI_API void storm_atari_set_console_switches(StormAtariContext* ctx, int bw_mode, int diff_left, int diff_right) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->cfg.atari_2600_bw_switch = bw_mode;
    ctx->cfg.atari_2600_diff_left = diff_left;
    ctx->cfg.atari_2600_diff_right = diff_right;
}

STORM_ATARI_API int storm_atari_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, StormAtariRomInfo* out_info) {
    if (!data || size == 0 || !out_info) return -1;
    fill_rom_info(static_cast<const uint8_t*>(data), size, virtual_name, out_info);
    return out_info->platform == STORM_PLATFORM_NONE ? -2 : 0;
}

STORM_ATARI_API int storm_atari_inspect_rom_file(const char* rom_path, StormAtariRomInfo* out_info) {
    std::vector<uint8_t> buf;
    if (!read_file_bytes(rom_path, buf)) return -1;
    return storm_atari_inspect_rom_buffer(buf.data(), buf.size(), rom_path, out_info);
}

STORM_ATARI_API int storm_atari_load_rom_buffer(StormAtariContext* ctx, const void* data, size_t size, const char* virtual_name) {
    if (!ctx || !data || size == 0) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->unload_locked();

    ctx->rom_bytes.assign(static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
    ctx->rom_virtual_name = virtual_name ? virtual_name : "game.a26";
    fill_rom_info(ctx->rom_bytes.data(), ctx->rom_bytes.size(), ctx->rom_virtual_name.c_str(), &ctx->rom_info);
    if (ctx->rom_info.platform == STORM_PLATFORM_NONE) {
        ctx->rom_info.platform = STORM_PLATFORM_ATARI_2600;
    }

    int core_id = platform_to_core_id(ctx->rom_info.platform);
    if (!ctx->api.open(core_id, ctx->cfg.core_lib_dir)) {
        return -3;
    }

    g_active_ctx = ctx;
    ctx->api.set_environment(cb_environment);
    ctx->api.set_video_refresh(cb_video_refresh);
    ctx->api.set_audio_sample(cb_audio_sample);
    ctx->api.set_audio_sample_batch(cb_audio_sample_batch);
    ctx->api.set_input_poll(cb_input_poll);
    ctx->api.set_input_state(cb_input_state);
    ctx->api.init();
    if (ctx->api.set_controller_port_device) {
        ctx->api.set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
        ctx->api.set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    }

    struct retro_game_info gi{};
    gi.path = ctx->rom_virtual_name.c_str();
    gi.data = ctx->rom_bytes.data();
    gi.size = ctx->rom_bytes.size();
    bool loaded = ctx->api.load_game(&gi);
    if (loaded && ctx->api.set_controller_port_device) {
        ctx->api.set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
        ctx->api.set_controller_port_device(1, RETRO_DEVICE_JOYPAD);
    }
    if (loaded && ctx->api.get_system_av_info) {
        struct retro_system_av_info av{};
        ctx->api.get_system_av_info(&av);
        if (av.geometry.base_width > 0) ctx->frame_w = static_cast<int>(av.geometry.base_width);
        if (av.geometry.base_height > 0) ctx->frame_h = static_cast<int>(av.geometry.base_height);
        if (av.geometry.aspect_ratio > 0.25f && av.geometry.aspect_ratio < 4.0f) {
            ctx->display_aspect = av.geometry.aspect_ratio;
        } else {
            ctx->display_aspect = 4.0f / 3.0f;
        }
        if (av.timing.fps > 1.0) ctx->target_fps = static_cast<float>(av.timing.fps);
        if (av.timing.sample_rate > 1000.0) ctx->sample_rate = av.timing.sample_rate;
    }
    g_active_ctx = nullptr;
    if (!loaded) {
        ctx->unload_locked();
        return -4;
    }
    ctx->frame_rgba.assign(static_cast<size_t>(std::max(1, ctx->frame_w)) * static_cast<size_t>(std::max(1, ctx->frame_h)), 0xFF000000u);
    ctx->rom_loaded = true;
    char hash[33] = {};
    if (storm_atari_compute_ra_hash_buffer(ctx->rom_bytes.data(), ctx->rom_bytes.size(), ctx->rom_info.platform, hash) == 0) {
        ctx->ra_hash = hash;
    }
    return 0;
}

STORM_ATARI_API int storm_atari_load_rom_file(StormAtariContext* ctx, const char* rom_path) {
    std::vector<uint8_t> buf;
    if (!read_file_bytes(rom_path, buf)) return -1;
    return storm_atari_load_rom_buffer(ctx, buf.data(), buf.size(), rom_path);
}

STORM_ATARI_API void storm_atari_unload_rom(StormAtariContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->unload_locked();
}

STORM_ATARI_API int storm_atari_get_rom_info(const StormAtariContext* ctx, StormAtariRomInfo* out_info) {
    if (!ctx || !out_info || !ctx->rom_loaded) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    *out_info = ctx->rom_info;
    return 0;
}

STORM_ATARI_API int storm_atari_apply_patch_file(StormAtariContext* ctx, const char* patch_path) {
    if (!ctx || !patch_path || !ctx->rom_loaded) return -1;
    std::vector<uint8_t> patch;
    if (!read_file_bytes(patch_path, patch)) return -2;
    std::vector<uint8_t> out;
    if (!storm::apply_soft_patch(ctx->rom_bytes.data(), ctx->rom_bytes.size(), patch.data(), patch.size(), out)) return -3;
    return storm_atari_load_rom_buffer(ctx, out.data(), out.size(), ctx->rom_virtual_name.c_str());
}

STORM_ATARI_API int storm_atari_apply_patch_buffer(const void* rom_data, size_t rom_size,
                                                   const void* patch_data, size_t patch_size,
                                                   uint8_t** out_patched, size_t* out_size) {
    if (!rom_data || !patch_data || !out_patched || !out_size) return -1;
    std::vector<uint8_t> out;
    if (!storm::apply_soft_patch(static_cast<const uint8_t*>(rom_data), rom_size,
                                 static_cast<const uint8_t*>(patch_data), patch_size, out)) return -2;
    auto* mem = static_cast<uint8_t*>(std::malloc(out.size()));
    if (!mem) return -3;
    std::memcpy(mem, out.data(), out.size());
    *out_patched = mem;
    *out_size = out.size();
    return 0;
}

STORM_ATARI_API void storm_atari_free_buffer(void* ptr) { std::free(ptr); }

STORM_ATARI_API void storm_atari_set_keys(StormAtariContext* ctx, uint32_t mask) {
    storm_atari_set_player_keys(ctx, 0, mask);
}
STORM_ATARI_API void storm_atari_set_player_keys(StormAtariContext* ctx, int port, uint32_t mask) {
    if (!ctx || port < 0 || port >= 4) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->keys[port] = mask;
}
STORM_ATARI_API void storm_atari_set_keyboard_key(StormAtariContext* ctx, int key_code, int pressed) {
    if (!ctx || key_code < 0 || key_code >= 512) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->kb_state[key_code] = pressed ? 1u : 0u;
}

STORM_ATARI_API int storm_atari_run_frame(StormAtariContext* ctx) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.run) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    auto t0 = std::chrono::steady_clock::now();
    g_active_ctx = ctx;
    ctx->api.run();
    g_active_ctx = nullptr;
    if (ctx->rewind.should_capture_frame() && ctx->api.serialize_size && ctx->api.serialize) {
        size_t sz = ctx->api.serialize_size();
        if (sz > 0 && sz <= 4u * 1024u * 1024u) {
            if (ctx->rewind_scratch.size() < sz) ctx->rewind_scratch.resize(sz);
            g_active_ctx = ctx;
            bool ok = ctx->api.serialize(ctx->rewind_scratch.data(), sz);
            g_active_ctx = nullptr;
            if (ok) ctx->rewind.push_state(ctx->rewind_scratch.data(), sz, ctx->compiler_mode != STORM_COMPILER_OFF, nullptr);
        }
    }
    if (ctx->ra) storm::ra_do_frame(ctx->ra, ctx);
    auto t1 = std::chrono::steady_clock::now();
    double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
    ctx->avg_frame_time_us = (ctx->frame_counter == 0) ? us : (ctx->avg_frame_time_us * 0.9 + us * 0.1);
    ++ctx->frame_counter;
    return 0;
}

STORM_ATARI_API void storm_atari_set_fast_forward(StormAtariContext* ctx, float mult) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->fast_forward_mult = (mult <= 0.0f) ? 16.0f : std::clamp(mult, 0.25f, 16.0f);
    ctx->audio_dsp.set_fast_forward_mult(ctx->fast_forward_mult);
}

STORM_ATARI_API int storm_atari_get_video_info(const StormAtariContext* ctx, int* out_w, int* out_h, float* out_fps) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    if (out_fps) *out_fps = ctx->target_fps;
    return 0;
}

STORM_ATARI_API int storm_atari_copy_frame(StormAtariContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->vpp.process_frame(ctx->frame_rgba.data(), ctx->frame_w, ctx->frame_h,
                           ctx->cfg.color_correction_mode, 0, ctx->cfg.video_filter, false,
                           dst, dst_stride_px, pixel_format, ctx->compiler_mode != STORM_COMPILER_OFF);
    return 0;
}

STORM_ATARI_API int storm_atari_get_raw_frame_rgba(const StormAtariContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h) {
    if (!ctx || !out_ptr || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    *out_ptr = ctx->frame_rgba.data();
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    return 0;
}

STORM_ATARI_API int storm_atari_copy_raw_frame_rgba(const StormAtariContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    size_t count = static_cast<size_t>(ctx->frame_w) * static_cast<size_t>(ctx->frame_h);
    if (static_cast<size_t>(max_pixels) < count) return -2;
    std::memcpy(dst, ctx->frame_rgba.data(), count * sizeof(uint32_t));
    if (out_w) *out_w = ctx->frame_w;
    if (out_h) *out_h = ctx->frame_h;
    return 0;
}

STORM_ATARI_API int storm_atari_read_audio(StormAtariContext* ctx, int16_t* dst_interleaved, int max_frames) {
    return ctx ? ctx->audio_dsp.read_frames(dst_interleaved, max_frames) : 0;
}
STORM_ATARI_API void storm_atari_set_audio_buffer_level(StormAtariContext* ctx, float fill_ratio) {
    if (ctx) ctx->audio_dsp.set_external_fill_ratio(fill_ratio);
}
STORM_ATARI_API void storm_atari_set_audio_latency_ms(StormAtariContext* ctx, int latency_ms) {
    if (!ctx) return;
    ctx->cfg.audio_latency_ms = latency_ms;
    ctx->audio_dsp.set_audio_latency_ms(latency_ms);
}
STORM_ATARI_API void storm_atari_set_audio_stereo_panorama(StormAtariContext* ctx, int level) {
    if (!ctx) return;
    ctx->cfg.audio_stereo_panorama = level;
    ctx->audio_dsp.set_stereo_panorama(level);
}
STORM_ATARI_API void storm_atari_set_rewind_active(StormAtariContext* ctx, int active) {
    if (ctx) ctx->audio_dsp.set_rewind_active(active != 0);
}
STORM_ATARI_API void storm_atari_flush_rewind_audio(StormAtariContext* ctx) {
    if (ctx) ctx->audio_dsp.flush_rewind_audio();
}

STORM_ATARI_API int storm_atari_save_state_buffer(StormAtariContext* ctx, void* dst, size_t capacity, size_t* out_size) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.serialize_size || !ctx->api.serialize) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    size_t sz = ctx->api.serialize_size();
    if (out_size) *out_size = sz;
    if (!dst) return 0;
    if (capacity < sz) return -2;
    g_active_ctx = ctx;
    bool ok = ctx->api.serialize(dst, sz);
    g_active_ctx = nullptr;
    return ok ? 0 : -3;
}

STORM_ATARI_API int storm_atari_load_state_buffer(StormAtariContext* ctx, const void* src, size_t size) {
    if (!ctx || !src || size == 0 || !ctx->rom_loaded || !ctx->api.unserialize) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    g_active_ctx = ctx;
    bool ok = ctx->api.unserialize(src, size);
    g_active_ctx = nullptr;
    return ok ? 0 : -2;
}

STORM_ATARI_API int storm_atari_save_state_file(StormAtariContext* ctx, const char* path) {
    size_t sz = 0;
    if (storm_atari_save_state_buffer(ctx, nullptr, 0, &sz) != 0 || sz == 0) return -1;
    std::vector<uint8_t> buf(sz);
    if (storm_atari_save_state_buffer(ctx, buf.data(), buf.size(), &sz) != 0) return -2;
    return write_file_bytes(path, buf.data(), sz) ? 0 : -3;
}

STORM_ATARI_API int storm_atari_load_state_file(StormAtariContext* ctx, const char* path) {
    std::vector<uint8_t> buf;
    if (!read_file_bytes(path, buf)) return -1;
    return storm_atari_load_state_buffer(ctx, buf.data(), buf.size());
}

STORM_ATARI_API int storm_atari_save_sram_file(StormAtariContext* ctx, const char* path) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.get_memory_data) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    void* mem = ctx->api.get_memory_data(RETRO_MEMORY_SAVE_RAM);
    size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SAVE_RAM);
    if (!mem || sz == 0) return 0;
    if (write_file_bytes(path, mem, sz)) { ctx->sram_dirty = false; return 0; }
    return -2;
}

STORM_ATARI_API int storm_atari_load_sram_file(StormAtariContext* ctx, const char* path) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.get_memory_data) return -1;
    std::vector<uint8_t> buf;
    if (!read_file_bytes(path, buf)) return -2;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    void* mem = ctx->api.get_memory_data(RETRO_MEMORY_SAVE_RAM);
    size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SAVE_RAM);
    if (!mem || sz == 0) return 0;
    std::memcpy(mem, buf.data(), std::min(sz, buf.size()));
    ctx->sram_dirty = false;
    return 0;
}

STORM_ATARI_API int storm_atari_is_sram_dirty(const StormAtariContext* ctx) { return (ctx && ctx->sram_dirty) ? 1 : 0; }

STORM_ATARI_API int storm_atari_rewind_available_frames(const StormAtariContext* ctx) {
    return ctx ? ctx->rewind.available_frames() : 0;
}
STORM_ATARI_API int storm_atari_rewind_step(StormAtariContext* ctx) { return storm_atari_rewind_step_speed(ctx, 1.0f); }
STORM_ATARI_API int storm_atari_rewind_step_speed(StormAtariContext* ctx, float speed_mult) {
    if (!ctx || !ctx->rom_loaded) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    if (!std::isfinite(speed_mult) || speed_mult <= 0.0f) speed_mult = 1.0f;
    const float clamped = std::clamp(speed_mult, 0.25f, 8.0f);
    ctx->rewind_accum += clamped;
    const int steps = static_cast<int>(ctx->rewind_accum);
    if (steps <= 0) {
        return ctx->rewind.available_frames() > 0 ? 0 : -2;
    }
    ctx->rewind_accum -= static_cast<float>(steps);
    std::vector<uint8_t> st;
    bool got = false;
    for (int i = 0; i < steps; ++i) {
        if (!ctx->rewind.pop_state(st, ctx->compiler_mode != STORM_COMPILER_OFF)) break;
        got = true;
    }
    if (!got || st.empty()) return -2;
    g_active_ctx = ctx;
    bool ok = ctx->api.unserialize(st.data(), st.size());
    g_active_ctx = nullptr;
    return ok ? 0 : -3;
}

STORM_ATARI_API void storm_atari_cheats_clear(StormAtariContext* ctx) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->cheats.clear();
    if (ctx->api.handle && ctx->api.cheat_reset) ctx->api.cheat_reset();
}

STORM_ATARI_API int storm_atari_cheat_add(StormAtariContext* ctx, const char* name, const char* code, int enabled) {
    if (!ctx || !code) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    const std::string cname = name ? name : "Cheat";
    std::string raw = code;
    size_t pos = 0;
    int added = 0;
    while (pos <= raw.size()) {
        size_t eol = raw.find_first_of("\r\n", pos);
        std::string line = (eol == std::string::npos) ? raw.substr(pos) : raw.substr(pos, eol - pos);
        size_t a = line.find_first_not_of(" \t");
        size_t b = line.find_last_not_of(" \t");
        if (a != std::string::npos) {
            line = line.substr(a, b - a + 1);
            ctx->cheats.push_back({cname, line, enabled});
            if (ctx->api.handle && ctx->api.cheat_set) {
                ctx->api.cheat_set(static_cast<unsigned>(ctx->cheats.size() - 1), enabled != 0, line.c_str());
            }
            ++added;
        }
        if (eol == std::string::npos) break;
        pos = eol + 1;
    }
    return added > 0 ? 0 : -1;
}

STORM_ATARI_API size_t storm_atari_read_memory(const StormAtariContext* ctx, int region, uint32_t addr, uint8_t* dst, size_t len) {
    if (!ctx || !ctx->rom_loaded || !dst || len == 0 || !ctx->api.get_memory_data) return 0;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    unsigned id = (region == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    const uint8_t* mem = static_cast<const uint8_t*>(ctx->api.get_memory_data(id));
    size_t sz = ctx->api.get_memory_size(id);
    if (!mem || addr >= sz) return 0;
    size_t n = std::min(len, sz - addr);
    std::memcpy(dst, mem + addr, n);
    return n;
}

STORM_ATARI_API int storm_atari_write_memory(StormAtariContext* ctx, int region, uint32_t addr, const uint8_t* src, size_t len) {
    if (!ctx || !ctx->rom_loaded || !src || len == 0 || !ctx->api.get_memory_data) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (ctx->hardcore_mode) return STORM_ERR_HARDCORE_BLOCKED;
    unsigned id = (region == STORM_MEM_CART_RAM) ? RETRO_MEMORY_SAVE_RAM : RETRO_MEMORY_SYSTEM_RAM;
    uint8_t* mem = static_cast<uint8_t*>(ctx->api.get_memory_data(id));
    size_t sz = ctx->api.get_memory_size(id);
    if (!mem || addr + len > sz) return -2;
    std::memcpy(mem + addr, src, len);
    return 0;
}

STORM_ATARI_API int storm_atari_compute_ra_hash_buffer(const void* data, size_t size, int platform, char* out_hash_33) {
    if (!data || size == 0 || !out_hash_33) return -1;
    int rc_console = platform_to_rc_console(platform);
    int ok = rc_hash_generate_from_buffer(out_hash_33, static_cast<uint32_t>(rc_console), static_cast<const uint8_t*>(data), size);
    if (!ok) {
        compute_md5_hex(static_cast<const uint8_t*>(data), size, out_hash_33);
    }
    return 0;
}

STORM_ATARI_API int storm_atari_compute_ra_hash(const char* rom_path, int platform, char* out_hash_33) {
    std::vector<uint8_t> buf;
    if (!read_file_bytes(rom_path, buf)) return -1;
    return storm_atari_compute_ra_hash_buffer(buf.data(), buf.size(), platform, out_hash_33);
}

STORM_ATARI_API int storm_atari_get_loaded_ra_hash(const StormAtariContext* ctx, char* out_hash_33) {
    if (!ctx || !out_hash_33 || ctx->ra_hash.empty()) return -1;
    std::snprintf(out_hash_33, 33, "%s", ctx->ra_hash.c_str());
    return 0;
}

STORM_ATARI_API void storm_atari_set_upscale(StormAtariContext* ctx, int scale_1_to_4, int upscale_mode) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->upscale_scale = std::clamp(scale_1_to_4, 1, 4);
    ctx->upscale_mode = upscale_mode;
}

STORM_ATARI_API int storm_atari_get_upscaled_size(const StormAtariContext* ctx, int* out_w, int* out_h) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (out_w) *out_w = ctx->frame_w * ctx->upscale_scale;
    if (out_h) *out_h = ctx->frame_h * ctx->upscale_scale;
    return 0;
}

STORM_ATARI_API int storm_atari_copy_upscaled_frame(StormAtariContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h) {
    if (!ctx || !dst || ctx->frame_rgba.empty()) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    storm::upscale_rgba_frame_to(ctx->frame_rgba.data(), ctx->frame_w, ctx->frame_h,
                                 ctx->upscale_scale, ctx->upscale_mode,
                                 dst, dst_stride_px, pixel_format,
                                 ctx->compiler_mode != STORM_COMPILER_OFF, ctx->upscale_scratch);
    if (out_w) *out_w = ctx->frame_w * ctx->upscale_scale;
    if (out_h) *out_h = ctx->frame_h * ctx->upscale_scale;
    return 0;
}

STORM_ATARI_API void storm_atari_set_performance(StormAtariContext* ctx, int cpu_overclock_pct, int frame_skip) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->cpu_overclock_pct = std::clamp(cpu_overclock_pct, 50, 400);
    ctx->frame_skip = std::clamp(frame_skip, 0, 8);
}

STORM_ATARI_API int storm_atari_mem_search_reset(StormAtariContext* ctx, int region, int value_size_bytes) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.get_memory_data) return 0;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const uint8_t* mem = static_cast<const uint8_t*>(ctx->api.get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    ctx->mem_search.reset(region, value_size_bytes, mem, sz);
    return ctx->mem_search.count();
}

STORM_ATARI_API int storm_atari_mem_search_filter(StormAtariContext* ctx, int cmp_op, uint32_t target_value) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.get_memory_data) return 0;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const uint8_t* mem = static_cast<const uint8_t*>(ctx->api.get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    return ctx->mem_search.filter(cmp_op, target_value, mem, sz);
}

STORM_ATARI_API int storm_atari_mem_search_get_results(const StormAtariContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count) {
    if (!ctx || !ctx->rom_loaded || !ctx->api.get_memory_data) return 0;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    const uint8_t* mem = static_cast<const uint8_t*>(ctx->api.get_memory_data(RETRO_MEMORY_SYSTEM_RAM));
    size_t sz = ctx->api.get_memory_size(RETRO_MEMORY_SYSTEM_RAM);
    return ctx->mem_search.get_results(out_addrs, out_vals, max_count, mem, sz);
}

STORM_ATARI_API void storm_atari_set_optimization_profile(StormAtariContext* ctx, int profile) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->compiler_mode = (profile == STORM_OPT_LITE) ? STORM_COMPILER_COMPATIBILITY : STORM_COMPILER_AUTO;
}

STORM_ATARI_API void storm_atari_set_compiler_config(StormAtariContext* ctx, int enabled, int mode) {
    if (!ctx) return;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->compiler_enabled = enabled;
    ctx->compiler_mode = mode;
}

STORM_ATARI_API int storm_atari_resolve_compiler_mode(int mode) {
    return std::clamp(mode, static_cast<int>(STORM_COMPILER_COMPATIBILITY), static_cast<int>(STORM_COMPILER_AUTO));
}

STORM_ATARI_API int storm_atari_get_compiler_stats(const StormAtariContext* ctx, StormAtariCompilerStats* out_stats) {
    if (!ctx || !out_stats) return -1;
    std::memset(out_stats, 0, sizeof(*out_stats));
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    int hw = 0;
    const char* simd = storm_atari_b2_detect_simd(&hw);
    out_stats->enabled = ctx->compiler_enabled;
    out_stats->mode = ctx->compiler_mode;
    out_stats->simd_enabled = hw;
    out_stats->simd_frames_processed = ctx->frame_counter;
    out_stats->avg_frame_time_us = ctx->avg_frame_time_us;
    std::snprintf(out_stats->compiler_name, sizeof(out_stats->compiler_name), "%s", STORM_COMPILER_BRAND_NAME);
    std::snprintf(out_stats->core_name, sizeof(out_stats->core_name), "%s", STORM_CORE_BRAND_NAME);
    std::snprintf(out_stats->simd_backend, sizeof(out_stats->simd_backend), "%s", simd ? simd : "Scalar");
    return 0;
}

STORM_ATARI_API int storm_atari_link_start(StormAtariContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name) {
    return ctx ? ctx->mp.start(ctx->rom_info.platform, ctx->rom_info.title, mode, host_ip, port, clock_port, room_name) : -1;
}
STORM_ATARI_API void storm_atari_link_stop(StormAtariContext* ctx) { if (ctx) ctx->mp.stop(); }
STORM_ATARI_API int storm_atari_link_get_status(const StormAtariContext* ctx, StormAtariLinkStatus* out_status) {
    if (!ctx || !out_status) return -1;
    ctx->mp.get_status(out_status);
    return 0;
}
STORM_ATARI_API int storm_atari_lan_discover(StormAtariLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    return storm::MultiplayerManager::discover_lan_rooms(out_rooms, max_rooms, timeout_ms);
}

STORM_ATARI_API int storm_atari_get_palette_count(void) { return storm::get_dmg_palette_count(); }
STORM_ATARI_API const char* storm_atari_get_palette_name(int index) { return storm::get_dmg_palette_name(index); }

STORM_ATARI_API int storm_atari_set_hardcore_mode(StormAtariContext* ctx, int enabled) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    ctx->hardcore_mode = enabled ? 1 : 0;
    return 0;
}
STORM_ATARI_API int storm_atari_get_hardcore_mode(const StormAtariContext* ctx) { return ctx ? ctx->hardcore_mode : 0; }

STORM_ATARI_API int storm_atari_netplay_start_local(StormAtariContext* ctx, const char* game_title) {
    if (!ctx) return -1;
    return ctx->netplay.start_local_loopback("STORM ATARI", game_title ? game_title : "") ? 0 : -1;
}
STORM_ATARI_API int storm_atari_netplay_start_lan_host(StormAtariContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port) {
    if (!ctx) return -1;
    return ctx->netplay.start_lan_host("STORM ATARI", game_title ? game_title : "", room_name ? room_name : "", tcp_port) ? 0 : -1;
}
STORM_ATARI_API int storm_atari_netplay_start_lan_client(StormAtariContext* ctx, const char* host_ip, uint16_t tcp_port) {
    if (!ctx) return -1;
    return ctx->netplay.start_lan_client(host_ip ? host_ip : "127.0.0.1", tcp_port) ? 0 : -1;
}
STORM_ATARI_API int storm_atari_netplay_start_internet(StormAtariContext* ctx, int mode, const char* room_code, int player_slot,
                                                       const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data) {
    if (!ctx) return -1;
    storm::StormNetplayTransport::RelaySendFn fn;
    if (relay_cb) {
        fn = [relay_cb, user_data](const std::string& rc, const storm::StormMpPacket& pkt) -> bool {
            const uint8_t* ptr = pkt.payload.empty() ? nullptr : pkt.payload.data();
            const uint16_t len = static_cast<uint16_t>(std::min<size_t>(pkt.payload.size(), 65535u));
            return relay_cb(rc.c_str(), pkt.frame, pkt.channel, pkt.player_slot, pkt.flags, ptr, len, user_data) != 0;
        };
    }
    return ctx->netplay.start_internet_room(mode, room_code ? room_code : "", player_slot,
                                            "STORM ATARI", game_title ? game_title : "", fn) ? 0 : -1;
}
STORM_ATARI_API int storm_atari_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms) {
    if (!out_rooms || max_rooms <= 0) return 0;
    auto rooms = storm::StormNetplayTransport::discover_lan_rooms(timeout_ms);
    int n = static_cast<int>(std::min<size_t>(rooms.size(), static_cast<size_t>(max_rooms)));
    for (int i = 0; i < n; ++i) {
        std::memset(&out_rooms[i], 0, sizeof(out_rooms[i]));
        std::snprintf(out_rooms[i].host_ip, sizeof(out_rooms[i].host_ip), "%s", rooms[i].host_ip.c_str());
        out_rooms[i].port = rooms[i].port;
        std::snprintf(out_rooms[i].room_name, sizeof(out_rooms[i].room_name), "%s", rooms[i].room_name.c_str());
        std::snprintf(out_rooms[i].emulator, sizeof(out_rooms[i].emulator), "%s", rooms[i].emulator.c_str());
        std::snprintf(out_rooms[i].game_title, sizeof(out_rooms[i].game_title), "%s", rooms[i].game_title.c_str());
        out_rooms[i].player_count = rooms[i].player_count;
    }
    return n;
}
STORM_ATARI_API int storm_atari_netplay_push_relay_packet(StormAtariContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot,
                                                          uint8_t flags, const uint8_t* payload, uint16_t payload_len) {
    if (!ctx) return -1;
    storm::StormMpPacket pkt{};
    pkt.frame = frame;
    pkt.channel = channel;
    pkt.player_slot = player_slot;
    pkt.flags = flags;
    if (payload && payload_len > 0) {
        pkt.payload.assign(payload, payload + payload_len);
    }
    ctx->netplay.push_incoming_relay_packet(pkt);
    return 0;
}
STORM_ATARI_API int storm_atari_netplay_get_status(const StormAtariContext* ctx, StormNetplayStatus* out_status) {
    if (!ctx || !out_status) return -1;
    auto st = ctx->netplay.get_status();
    std::memset(out_status, 0, sizeof(*out_status));
    out_status->mode = st.mode;
    out_status->active = st.active ? 1 : 0;
    out_status->connected = st.connected ? 1 : 0;
    out_status->player_slot = st.player_slot;
    out_status->player_count = st.player_count;
    out_status->ping_ms = st.ping_ms;
    out_status->tx_packets = st.tx_packets;
    out_status->rx_packets = st.rx_packets;
    std::snprintf(out_status->room_code, sizeof(out_status->room_code), "%s", st.room_code.c_str());
    std::snprintf(out_status->status_text, sizeof(out_status->status_text), "%s", st.status_text.c_str());
    return 0;
}
STORM_ATARI_API void storm_atari_netplay_stop(StormAtariContext* ctx) { if (ctx) ctx->netplay.stop(); }
STORM_ATARI_API int storm_atari_netplay_send_input(StormAtariContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask) {
    if (!ctx) return -1;
    return ctx->netplay.send_input_state(frame, player_slot, pad_mask) ? 0 : -1;
}
STORM_ATARI_API int storm_atari_netplay_poll_input(StormAtariContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask) {
    if (!ctx || !out_frame || !out_player_slot || !out_pad_mask) return 0;
    return ctx->netplay.poll_remote_input(*out_frame, *out_player_slot, *out_pad_mask) ? 1 : 0;
}
STORM_ATARI_API int storm_atari_netplay_pop_outbound_packet(StormAtariContext* ctx, uint32_t* out_frame, uint16_t* out_channel,
                                                            uint8_t* out_player_slot, uint8_t* out_flags,
                                                            uint8_t* out_payload, int max_payload_len) {
    if (!ctx) return 0;
    storm::StormMpPacket pkt{};
    if (!ctx->netplay.pop_outbound_packet(pkt)) return 0;
    if (out_frame) *out_frame = pkt.frame;
    if (out_channel) *out_channel = pkt.channel;
    if (out_player_slot) *out_player_slot = pkt.player_slot;
    if (out_flags) *out_flags = pkt.flags;
    if (out_payload && max_payload_len > 0 && !pkt.payload.empty()) {
        int copy_len = static_cast<int>(std::min<size_t>(pkt.payload.size(), static_cast<size_t>(max_payload_len)));
        std::memcpy(out_payload, pkt.payload.data(), static_cast<size_t>(copy_len));
        return copy_len;
    }
    return static_cast<int>(pkt.payload.size());
}
STORM_ATARI_API int storm_atari_netplay_set_relay_info(StormAtariContext* ctx, int player_count, int ping_ms) {
    if (!ctx) return -1;
    ctx->netplay.set_relay_player_count(player_count, ping_ms);
    return 0;
}


STORM_ATARI_API float storm_atari_get_rumble(const StormAtariContext* /*ctx*/) { return 0.0f; }
STORM_ATARI_API int storm_atari_printer_poll_image(StormAtariContext* /*ctx*/, uint32_t* /*dst_rgba*/, int /*max_pixels*/, int* out_w, int* out_h) {
    if (out_w) *out_w = 0;
    if (out_h) *out_h = 0;
    return 0;
}
STORM_ATARI_API int storm_atari_set_atari_config(StormAtariContext* ctx, const char* bios_path, int palette_index) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (bios_path) std::snprintf(ctx->cfg.bios_5200_path, sizeof(ctx->cfg.bios_5200_path), "%s", bios_path);
    ctx->cfg.palette_index = palette_index;
    return 0;
}
STORM_ATARI_API int storm_atari_set_atari_xegs_config(StormAtariContext* ctx, const char* bios_path, int palette_index) {
    if (!ctx) return -1;
    std::lock_guard<std::recursive_mutex> lock(ctx->mutex);
    if (bios_path) std::snprintf(ctx->cfg.bios_xl_path, sizeof(ctx->cfg.bios_xl_path), "%s", bios_path);
    ctx->cfg.palette_index = palette_index;
    return 0;
}
STORM_ATARI_API void storm_atari_set_gyro(StormAtariContext* /*ctx*/, float /*z*/) {}
STORM_ATARI_API void storm_atari_set_rtc(StormAtariContext* /*ctx*/, int /*use_host*/, int64_t /*epoch*/) {}
STORM_ATARI_API void storm_atari_set_solar_lux(StormAtariContext* /*ctx*/, int /*lux_0_to_10*/) {}
STORM_ATARI_API void storm_atari_set_tilt(StormAtariContext* /*ctx*/, float /*x*/, float /*y*/) {}

STORM_ATARI_API const char* storm_atari_b2_detect_simd(int* out_hw_simd) {
    bool hw = false;
    const char* backend = storm::StormCompiler::detect_simd_backend(&hw);
    if (out_hw_simd) *out_hw_simd = hw ? 1 : 0;
    return backend;
}

STORM_ATARI_API void storm_atari_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd) {
    if (!src || !dst || count <= 0) return;
    storm::StormCompiler::swizzle_rgba_to_bgra(src, dst, count, use_simd != 0);
}

STORM_ATARI_API void storm_atari_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int /*use_simd*/) {
    if (!src || !dst || sw <= 0 || sh <= 0 || scale <= 0 || dst_stride_px <= 0) return;
    for (int y = 0; y < sh; ++y) {
        const uint32_t* srow = src + static_cast<size_t>(y) * static_cast<size_t>(sw);
        for (int sy = 0; sy < scale; ++sy) {
            uint32_t* drow = dst + static_cast<size_t>(y * scale + sy) * static_cast<size_t>(dst_stride_px);
            for (int x = 0; x < sw; ++x) {
                const uint32_t px = srow[x];
                for (int sx = 0; sx < scale; ++sx) {
                    drow[x * scale + sx] = px;
                }
            }
        }
    }
}

} // extern "C"
