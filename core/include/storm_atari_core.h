#ifndef STORM_ATARI_CORE_H
#define STORM_ATARI_CORE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
  #if defined(STORM_ATARI_STATIC)
    #define STORM_ATARI_API
  #elif defined(STORM_ATARI_EXPORTS)
    #define STORM_ATARI_API __declspec(dllexport)
  #else
    #define STORM_ATARI_API __declspec(dllimport)
  #endif
#else
  #define STORM_ATARI_API __attribute__((visibility("default")))
#endif

#define STORM_ATARI_VERSION_STRING "1.0.10"

/* Atari unified input bitmask */
enum {
    STORM_KEY_FIRE        = 1u << 0,
    STORM_KEY_A           = 1u << 0,
    STORM_KEY_FIRE2       = 1u << 1,
    STORM_KEY_B           = 1u << 1,
    STORM_KEY_SELECT      = 1u << 2,
    STORM_KEY_START       = 1u << 3,
    STORM_KEY_RIGHT       = 1u << 4,
    STORM_KEY_LEFT        = 1u << 5,
    STORM_KEY_UP          = 1u << 6,
    STORM_KEY_DOWN        = 1u << 7,
    STORM_KEY_RESET       = 1u << 8,
    STORM_KEY_PAUSE       = 1u << 9,
    STORM_KEY_COLOR_BW    = 1u << 10,
    STORM_KEY_DIFF_A      = 1u << 11,
    STORM_KEY_DIFF_B      = 1u << 12,
    STORM_KEY_R           = 1u << 8,
    STORM_KEY_L           = 1u << 9,
    STORM_KEY_C           = 1u << 10,
    STORM_KEY_POWER       = 1u << 13,
    STORM_KEY_SHAKE       = 1u << 14,
    STORM_KEY_KEYPAD_0    = 1u << 16,
    STORM_KEY_KEYPAD_1    = 1u << 17,
    STORM_KEY_KEYPAD_2    = 1u << 18,
    STORM_KEY_KEYPAD_3    = 1u << 19,
    STORM_KEY_KEYPAD_4    = 1u << 20,
    STORM_KEY_KEYPAD_5    = 1u << 21,
    STORM_KEY_KEYPAD_6    = 1u << 22,
    STORM_KEY_KEYPAD_7    = 1u << 23,
    STORM_KEY_KEYPAD_8    = 1u << 24,
    STORM_KEY_KEYPAD_9    = 1u << 25,
    STORM_KEY_KEYPAD_STAR = 1u << 26,
    STORM_KEY_KEYPAD_HASH = 1u << 27,
};

/* Atari classic family platform identifiers (matches Android ConsoleSystem & Windows StormPlatform) */
enum {
    STORM_PLATFORM_NONE          = 0,
    STORM_PLATFORM_ATARI_2600    = 1,
    STORM_PLATFORM_ATARI_5200    = 2,
    STORM_PLATFORM_ATARI_7800    = 3,
    STORM_PLATFORM_COLECO_GEMINI = 4,
    STORM_PLATFORM_ATARI_XEGS    = 5,
    STORM_PLATFORM_ATARI_2600_JR = 6,
};

/* Core routing identifiers */
enum {
    STORM_CORE_UNIFIED   = 0,
    STORM_CORE_STELLA    = 0,
    STORM_CORE_ATARI800  = 1,
    STORM_CORE_PROSYSTEM = 2,
};

/* Atari console/TV hardware override */
enum {
    STORM_ATARI_MODEL_AUTO      = 0,
    STORM_ATARI_MODEL_2600_NTSC = 1,
    STORM_ATARI_MODEL_2600_PAL  = 2,
    STORM_ATARI_MODEL_GEMINI    = 3,
    STORM_ATARI_MODEL_5200      = 4,
    STORM_ATARI_MODEL_7800_NTSC = 5,
    STORM_ATARI_MODEL_7800_PAL  = 6,
    STORM_ATARI_MODEL_XEGS      = 7,
};

/* Pixel output formats */
enum {
    STORM_PIXEL_FORMAT_RGBA8888 = 0,
    STORM_PIXEL_FORMAT_BGRA8888 = 1,
};

