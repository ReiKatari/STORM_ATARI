cmake_minimum_required(VERSION 3.22)
project(storm_atari_core LANGUAGES C CXX)

# Portable sccache auto-detection for fast incremental rebuilds
if(NOT CMAKE_C_COMPILER_LAUNCHER)
    find_program(STORM_SCCACHE_EXE sccache)
    if(STORM_SCCACHE_EXE)
        set(CMAKE_C_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${STORM_SCCACHE_EXE}")
    endif()
endif()


set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    add_compile_options(/MP2 /wd4244 /wd4267 /wd4146 /wd4996 /wd4018 /wd4200 /wd4090 /wd4311 /wd4312 $<$<NOT:$<CONFIG:Debug>>:/Gy>)
    add_link_options($<$<NOT:$<CONFIG:Debug>>:/OPT:REF> $<$<NOT:$<CONFIG:Debug>>:/OPT:ICF>)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS _CRT_SECURE_NO_DEPRECATE NOMINMAX WIN32_LEAN_AND_MEAN)
endif()

# ------------------------------------------------------------------------------
# 1. Stella libretro core (Atari 2600 / Coleco Gemini) - isolated SHARED library
# ------------------------------------------------------------------------------
set(STELLA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/stella")
set(STELLA_SRC
    "${STELLA_DIR}/stella/src/common/Base.cxx"
    "${STELLA_DIR}/stella/src/common/Sound.cxx"
    "${STELLA_DIR}/stella/src/emucore/AtariVox.cxx"
    "${STELLA_DIR}/stella/src/emucore/Booster.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartARM.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart0840.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart0FA0.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart03E0.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartWD.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart2K.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart3E.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart3EX.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart3EPlus.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart3F.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart4A50.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart4K.cxx"
    "${STELLA_DIR}/stella/src/emucore/Cart4KSC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartAR.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartBF.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartBFSC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartBUS.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartCDF.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartCM.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartCTY.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartCV.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartDF.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartDFSC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartDPC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartDPCPlus.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartE0.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartE7.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartEF.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartEnhanced.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartEFSC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF0.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF4.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF4SC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF6.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF6SC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF8.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartF8SC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartFA.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartFA2.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartFC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartFE.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartGL.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartMC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartMDM.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartMVC.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartSB.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartTVBoy.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartUA.cxx"
    "${STELLA_DIR}/stella/src/emucore/CartX07.cxx"
    "${STELLA_DIR}/stella/src/emucore/CompuMate.cxx"
    "${STELLA_DIR}/stella/src/emucore/Console.cxx"
    "${STELLA_DIR}/stella/src/emucore/Control.cxx"
    "${STELLA_DIR}/stella/src/emucore/Driving.cxx"
    "${STELLA_DIR}/stella/src/emucore/Genesis.cxx"
    "${STELLA_DIR}/stella/src/emucore/Joystick.cxx"
    "${STELLA_DIR}/stella/src/emucore/Keyboard.cxx"
    "${STELLA_DIR}/stella/src/emucore/KidVid.cxx"
    "${STELLA_DIR}/stella/src/emucore/M6502.cxx"
    "${STELLA_DIR}/stella/src/emucore/M6532.cxx"
    "${STELLA_DIR}/stella/src/emucore/MD5.cxx"
    "${STELLA_DIR}/stella/src/emucore/MindLink.cxx"
    "${STELLA_DIR}/stella/src/emucore/MT24LC256.cxx"
    "${STELLA_DIR}/stella/src/emucore/NullDev.cxx"
    "${STELLA_DIR}/stella/src/emucore/Paddles.cxx"
    "${STELLA_DIR}/stella/src/emucore/QuadTari.cxx"
    "${STELLA_DIR}/stella/src/emucore/Props.cxx"
    "${STELLA_DIR}/stella/src/emucore/PropsSet.cxx"
    "${STELLA_DIR}/stella/src/emucore/Random.cxx"
    "${STELLA_DIR}/stella/src/emucore/SaveKey.cxx"
    "${STELLA_DIR}/stella/src/emucore/Serializer.cxx"
    "${STELLA_DIR}/stella/src/emucore/Settings.cxx"
    "${STELLA_DIR}/stella/src/emucore/StateManager.cxx"
    "${STELLA_DIR}/stella/src/emucore/Switches.cxx"
    "${STELLA_DIR}/stella/src/emucore/System.cxx"
    "${STELLA_DIR}/stella/src/emucore/TIA.cxx"
    "${STELLA_DIR}/stella/src/emucore/TIASnd.cxx"
    "${STELLA_DIR}/stella/src/emucore/TIATables.cxx"
    "${STELLA_DIR}/stella/src/emucore/TrackBall.cxx"
    "${STELLA_DIR}/libretro.cxx"
    "${STELLA_DIR}/stella/src/emucore/Thumbulator.c"
    "${STELLA_DIR}/libretro-common/compat/compat_posix_string.c"
    "${STELLA_DIR}/libretro-common/compat/compat_strcasestr.c"
    "${STELLA_DIR}/libretro-common/compat/compat_snprintf.c"
    "${STELLA_DIR}/libretro-common/compat/compat_strl.c"
    "${STELLA_DIR}/libretro-common/compat/fopen_utf8.c"
    "${STELLA_DIR}/libretro-common/encodings/encoding_utf.c"
    "${STELLA_DIR}/libretro-common/file/file_path.c"
    "${STELLA_DIR}/libretro-common/file/file_path_io.c"
    "${STELLA_DIR}/libretro-common/time/rtime.c"
    "${STELLA_DIR}/libretro-common/streams/file_stream.c"
    "${STELLA_DIR}/libretro-common/streams/file_stream_transforms.c"
    "${STELLA_DIR}/libretro-common/string/stdstring.c"
    "${STELLA_DIR}/libretro-common/vfs/vfs_implementation.c"
)
add_library(storm_atari_stella SHARED ${STELLA_SRC})
target_include_directories(storm_atari_stella PRIVATE
    "${STELLA_DIR}"
    "${STELLA_DIR}/stella"
    "${STELLA_DIR}/stella/src"
    "${STELLA_DIR}/stella/stubs"
    "${STELLA_DIR}/stella/src/emucore"
    "${STELLA_DIR}/stella/src/common"
    "${STELLA_DIR}/stella/src/gui"
    "${STELLA_DIR}/libretro-common/include"
)
target_compile_definitions(storm_atari_stella PRIVATE __LIBRETRO__ THUMB_SUPPORT)
if(MSVC)
    target_compile_options(storm_atari_stella PRIVATE /EHsc $<$<NOT:$<CONFIG:Debug>>:/O2> $<$<NOT:$<CONFIG:Debug>>:/Oi> $<$<NOT:$<CONFIG:Debug>>:/Ot>)
    set_target_properties(storm_atari_stella PROPERTIES PREFIX "" OUTPUT_NAME "storm_atari_stella")
else()
    target_compile_options(storm_atari_stella PRIVATE -Wno-unused-parameter -Wno-sign-compare -Wno-deprecated-declarations $<$<NOT:$<CONFIG:Debug>>:-O3> $<$<NOT:$<CONFIG:Debug>>:-fno-math-errno> $<$<NOT:$<CONFIG:Debug>>:-fno-trapping-math> $<$<NOT:$<CONFIG:Debug>>:-fomit-frame-pointer>)
    target_compile_options(storm_atari_stella PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=c++17;-fexceptions;-Wno-reorder>)
    if(ANDROID)
        target_link_options(storm_atari_stella PRIVATE "-Wl,-z,max-page-size=16384")
        target_link_libraries(storm_atari_stella PRIVATE log m)
    endif()
endif()

# ------------------------------------------------------------------------------
# 2. Atari800 libretro core (Atari 5200 / Atari XEGS) - isolated SHARED library
#    Includes built-in Altirra OS ROMs
# ------------------------------------------------------------------------------
set(ATARI800_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/atari800")
set(ATARI800_SRC
    "${ATARI800_DIR}/libretro/libretro-common/streams/memory_stream.c"
    "${ATARI800_DIR}/libretro/libretro-common/compat/compat_strl.c"
    "${ATARI800_DIR}/libretro/libretro-common/compat/compat_strcasestr.c"
    "${ATARI800_DIR}/libretro/libretro-common/compat/fopen_utf8.c"
    "${ATARI800_DIR}/libretro/libretro-common/encodings/encoding_utf.c"
    "${ATARI800_DIR}/libretro/libretro-common/file/file_path.c"
    "${ATARI800_DIR}/libretro/libretro-common/file/file_path_io.c"
    "${ATARI800_DIR}/libretro/libretro-common/string/stdstring.c"
    "${ATARI800_DIR}/libretro/libretro-common/time/rtime.c"
    "${ATARI800_DIR}/libretro/libretro-common/vfs/vfs_implementation.c"
    "${ATARI800_DIR}/libretro/carts_hash.c"
    "${ATARI800_DIR}/libretro/libretro-core.c"
    "${ATARI800_DIR}/libretro/core-mapper.c"
    "${ATARI800_DIR}/libretro/graph.c"
    "${ATARI800_DIR}/libretro/vkbd.c"
    "${ATARI800_DIR}/libretro/retro_strings.c"
    "${ATARI800_DIR}/libretro/retro_utils.c"
    "${ATARI800_DIR}/libretro/retro_disk_control.c"
    "${ATARI800_DIR}/libretro/retro_vfs.c"
    "${ATARI800_DIR}/atari800/src/acidtest.c"
    "${ATARI800_DIR}/atari800/src/afile.c"
    "${ATARI800_DIR}/atari800/src/antic.c"
    "${ATARI800_DIR}/atari800/src/atari.c"
    "${ATARI800_DIR}/atari800/src/binload.c"
    "${ATARI800_DIR}/atari800/src/cartridge.c"
    "${ATARI800_DIR}/atari800/src/cassette.c"
    "${ATARI800_DIR}/atari800/src/compfile.c"
    "${ATARI800_DIR}/atari800/src/cfg.c"
    "${ATARI800_DIR}/atari800/src/cpu.c"
    "${ATARI800_DIR}/atari800/src/crc32.c"
    "${ATARI800_DIR}/atari800/src/devices.c"
    "${ATARI800_DIR}/atari800/src/cartridge_info.c"
    "${ATARI800_DIR}/atari800/src/esc.c"
    "${ATARI800_DIR}/atari800/src/gtia.c"
    "${ATARI800_DIR}/atari800/src/img_tape.c"
    "${ATARI800_DIR}/atari800/src/log.c"
    "${ATARI800_DIR}/atari800/src/memory.c"
    "${ATARI800_DIR}/atari800/src/monitor.c"
    "${ATARI800_DIR}/atari800/src/pbi.c"
    "${ATARI800_DIR}/atari800/src/pia.c"
    "${ATARI800_DIR}/atari800/src/pokey.c"
    "${ATARI800_DIR}/atari800/src/pokeysnd.c"
    "${ATARI800_DIR}/atari800/src/mzpokeysnd.c"
    "${ATARI800_DIR}/atari800/src/remez.c"
    "${ATARI800_DIR}/atari800/src/rtime.c"
    "${ATARI800_DIR}/atari800/src/sio.c"
    "${ATARI800_DIR}/atari800/src/sysrom.c"
    "${ATARI800_DIR}/atari800/src/util.c"
    "${ATARI800_DIR}/atari800/src/sound.c"
    "${ATARI800_DIR}/atari800/src/pbi_proto80.c"
    "${ATARI800_DIR}/atari800/src/af80.c"
    "${ATARI800_DIR}/atari800/src/input.c"
    "${ATARI800_DIR}/atari800/src/statesav.c"
    "${ATARI800_DIR}/atari800/src/ui_basic.c"
    "${ATARI800_DIR}/atari800/src/ui.c"
    "${ATARI800_DIR}/atari800/src/artifact.c"
    "${ATARI800_DIR}/atari800/src/colours.c"
    "${ATARI800_DIR}/atari800/src/colours_ntsc.c"
    "${ATARI800_DIR}/atari800/src/colours_pal.c"
    "${ATARI800_DIR}/atari800/src/colours_external.c"
    "${ATARI800_DIR}/atari800/src/screen.c"
    "${ATARI800_DIR}/atari800/src/cycle_map.c"
    "${ATARI800_DIR}/atari800/src/pbi_mio.c"
    "${ATARI800_DIR}/atari800/src/pbi_bb.c"
    "${ATARI800_DIR}/atari800/src/pbi_scsi.c"
    "${ATARI800_DIR}/atari800/src/ide.c"
    "${ATARI800_DIR}/atari800/src/xep80.c"
    "${ATARI800_DIR}/atari800/src/xep80_fonts.c"
    "${ATARI800_DIR}/atari800/src/file_export.c"
    "${ATARI800_DIR}/atari800/src/filter_ntsc.c"
    "${ATARI800_DIR}/atari800/src/atari_ntsc/atari_ntsc.c"
    "${ATARI800_DIR}/libretro/platform.c"
    "${ATARI800_DIR}/atari800/src/roms/altirraos_xl.c"
    "${ATARI800_DIR}/atari800/src/roms/altirraos_800.c"
    "${ATARI800_DIR}/atari800/src/roms/altirra_basic.c"
    "${ATARI800_DIR}/atari800/src/roms/altirra_5200_os.c"
    "${ATARI800_DIR}/atari800/src/roms/altirra_5200_charset.c"
    "${ATARI800_DIR}/deps/zlib/adler32.c"
    "${ATARI800_DIR}/deps/zlib/crc32.c"
    "${ATARI800_DIR}/deps/zlib/deflate.c"
    "${ATARI800_DIR}/deps/zlib/gzclose.c"
    "${ATARI800_DIR}/deps/zlib/gzlib.c"
    "${ATARI800_DIR}/deps/zlib/gzread.c"
    "${ATARI800_DIR}/deps/zlib/gzwrite.c"
    "${ATARI800_DIR}/deps/zlib/inffast.c"
    "${ATARI800_DIR}/deps/zlib/inflate.c"
    "${ATARI800_DIR}/deps/zlib/inftrees.c"
    "${ATARI800_DIR}/deps/zlib/trees.c"
    "${ATARI800_DIR}/deps/zlib/zutil.c"
)
add_library(storm_atari_atari800 SHARED ${ATARI800_SRC})
target_include_directories(storm_atari_atari800 PRIVATE
    "${ATARI800_DIR}"
    "${ATARI800_DIR}/atari800/src"
    "${ATARI800_DIR}/libretro"
    "${ATARI800_DIR}/libretro/libretro-common/include"
    "${ATARI800_DIR}/libretro/libretro-common/include/compat/zlib"
    "${ATARI800_DIR}/deps/zlib"
)
target_compile_definitions(storm_atari_atari800 PRIVATE __LIBRETRO__ HAVE_CONFIG_H RETRO=1)
if(MSVC)
    target_sources(storm_atari_atari800 PRIVATE "${ATARI800_DIR}/libretro/libretro-common/compat/compat_posix_string.c")
    target_compile_options(storm_atari_atari800 PRIVATE $<$<NOT:$<CONFIG:Debug>>:/O2> $<$<NOT:$<CONFIG:Debug>>:/Oi> $<$<NOT:$<CONFIG:Debug>>:/Ot>)
    set_target_properties(storm_atari_atari800 PROPERTIES PREFIX "" OUTPUT_NAME "storm_atari_atari800")
else()
    target_compile_options(storm_atari_atari800 PRIVATE -std=gnu11 -Wno-unused-parameter -Wno-sign-compare -Wno-implicit-function-declaration -Wno-incompatible-pointer-types $<$<NOT:$<CONFIG:Debug>>:-O3> $<$<NOT:$<CONFIG:Debug>>:-fno-math-errno> $<$<NOT:$<CONFIG:Debug>>:-fno-trapping-math> $<$<NOT:$<CONFIG:Debug>>:-fomit-frame-pointer>)
    if(ANDROID)
        target_link_options(storm_atari_atari800 PRIVATE "-Wl,-z,max-page-size=16384")
        target_link_libraries(storm_atari_atari800 PRIVATE log m)
    else()
        target_link_libraries(storm_atari_atari800 PRIVATE m)
    endif()
endif()

# ------------------------------------------------------------------------------
# 3. ProSystem libretro core (Atari 7800) - isolated SHARED library
# ------------------------------------------------------------------------------
set(PROSYSTEM_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/prosystem")
set(PROSYSTEM_SRC
    "${PROSYSTEM_DIR}/core/libretro.c"
    "${PROSYSTEM_DIR}/core/Bios.c"
    "${PROSYSTEM_DIR}/core/BupChip.c"
    "${PROSYSTEM_DIR}/core/Cartridge.c"
    "${PROSYSTEM_DIR}/core/Database.c"
    "${PROSYSTEM_DIR}/core/Hash.c"
    "${PROSYSTEM_DIR}/core/Maria.c"
    "${PROSYSTEM_DIR}/core/Memory.c"
    "${PROSYSTEM_DIR}/core/Palette.c"
    "${PROSYSTEM_DIR}/core/Pokey.c"
    "${PROSYSTEM_DIR}/core/ProSystem.c"
    "${PROSYSTEM_DIR}/core/Region.c"
    "${PROSYSTEM_DIR}/core/Riot.c"
    "${PROSYSTEM_DIR}/core/Sally.c"
    "${PROSYSTEM_DIR}/core/Tia.c"
    "${PROSYSTEM_DIR}/bupboop/coretone/channel.c"
    "${PROSYSTEM_DIR}/bupboop/coretone/coretone.c"
    "${PROSYSTEM_DIR}/bupboop/coretone/music.c"
    "${PROSYSTEM_DIR}/bupboop/coretone/sample.c"
    "${PROSYSTEM_DIR}/libretro-common/compat/compat_posix_string.c"
    "${PROSYSTEM_DIR}/libretro-common/compat/compat_strcasestr.c"
    "${PROSYSTEM_DIR}/libretro-common/compat/compat_snprintf.c"
    "${PROSYSTEM_DIR}/libretro-common/compat/compat_strl.c"
    "${PROSYSTEM_DIR}/libretro-common/compat/fopen_utf8.c"
    "${PROSYSTEM_DIR}/libretro-common/encodings/encoding_utf.c"
    "${PROSYSTEM_DIR}/libretro-common/file/file_path.c"
    "${PROSYSTEM_DIR}/libretro-common/file/file_path_io.c"
    "${PROSYSTEM_DIR}/libretro-common/streams/file_stream.c"
    "${PROSYSTEM_DIR}/libretro-common/streams/file_stream_transforms.c"
    "${PROSYSTEM_DIR}/libretro-common/string/stdstring.c"
    "${PROSYSTEM_DIR}/libretro-common/time/rtime.c"
    "${PROSYSTEM_DIR}/libretro-common/vfs/vfs_implementation.c"
)
add_library(storm_atari_prosystem SHARED ${PROSYSTEM_SRC})
target_include_directories(storm_atari_prosystem PRIVATE
    "${PROSYSTEM_DIR}/core"
    "${PROSYSTEM_DIR}/bupboop"
    "${PROSYSTEM_DIR}/libretro-common/include"
)
target_compile_definitions(storm_atari_prosystem PRIVATE __LIBRETRO__)
if(MSVC)
    target_compile_options(storm_atari_prosystem PRIVATE $<$<NOT:$<CONFIG:Debug>>:/O2> $<$<NOT:$<CONFIG:Debug>>:/Oi> $<$<NOT:$<CONFIG:Debug>>:/Ot>)
    set_target_properties(storm_atari_prosystem PROPERTIES PREFIX "" OUTPUT_NAME "storm_atari_prosystem")
else()
    target_compile_options(storm_atari_prosystem PRIVATE -std=gnu11 -Wno-unused-parameter -Wno-sign-compare $<$<NOT:$<CONFIG:Debug>>:-O3> $<$<NOT:$<CONFIG:Debug>>:-fno-math-errno> $<$<NOT:$<CONFIG:Debug>>:-fno-trapping-math> $<$<NOT:$<CONFIG:Debug>>:-fomit-frame-pointer>)
    if(ANDROID)
        target_link_options(storm_atari_prosystem PRIVATE "-Wl,-z,max-page-size=16384")
        target_link_libraries(storm_atari_prosystem PRIVATE log m)
    else()
        target_link_libraries(storm_atari_prosystem PRIVATE m)
    endif()
endif()

# ------------------------------------------------------------------------------
# 4. rcheevos static library (RetroAchievements hashing + runtime)
# ------------------------------------------------------------------------------
file(GLOB_RECURSE RCHEEVOS_SRC
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/api/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/hash/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/runtime/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src/util/*.c"
)
add_library(rcheevos STATIC ${RCHEEVOS_SRC})
target_include_directories(rcheevos
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/src"
)
target_compile_definitions(rcheevos PRIVATE RC_HASH_NO_DISC RC_HASH_NO_ENCRYPTED)
if(MSVC)
    target_compile_options(rcheevos PRIVATE /wd4244 /wd4267 /wd4996 $<$<NOT:$<CONFIG:Debug>>:/O2> $<$<NOT:$<CONFIG:Debug>>:/Oi> $<$<NOT:$<CONFIG:Debug>>:/Ot>)
else()
    target_compile_options(rcheevos PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3> $<$<NOT:$<CONFIG:Debug>>:-fno-math-errno> $<$<NOT:$<CONFIG:Debug>>:-fno-trapping-math> $<$<NOT:$<CONFIG:Debug>>:-fomit-frame-pointer>)
endif()

# ------------------------------------------------------------------------------
# 5. Oboe & libadrenotools (Android only)
# ------------------------------------------------------------------------------
if(ANDROID)
    option(STORM_ENABLE_ADRENOTOOLS "Enable libadrenotools custom Vulkan driver loader on arm64-v8a" ON)
    add_subdirectory(third_party/oboe EXCLUDE_FROM_ALL)
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        add_subdirectory(third_party/libadrenotools EXCLUDE_FROM_ALL)
    endif()
endif()

# ------------------------------------------------------------------------------
# 6. Unified storm_atari_core shared library (dynamic libretro host)
# ------------------------------------------------------------------------------
set(STORM_CORE_SRC
    src/storm_atari_core.cpp
    src/storm_compiler.cpp
    src/storm_palettes.cpp
    src/storm_color_lut.cpp
    src/storm_audio_dsp.cpp
    src/storm_rewind.cpp
    src/storm_patcher.cpp
    src/storm_cheats.cpp
    src/storm_upscaler.cpp
    src/storm_mem_search.cpp
    src/storm_multiplayer.cpp
    src/storm_ra_runtime.cpp
    src/storm_netplay_transport.cpp
)

if(ANDROID)
    list(APPEND STORM_CORE_SRC
        jni/storm_atari_jni.cpp
        jni/storm_oboe_audio.cpp
        jni/storm_librashader.cpp
        jni/storm_gles3_renderer.cpp
        jni/storm_vulkan_renderer.cpp
        jni/storm_adpf.cpp
        jni/storm_cpu_policy.cpp
    )
endif()

add_library(storm_atari_core SHARED ${STORM_CORE_SRC})
add_dependencies(storm_atari_core storm_atari_stella storm_atari_atari800 storm_atari_prosystem)
target_include_directories(storm_atari_core
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
        "${CMAKE_CURRENT_SOURCE_DIR}/jni"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/stella/libretro-common/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/rcheevos/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/third_party/librashader"
)
target_compile_definitions(storm_atari_core PRIVATE STORM_ATARI_EXPORTS)
if(MSVC)
    target_compile_options(storm_atari_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:/O2> $<$<NOT:$<CONFIG:Debug>>:/Oi> $<$<NOT:$<CONFIG:Debug>>:/Ot> $<$<NOT:$<CONFIG:Debug>>:/Oy>)
else()
    target_compile_options(storm_atari_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-O3> $<$<NOT:$<CONFIG:Debug>>:-fno-math-errno> $<$<NOT:$<CONFIG:Debug>>:-fno-trapping-math> $<$<NOT:$<CONFIG:Debug>>:-fomit-frame-pointer> $<$<NOT:$<CONFIG:Debug>>:-funroll-loops>)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        target_compile_options(storm_atari_core PRIVATE $<$<NOT:$<CONFIG:Debug>>:-fvectorize> $<$<NOT:$<CONFIG:Debug>>:-fslp-vectorize>)
    endif()
endif()
target_link_libraries(storm_atari_core PRIVATE rcheevos)

if(ANDROID)
    target_link_libraries(storm_atari_core PRIVATE oboe GLESv3 EGL android log z dl)
    target_link_options(storm_atari_core PRIVATE "-Wl,-z,max-page-size=16384")
    if(CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a" AND STORM_ENABLE_ADRENOTOOLS)
        target_link_libraries(storm_atari_core PRIVATE adrenotools)
        target_compile_definitions(storm_atari_core PRIVATE STORM_HAS_ADRENOTOOLS=1 STORM_ENABLE_ADRENOTOOLS=1)
    endif()
elseif(WIN32)
    target_link_libraries(storm_atari_core PRIVATE ws2_32 shlwapi)
    set_target_properties(storm_atari_core PROPERTIES PREFIX "" OUTPUT_NAME "storm_atari_core")
else()
    target_link_libraries(storm_atari_core PRIVATE dl pthread)
endif()

if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8 AND NOT CMAKE_SYSTEM_PROCESSOR MATCHES "ARM64|aarch64")
    set_source_files_properties("src/storm_compiler.cpp" "src/storm_upscaler.cpp" PROPERTIES COMPILE_OPTIONS "/arch:AVX2")
endif()

if(NOT ANDROID)
    add_executable(core_smoke_test tests/core_smoke_test.cpp)
    target_include_directories(core_smoke_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src")
    target_link_libraries(core_smoke_test PRIVATE storm_atari_core)
endif()
