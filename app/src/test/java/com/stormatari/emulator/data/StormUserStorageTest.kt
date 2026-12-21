package com.stormatari.emulator.data

import org.junit.Assert.assertEquals
import org.junit.Assert.assertTrue
import org.junit.Test

class StormUserStorageTest {
    @Test
    fun rootFolderAndStandardSubdirsMatchE317Contract() {
        assertEquals("STORM ATARI", StormUserStorage.ROOT_FOLDER_NAME)
        val expected = listOf(
            "bios",
            "saves",
            "states",
            "cheats",
            "covers",
            "screenshots",
            "shaders",
            "bezels",
            "roms",
            "logs",
            "settings",
            "drivers",
            "cache",
        )
        assertEquals(expected, StormUserStorage.STANDARD_SUBDIRS)
        assertTrue(StormUserStorage.STANDARD_SUBDIRS.all { it == it.lowercase() })
        assertTrue(StormUserStorage.STANDARD_SUBDIRS.none { it.contains("vulkan_drivers") })
    }
}
