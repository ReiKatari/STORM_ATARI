package com.stormatari.emulator.sgw

import android.net.Uri
import com.stormatari.emulator.model.ConsoleSystem
import com.stormatari.emulator.model.RomEntry
import kotlinx.serialization.Serializable
import ru.stormgames.atari.NativeCore

enum class SgwPlatform(
    val platformId: Int,
    val label: String,
    val linkedGroup: String,
    val queryApi: Boolean = true,
) {
    ATARI_2600(41, "Atari 2600", "atari_classic_family"),
    COLECO_GEMINI(41, "Coleco Gemini", "atari_classic_family", queryApi = false),
    ATARI_2600_JR(41, "Coleco Gemini", "atari_classic_family", queryApi = false),
    ATARI_5200(508, "Atari 5200", "atari_5200"),
    ATARI_7800(43, "Atari 7800", "atari_7800"),
    ATARI_XEGS(50, "Atari XEGS", "atari_xegs");

    fun toConsoleSystem(): ConsoleSystem = when (this) {
        ATARI_2600 -> ConsoleSystem.ATARI_2600
        COLECO_GEMINI -> ConsoleSystem.COLECO_GEMINI
        ATARI_2600_JR -> ConsoleSystem.ATARI_2600_JR
        ATARI_5200 -> ConsoleSystem.ATARI_5200
        ATARI_7800 -> ConsoleSystem.ATARI_7800
        ATARI_XEGS -> ConsoleSystem.ATARI_XEGS
    }

    fun matchesFilter(entry: SgwGameEntry): Boolean =
        entry.platform == this || entry.platform.linkedGroup == linkedGroup

    fun matchesPlatform(other: SgwPlatform): Boolean =
        other == this || other.linkedGroup == linkedGroup

    companion object {
        fun matchesFilter(filterPlatform: SgwPlatform?, entry: SgwGameEntry): Boolean =
            filterPlatform == null || filterPlatform.matchesFilter(entry)

        fun fromPlatformId(id: Int): SgwPlatform? =
            if (id <= 0) null else entries.firstOrNull { it.platformId == id }

        fun fromConsoleSystem(system: ConsoleSystem): SgwPlatform = when (system) {
            ConsoleSystem.ATARI_2600 -> ATARI_2600
            ConsoleSystem.COLECO_GEMINI -> COLECO_GEMINI
            ConsoleSystem.ATARI_2600_JR -> ATARI_2600_JR
            ConsoleSystem.ATARI_5200 -> ATARI_5200
            ConsoleSystem.ATARI_7800 -> ATARI_7800
            ConsoleSystem.ATARI_XEGS -> ATARI_XEGS
        }

        fun fromNativePlatform(platform: Int): SgwPlatform = when (platform) {
            NativeCore.PLATFORM_COLECO_GEMINI -> COLECO_GEMINI
            NativeCore.PLATFORM_ATARI_2600_JR -> ATARI_2600_JR
            NativeCore.PLATFORM_ATARI_5200 -> ATARI_5200
            NativeCore.PLATFORM_ATARI_7800 -> ATARI_7800
            NativeCore.PLATFORM_ATARI_XEGS -> ATARI_XEGS
            else -> ATARI_2600
        }
    }
}

enum class SgwSourceKind {
    MAIN_CATALOG,
    TRANSLATION,
}

enum class SgwEntryStatus {
    NOT_INSTALLED,
    INSTALLED,
    UPDATE_AVAILABLE,
}

data class SgwTranslationRelease(
    val id: Int,
    val gameId: Int,
    val version: String,
    val translatorTeam: String,
    val notes: String,
    val fileUrl: String,
    val fileSizeBytes: Long,
    val updatedAt: String,
    val translationType: String? = null,
    val progress: Int? = null,
    val fileName: String? = null,
    val chdSha1: String? = null,
    val md5: String? = null,
    val crc: String? = null,
)

data class SgwGameEntry(
    val id: Int,
    val title: String,
    val normalizedTitle: String,
    val platform: SgwPlatform,
    val version: String,
    val releaseYear: Int?,
    val fileSizeBytes: Long,
    val coverUrl: String?,
    val downloadUrl: String,
    val fallbackDownloadUrl: String?,
    val sourceKind: SgwSourceKind,
    val hasTranslation: Boolean = false,
    val translatorTeam: String? = null,
    val translationReleaseId: Int? = null,
    val isStormTeam: Boolean = false,
    val regions: List<String> = emptyList(),
    val codeName: String? = null,
    val serialId: String? = null,
    val translationVersion: String? = null,
    val translationType: String? = null,
    val translationProgress: Int? = null,
    val translationNotes: String? = null,
    val fallbackDownloadUrls: List<String> = emptyList(),
    val md5: String? = null,
    val crc: String? = null,
    val fileName: String? = null,
    val gameVersion: String? = null,
    val chdSha1: String? = null,
) {
    val entryKey: String
        get() = "${platform.name}_${sourceKind.name}_${id}_${translationReleaseId ?: 0}"
}

data class SgwUpdateCandidate(
    val localRom: RomEntry,
    val localVersion: String?,
    val remoteEntry: SgwGameEntry,
    val updateReason: SgwUpdateReason,
)

enum class SgwUpdateReason {
    NEWER_VERSION,
    RUSSIAN_TRANSLATION_AVAILABLE,
    TRANSLATION_UPDATE,
}

data class SgwCatalogSnapshot(
    val gbGames: List<SgwGameEntry> = emptyList(),
    val gbcGames: List<SgwGameEntry> = emptyList(),
    val gbaGames: List<SgwGameEntry> = emptyList(),
    val pokemonMiniGames: List<SgwGameEntry> = emptyList(),
    val translations: List<SgwGameEntry> = emptyList(),
    val updates: List<SgwUpdateCandidate> = emptyList(),
    val fetchedAtEpochMs: Long = 0L,
    val errorMessage: String? = null,
) {
    val allMainGames: List<SgwGameEntry>
        get() = gbGames + gbcGames + gbaGames + pokemonMiniGames
}

data class SgwDownloadProgress(
    val entryId: Int,
    val title: String,
    val downloadedBytes: Long,
    val totalBytes: Long,
    val statusText: String,
    val isCompleted: Boolean = false,
    val isError: Boolean = false,
)

data class SgwReplaceResult(
    val success: Boolean,
    val newRomUri: Uri? = null,
    val newFileName: String? = null,
    val migratedSavesCount: Int = 0,
    val migratedStatesCount: Int = 0,
    val errorMessage: String? = null,
    val httpStatusCode: Int? = null,
)

@Serializable
data class SgwInstalledMeta(
    val uriString: String = "",
    val gameId: Int = 0,
    val releaseId: Int = 0,
    val platform: SgwPlatform? = null,
    val version: String = "",
    val translationVersion: String? = null,
    val internalBuild: Int = 0,
    val md5: String? = null,
    val crc32: String? = null,
    val chdSha1: String? = null,
    val isRussian: Boolean = false,
    val isTranslated: Boolean = false,
    val isStormTeam: Boolean = false,
    val translatorTeam: String? = null,
    val fileName: String = "",
    val regions: List<String> = emptyList(),
    val installedAtEpochMs: Long = 0L,
)