/* Color correction modes */
enum {
    STORM_COLOR_CORRECTION_DISABLED        = 0,
    STORM_COLOR_CORRECTION_CORRECT_CURVES  = 1,
    STORM_COLOR_CORRECTION_MODERN_BALANCED = 2,
    STORM_COLOR_CORRECTION_MODERN_BOOST    = 3,
    STORM_COLOR_CORRECTION_REDUCE_CONTRAST = 4,
    STORM_COLOR_CORRECTION_LOW_CONTRAST    = 5,
    STORM_COLOR_CORRECTION_MODERN_ACCURATE = 6,
    STORM_COLOR_CORRECTION_CRT_WARM        = 7,
};

/* Video filter modes */
enum {
    STORM_VIDEO_FILTER_NEAREST        = 0,
    STORM_VIDEO_FILTER_BILINEAR       = 1,
    STORM_VIDEO_FILTER_LCD_GRID       = 2,
    STORM_VIDEO_FILTER_RGB_SUBPIXEL   = 3,
    STORM_VIDEO_FILTER_XBRZ_LITE      = 4,
    STORM_VIDEO_FILTER_CRT_SCANLINES  = 5,
    STORM_VIDEO_FILTER_SHARP_BILINEAR = 6,
    STORM_VIDEO_FILTER_FSR1           = 7,
    STORM_VIDEO_FILTER_FSR3           = 8,
};

/* Audio high-pass filter modes */
enum {
    STORM_AUDIO_HIGHPASS_OFF       = 0,
    STORM_AUDIO_HIGHPASS_ACCURATE  = 1,
    STORM_AUDIO_HIGHPASS_REMOVE_DC = 2,
};

/* Audio interpolation modes */
enum {
    STORM_AUDIO_INTERP_NEAREST = 0,
    STORM_AUDIO_INTERP_LINEAR  = 1,
    STORM_AUDIO_INTERP_HERMITE = 2,
};

/* Cartridge hardware flags */
enum {
    STORM_HW_PALETTE_SWITCH = 1u << 0,
    STORM_HW_POKEY_AUDIO    = 1u << 1,
    STORM_HW_SUPERCHIP_RAM  = 1u << 2,
    STORM_HW_BANK_SWITCHED  = 1u << 3,
    STORM_HW_KEYPAD         = 1u << 4,
    STORM_HW_DUAL_FIRE      = 1u << 5,
    STORM_HW_KEYBOARD       = 1u << 6,
};

/* Memory regions for storm_atari_read_memory / write_memory */
enum {
    STORM_MEM_CART_ROM   = 0,
    STORM_MEM_CART_RAM   = 1,
    STORM_MEM_WRAM       = 2,
    STORM_MEM_SYSTEM_RAM = 2,
    STORM_MEM_IWRAM      = 3,
    STORM_MEM_EWRAM      = 4,
    STORM_MEM_VRAM       = 5,
    STORM_MEM_OAM        = 6,
    STORM_MEM_HRAM       = 7,
    STORM_MEM_IO         = 8,
    STORM_MEM_SYSTEM_BUS = 9,
};

/* Resolution upscale algorithms */
enum {
    STORM_UPSCALE_NONE      = 0,
    STORM_UPSCALE_XBRZ      = 1,
    STORM_UPSCALE_SCALE_EPX = 2,
    STORM_UPSCALE_MMPX      = 3,
    STORM_UPSCALE_LCD_HD    = 4,
    STORM_UPSCALE_CRT_HD    = 5,
};

/* RAM Cheat Finder operators */
enum {
    STORM_SEARCH_EQ        = 0,
    STORM_SEARCH_NEQ       = 1,
    STORM_SEARCH_GT        = 2,
    STORM_SEARCH_LT        = 3,
    STORM_SEARCH_CHANGED   = 4,
    STORM_SEARCH_UNCHANGED = 5,
    STORM_SEARCH_INCREASED = 6,
    STORM_SEARCH_DECREASED = 7,
};

#define STORM_CORE_BRAND_NAME     "STORM CORE"
#define STORM_COMPILER_BRAND_NAME "STORM COMPILER"

/* Device Optimization Profiles */
enum {
    STORM_OPT_LITE          = 0,
    STORM_OPT_BALANCED      = 1,
    STORM_OPT_PERFORMANCE   = 2,
    STORM_OPT_HIGH_ACCURACY = 3,
};

/* STORM COMPILER execution modes */
enum {
    STORM_COMPILER_OFF           = 0,
    STORM_COMPILER_COMPATIBILITY = 0,
    STORM_COMPILER_BALANCED      = 1,
    STORM_COMPILER_PERFORMANCE   = 2,
    STORM_COMPILER_MAXIMUM       = 3,
    STORM_COMPILER_ULTRA         = 3,
    STORM_COMPILER_AUTO          = 4,
};

/* Multiplayer modes */
enum {
    STORM_LINK_NONE           = 0,
    STORM_LINK_LAN_HOST       = 1,
    STORM_LINK_LAN_CLIENT     = 2,
    STORM_LINK_LOCAL_LOOPBACK = 9,
};

typedef struct StormAtariContext StormAtariContext;

typedef struct StormAtariRomInfo {
    int      platform;
    char     title[64];
    char     game_code[16];
    char     maker[8];
    char     region[16];
    uint32_t crc32;
    char     md5[33];
    uint32_t rom_size;
    uint32_t hw_flags;
    char     active_core[16];
} StormAtariRomInfo;

typedef struct StormAtariAudioConfig {
    int   highpass_mode;
    int   interp_mode;
    float channel_volumes[6];
    float master_volume;
    int   dynamic_rate_control;
    float drc_max_skew;
    int   target_sample_rate;
    int   audio_latency_ms;
    int   audio_stereo_panorama;
} StormAtariAudioConfig;

typedef struct StormAtariConfig {
    int      preferred_core_2600;
    int      preferred_core_5200;
    int      preferred_core_7800;
    int      hardware_model;
    int      color_correction_mode;
    int      palette_index;
    uint32_t custom_palette[4];
    int      video_filter;
    int      tv_standard;
    int      audio_highpass_mode;
    int      audio_interp_mode;
    float    channel_volumes[6];
    float    master_volume;
    int      run_ahead_frames;
    int      rewind_enabled;
    int      rewind_buffer_mb;
    int      rewind_interval;
    char     bios_5200_path[512];
    char     bios_7800_path[512];
    char     bios_osa_path[512];
    char     bios_osb_path[512];
    char     bios_xl_path[512];
    char     bios_basic_path[512];
    char     core_lib_dir[512];
    int      dynamic_rate_control;
    float    drc_max_skew;
    int      audio_latency_ms;
    int      audio_stereo_panorama;
    int      atari_2600_bw_switch;
    int      atari_2600_diff_left;
    int      atari_2600_diff_right;
} StormAtariConfig;

typedef struct StormAtariLinkStatus {
    int  mode;
    int  connected;
    int  player_id;
    int  player_count;
    int  ping_ms;
    int  port;
    char room_name[64];
    char peer_info[128];
    char status_text[128];
} StormAtariLinkStatus;

typedef struct StormAtariLanRoom {
    char host_ip[64];
    int  port;
    int  mode;
    int  platform;
    int  player_count;
    int  max_players;
    char room_name[64];
    char game_title[64];
} StormAtariLanRoom;

/* Lifecycle */
STORM_ATARI_API const char* storm_atari_version(void);
STORM_ATARI_API StormAtariContext* storm_atari_create(void);
STORM_ATARI_API void storm_atari_destroy(StormAtariContext* ctx);
STORM_ATARI_API void storm_atari_reset(StormAtariContext* ctx);

/* Configuration */
STORM_ATARI_API void storm_atari_get_default_config(StormAtariConfig* out_cfg);
STORM_ATARI_API int storm_atari_set_config(StormAtariContext* ctx, const StormAtariConfig* cfg);
STORM_ATARI_API int storm_atari_set_audio_config(StormAtariContext* ctx, const StormAtariAudioConfig* cfg);
STORM_ATARI_API void storm_atari_set_core_lib_dir(StormAtariContext* ctx, const char* dir_path);
STORM_ATARI_API void storm_atari_set_system_dir(StormAtariContext* ctx, const char* dir_path);
STORM_ATARI_API void storm_atari_set_console_switches(StormAtariContext* ctx, int bw_mode, int diff_left, int diff_right);

/* ROM loading & inspection */
STORM_ATARI_API int storm_atari_load_rom_file(StormAtariContext* ctx, const char* rom_path);
STORM_ATARI_API int storm_atari_load_rom_buffer(StormAtariContext* ctx, const void* data, size_t size, const char* virtual_name);
STORM_ATARI_API void storm_atari_unload_rom(StormAtariContext* ctx);
STORM_ATARI_API int storm_atari_inspect_rom_file(const char* rom_path, StormAtariRomInfo* out_info);
STORM_ATARI_API int storm_atari_inspect_rom_buffer(const void* data, size_t size, const char* virtual_name, StormAtariRomInfo* out_info);
STORM_ATARI_API int storm_atari_get_rom_info(const StormAtariContext* ctx, StormAtariRomInfo* out_info);

/* IPS/UPS/BPS soft patching */
STORM_ATARI_API int storm_atari_apply_patch_file(StormAtariContext* ctx, const char* patch_path);
STORM_ATARI_API int storm_atari_apply_patch_buffer(const void* rom_data, size_t rom_size,
                                                   const void* patch_data, size_t patch_size,
                                                   uint8_t** out_patched, size_t* out_size);
STORM_ATARI_API void storm_atari_free_buffer(void* ptr);

/* Execution */
STORM_ATARI_API void storm_atari_set_keys(StormAtariContext* ctx, uint32_t mask);
STORM_ATARI_API void storm_atari_set_player_keys(StormAtariContext* ctx, int port, uint32_t mask);
STORM_ATARI_API void storm_atari_set_keyboard_key(StormAtariContext* ctx, int key_code, int pressed);
STORM_ATARI_API int storm_atari_run_frame(StormAtariContext* ctx);
STORM_ATARI_API void storm_atari_set_fast_forward(StormAtariContext* ctx, float mult);

/* Video */
STORM_ATARI_API int storm_atari_get_video_info(const StormAtariContext* ctx, int* out_w, int* out_h, float* out_fps);
STORM_ATARI_API int storm_atari_copy_frame(StormAtariContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format);
STORM_ATARI_API int storm_atari_get_raw_frame_rgba(const StormAtariContext* ctx, const uint32_t** out_ptr, int* out_w, int* out_h);
STORM_ATARI_API int storm_atari_copy_raw_frame_rgba(const StormAtariContext* ctx, uint32_t* dst, int max_pixels, int* out_w, int* out_h);

/* Audio */
STORM_ATARI_API int storm_atari_read_audio(StormAtariContext* ctx, int16_t* dst_interleaved, int max_frames);
STORM_ATARI_API void storm_atari_set_audio_buffer_level(StormAtariContext* ctx, float fill_ratio);
STORM_ATARI_API void storm_atari_set_audio_latency_ms(StormAtariContext* ctx, int latency_ms);
STORM_ATARI_API void storm_atari_set_audio_stereo_panorama(StormAtariContext* ctx, int level);
STORM_ATARI_API void storm_atari_set_rewind_active(StormAtariContext* ctx, int active);
STORM_ATARI_API void storm_atari_flush_rewind_audio(StormAtariContext* ctx);

/* Savestates & SRAM */
STORM_ATARI_API int storm_atari_save_state_file(StormAtariContext* ctx, const char* path);
STORM_ATARI_API int storm_atari_load_state_file(StormAtariContext* ctx, const char* path);
STORM_ATARI_API int storm_atari_save_state_buffer(StormAtariContext* ctx, void* dst, size_t capacity, size_t* out_size);
STORM_ATARI_API int storm_atari_load_state_buffer(StormAtariContext* ctx, const void* src, size_t size);
STORM_ATARI_API int storm_atari_save_sram_file(StormAtariContext* ctx, const char* path);
STORM_ATARI_API int storm_atari_load_sram_file(StormAtariContext* ctx, const char* path);
STORM_ATARI_API int storm_atari_is_sram_dirty(const StormAtariContext* ctx);

/* Rewind */
STORM_ATARI_API int storm_atari_rewind_step(StormAtariContext* ctx);
STORM_ATARI_API int storm_atari_rewind_step_speed(StormAtariContext* ctx, float speed_mult);
STORM_ATARI_API int storm_atari_rewind_available_frames(const StormAtariContext* ctx);

/* Cheats */
STORM_ATARI_API void storm_atari_cheats_clear(StormAtariContext* ctx);
STORM_ATARI_API int storm_atari_cheat_add(StormAtariContext* ctx, const char* name, const char* code, int enabled);

/* Memory & RetroAchievements */
STORM_ATARI_API size_t storm_atari_read_memory(const StormAtariContext* ctx, int region, uint32_t addr, uint8_t* dst, size_t len);
STORM_ATARI_API int storm_atari_write_memory(StormAtariContext* ctx, int region, uint32_t addr, const uint8_t* src, size_t len);
STORM_ATARI_API int storm_atari_compute_ra_hash(const char* rom_path, int platform, char* out_hash_33);
STORM_ATARI_API int storm_atari_compute_ra_hash_buffer(const void* data, size_t size, int platform, char* out_hash_33);
STORM_ATARI_API int storm_atari_get_loaded_ra_hash(const StormAtariContext* ctx, char* out_hash_33);

/* Resolution Upscaling & Performance */
STORM_ATARI_API void storm_atari_set_upscale(StormAtariContext* ctx, int scale_1_to_4, int upscale_mode);
STORM_ATARI_API int storm_atari_get_upscaled_size(const StormAtariContext* ctx, int* out_w, int* out_h);
STORM_ATARI_API int storm_atari_copy_upscaled_frame(StormAtariContext* ctx, uint32_t* dst, int dst_stride_px, int pixel_format, int* out_w, int* out_h);
STORM_ATARI_API void storm_atari_set_performance(StormAtariContext* ctx, int cpu_overclock_pct, int frame_skip);

/* RAM Cheat Finder */
STORM_ATARI_API int storm_atari_mem_search_reset(StormAtariContext* ctx, int region, int value_size_bytes);
STORM_ATARI_API int storm_atari_mem_search_filter(StormAtariContext* ctx, int cmp_op, uint32_t target_value);
STORM_ATARI_API int storm_atari_mem_search_get_results(const StormAtariContext* ctx, uint32_t* out_addrs, uint32_t* out_vals, int max_count);

/* Device Optimization, STORM COMPILER Telemetry & Multiplayer */
typedef struct StormAtariCompilerStats {
    int      enabled;
    int      mode;
    int      idle_opt_active;
    int      simd_enabled;
    uint64_t fastmem_hits;
    uint64_t fastmem_misses;
    uint64_t simd_frames_processed;
    uint64_t simd_rewind_blocks_scanned;
    uint64_t zero_copy_frames;
    double   avg_frame_time_us;
    char     compiler_name[32];
    char     core_name[32];
    char     simd_backend[32];
} StormAtariCompilerStats;

STORM_ATARI_API void storm_atari_set_optimization_profile(StormAtariContext* ctx, int profile);
STORM_ATARI_API void storm_atari_set_compiler_config(StormAtariContext* ctx, int enabled, int mode);
STORM_ATARI_API int storm_atari_get_compiler_stats(const StormAtariContext* ctx, StormAtariCompilerStats* out_stats);
STORM_ATARI_API int storm_atari_resolve_compiler_mode(int mode);
STORM_ATARI_API int storm_atari_link_start(StormAtariContext* ctx, int mode, const char* host_ip, int port, int clock_port, const char* room_name);
STORM_ATARI_API void storm_atari_link_stop(StormAtariContext* ctx);
STORM_ATARI_API int storm_atari_link_get_status(const StormAtariContext* ctx, StormAtariLinkStatus* out_status);
STORM_ATARI_API int storm_atari_lan_discover(StormAtariLanRoom* out_rooms, int max_rooms, int timeout_ms);

/* Palette Info */
STORM_ATARI_API int storm_atari_get_palette_count(void);
STORM_ATARI_API const char* storm_atari_get_palette_name(int index);

/* RetroAchievements Hardcore Gatekeeper & Live Runtime */
#define STORM_ERR_HARDCORE_BLOCKED (-10)

enum {
    STORM_RA_EVENT_NONE             = 0,
    STORM_RA_EVENT_ACH_TRIGGERED    = 1,
    STORM_RA_EVENT_ACH_PRIMED       = 2,
    STORM_RA_EVENT_ACH_UNPRIMED     = 3,
    STORM_RA_EVENT_ACH_MEASURED     = 4,
    STORM_RA_EVENT_LBOARD_STARTED   = 5,
    STORM_RA_EVENT_LBOARD_UPDATED   = 6,
    STORM_RA_EVENT_LBOARD_CANCELED  = 7,
    STORM_RA_EVENT_LBOARD_TRIGGERED = 8,
    STORM_RA_EVENT_ACH_RESET        = 9,
};

typedef struct StormAtariRaEvent {
    int      type;
    uint32_t id;
    int32_t  value;
    int32_t  target;
    char     formatted[64];
} StormAtariRaEvent;

STORM_ATARI_API int storm_atari_set_hardcore_mode(StormAtariContext* ctx, int enabled);
STORM_ATARI_API int storm_atari_get_hardcore_mode(const StormAtariContext* ctx);

STORM_ATARI_API void storm_atari_ra_reset(StormAtariContext* ctx);
STORM_ATARI_API void storm_atari_ra_clear_all(StormAtariContext* ctx);
STORM_ATARI_API int  storm_atari_ra_activate_achievement(StormAtariContext* ctx, uint32_t id, const char* memaddr);
STORM_ATARI_API void storm_atari_ra_deactivate_achievement(StormAtariContext* ctx, uint32_t id);
STORM_ATARI_API int  storm_atari_ra_activate_leaderboard(StormAtariContext* ctx, uint32_t id, const char* memaddr, const char* format);
STORM_ATARI_API void storm_atari_ra_deactivate_leaderboard(StormAtariContext* ctx, uint32_t id);
STORM_ATARI_API int  storm_atari_ra_activate_rich_presence(StormAtariContext* ctx, const char* script);
STORM_ATARI_API int  storm_atari_ra_poll_event(StormAtariContext* ctx, StormAtariRaEvent* out_event);
STORM_ATARI_API int  storm_atari_ra_get_rich_presence(StormAtariContext* ctx, char* out_buf, int buf_size);
STORM_ATARI_API int  storm_atari_ra_get_achievement_measured(const StormAtariContext* ctx, uint32_t id, uint32_t* out_val, uint32_t* out_target);
STORM_ATARI_API int  storm_atari_ra_get_achievement_state(const StormAtariContext* ctx, uint32_t id);

STORM_ATARI_API int  storm_atari_ra_serialize_progress(const StormAtariContext* ctx, uint8_t* dst, int capacity);
STORM_ATARI_API int  storm_atari_ra_deserialize_progress(StormAtariContext* ctx, const uint8_t* src, int size);

STORM_ATARI_API int  storm_atari_ra_build_login_request(const char* username, const char* password, const char* api_token,
                                                        char* out_url, int url_cap, char* out_post, int post_cap);
STORM_ATARI_API int  storm_atari_ra_build_start_session_request(const char* username, const char* api_token, uint32_t game_id,
                                                                const char* game_hash, int hardcore,
                                                                char* out_url, int url_cap, char* out_post, int post_cap);
STORM_ATARI_API int  storm_atari_ra_build_award_request(const char* username, const char* api_token, uint32_t achievement_id,
                                                        int hardcore, const char* game_hash,
                                                        char* out_url, int url_cap, char* out_post, int post_cap);
STORM_ATARI_API int  storm_atari_ra_build_lboard_request(const char* username, const char* api_token, uint32_t lboard_id,
                                                         int32_t score, const char* game_hash,
                                                         char* out_url, int url_cap, char* out_post, int post_cap);
STORM_ATARI_API int  storm_atari_ra_build_ping_request(const char* username, const char* api_token, uint32_t game_id,
                                                       const char* rich_presence, const char* game_hash, int hardcore,
                                                       char* out_url, int url_cap, char* out_post, int post_cap);

/* Unified Netplay & SIMD */
enum {
    STORM_NETPLAY_MODE_NONE             = 0,
    STORM_NETPLAY_MODE_LOCAL            = 1,
    STORM_NETPLAY_MODE_LAN_HOST         = 2,
    STORM_NETPLAY_MODE_LAN_CLIENT       = 3,
    STORM_NETPLAY_MODE_INTERNET_HOST    = 4,
    STORM_NETPLAY_MODE_INTERNET_CLIENT  = 5,
    STORM_NETPLAY_MODE_LOCAL_NET_HOST   = 6,
    STORM_NETPLAY_MODE_LOCAL_NET_CLIENT = 7,
};

typedef struct StormNetplayStatus {
    int32_t  mode;
    int32_t  active;
    int32_t  connected;
    int32_t  player_slot;
    int32_t  player_count;
    int32_t  ping_ms;
    uint64_t tx_packets;
    uint64_t rx_packets;
    char     room_code[64];
    char     status_text[64];
} StormNetplayStatus;

typedef struct StormNetplayLanRoom {
    char     host_ip[64];
    uint16_t port;
    char     room_name[64];
    char     emulator[32];
    char     game_title[128];
    int32_t  player_count;
} StormNetplayLanRoom;

typedef int (*StormNetplayRelaySendCallback)(const char* room_code,
                                             uint32_t frame,
                                             uint16_t channel,
                                             uint8_t player_slot,
                                             uint8_t flags,
                                             const uint8_t* payload,
                                             uint16_t payload_len,
                                             void* user_data);

STORM_ATARI_API int  storm_atari_netplay_start_local(StormAtariContext* ctx, const char* game_title);
STORM_ATARI_API int  storm_atari_netplay_start_lan_host(StormAtariContext* ctx, const char* game_title, const char* room_name, uint16_t tcp_port);
STORM_ATARI_API int  storm_atari_netplay_start_lan_client(StormAtariContext* ctx, const char* host_ip, uint16_t tcp_port);
STORM_ATARI_API int  storm_atari_netplay_start_internet(StormAtariContext* ctx, int mode, const char* room_code, int player_slot,
                                                        const char* game_title, StormNetplayRelaySendCallback relay_cb, void* user_data);
STORM_ATARI_API int  storm_atari_netplay_discover_lan(StormNetplayLanRoom* out_rooms, int max_rooms, int timeout_ms);
STORM_ATARI_API int  storm_atari_netplay_push_relay_packet(StormAtariContext* ctx, uint32_t frame, uint16_t channel, uint8_t player_slot,
                                                           uint8_t flags, const uint8_t* payload, uint16_t payload_len);
STORM_ATARI_API int  storm_atari_netplay_get_status(const StormAtariContext* ctx, StormNetplayStatus* out_status);
STORM_ATARI_API void storm_atari_netplay_stop(StormAtariContext* ctx);
STORM_ATARI_API int  storm_atari_netplay_send_input(StormAtariContext* ctx, uint32_t frame, uint8_t player_slot, uint32_t pad_mask);
STORM_ATARI_API int  storm_atari_netplay_poll_input(StormAtariContext* ctx, uint32_t* out_frame, uint8_t* out_player_slot, uint32_t* out_pad_mask);
STORM_ATARI_API int  storm_atari_netplay_pop_outbound_packet(StormAtariContext* ctx, uint32_t* out_frame, uint16_t* out_channel,
                                                             uint8_t* out_player_slot, uint8_t* out_flags,
                                                             uint8_t* out_payload, int max_payload_len);
STORM_ATARI_API int  storm_atari_netplay_set_relay_info(StormAtariContext* ctx, int player_count, int ping_ms);

STORM_ATARI_API const char* storm_atari_b2_detect_simd(int* out_hw_simd);
STORM_ATARI_API void storm_atari_b2_swizzle_rgba_to_bgra(const uint32_t* src, uint32_t* dst, int count, int use_simd);
STORM_ATARI_API void storm_atari_b2_upscale_nearest(const uint32_t* src, int sw, int sh, int scale, uint32_t* dst, int dst_stride_px, int use_simd);


/* Compatibility ABI stubs for unified frontends */
STORM_ATARI_API int storm_atari_get_dmg_palette_count(void);
STORM_ATARI_API const char* storm_atari_get_dmg_palette_name(int index);
STORM_ATARI_API float storm_atari_get_rumble(const StormAtariContext* ctx);
STORM_ATARI_API int storm_atari_printer_poll_image(StormAtariContext* ctx, uint32_t* dst_rgba, int max_pixels, int* out_w, int* out_h);
STORM_ATARI_API int storm_atari_set_atari_config(StormAtariContext* ctx, const char* bios_path, int palette_index);
STORM_ATARI_API int storm_atari_set_atari_xegs_config(StormAtariContext* ctx, const char* bios_path, int palette_index);
STORM_ATARI_API void storm_atari_set_gyro(StormAtariContext* ctx, float z);
STORM_ATARI_API void storm_atari_set_rtc(StormAtariContext* ctx, int use_host, int64_t epoch);
STORM_ATARI_API void storm_atari_set_solar_lux(StormAtariContext* ctx, int lux_0_to_10);
STORM_ATARI_API void storm_atari_set_tilt(StormAtariContext* ctx, float x, float y);

#ifdef __cplusplus
}
#endif

#endif /* STORM_ATARI_CORE_H */
