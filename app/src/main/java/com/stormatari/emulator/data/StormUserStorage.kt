package com.stormatari.emulator.data

import android.Manifest
import android.content.Context
import android.content.pm.PackageManager
import android.os.Build
import android.os.Environment
import androidx.core.content.ContextCompat
import java.io.File
import java.util.concurrent.atomic.AtomicBoolean
import kotlinx.coroutines.CoroutineScope
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.SupervisorJob
import kotlinx.coroutines.launch

/**
 * Unified user-facing storage root at /storage/emulated/0/STORM ATARI/ (Rule E317).
 * Falls back transparently to context.getExternalFilesDir(null) ?: context.filesDir
 * when all-files access is unavailable or not writable.
 * Vulkan driver .so extraction intentionally stays inside context.filesDir/vulkan_drivers
 * because /storage/emulated/0 is mounted noexec.
 */
object StormUserStorage {
    const val ROOT_FOLDER_NAME = "STORM ATARI"

    val STANDARD_SUBDIRS = listOf(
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

    private const val DEBOUNCE_MS = 15_000L
    private const val ROOT_CACHE_MS = 10_000L

    private val ioScope = CoroutineScope(SupervisorJob() + Dispatchers.IO)
    private val migrationRunning = AtomicBoolean(false)

    @Volatile
    private var lastMigrationMs: Long = 0L

    @Volatile
    private var cachedRoot: File? = null

    @Volatile
    private var cachedRootPerm: Boolean = false

    @Volatile
    private var cachedRootCheckedMs: Long = 0L

    fun hasStoragePermission(context: Context): Boolean {
        return if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            runCatching { Environment.isExternalStorageManager() }.getOrDefault(false)
        } else {
            ContextCompat.checkSelfPermission(
                context,
                Manifest.permission.WRITE_EXTERNAL_STORAGE,
            ) == PackageManager.PERMISSION_GRANTED
        }
    }

    fun isDirectoryWritable(dir: File): Boolean {
        return runCatching {
            if (!dir.exists() && !dir.mkdirs()) return@runCatching false
            if (!dir.isDirectory) return@runCatching false
            val probe = File(dir, ".storm_write_probe_${System.nanoTime()}")
            val created = probe.createNewFile()
            if (created) probe.delete()
            created
        }.getOrDefault(false)
    }

    fun resolveRootDir(context: Context, forceProbe: Boolean = false): File {
        val permitted = hasStoragePermission(context)
        val now = System.currentTimeMillis()
        val cached = cachedRoot
        if (!forceProbe && cached != null && cachedRootPerm == permitted && (now - cachedRootCheckedMs) < ROOT_CACHE_MS) {
            return cached
        }
        val resolved = if (permitted) {
            val publicRoot = File(Environment.getExternalStorageDirectory(), ROOT_FOLDER_NAME)
            if (isDirectoryWritable(publicRoot)) {
                publicRoot
            } else {
                fallbackRootDir(context)
            }
        } else {
            fallbackRootDir(context)
        }
        cachedRoot = resolved
        cachedRootPerm = permitted
        cachedRootCheckedMs = now
        return resolved
    }

    fun resolveSubdir(context: Context, subdir: String): File =
        File(resolveRootDir(context), subdir).apply { runCatching { mkdirs() } }

    fun peekSubdir(context: Context, subdir: String): File =
        File(resolveRootDir(context), subdir)

    fun ensureSubdirs(root: File) {
        runCatching { root.mkdirs() }
        for (sub in STANDARD_SUBDIRS) {
            runCatching { File(root, sub).mkdirs() }
        }
    }

    fun ensureAndMigrateAsync(context: Context, force: Boolean = false) {
        val now = System.currentTimeMillis()
        if (!force && (now - lastMigrationMs) < DEBOUNCE_MS) return
        if (!migrationRunning.compareAndSet(false, true)) return
        val appCtx = context.applicationContext
        ioScope.launch {
            try {
                ensureAndMigrateBlocking(appCtx, forceProbe = force)
            } finally {
                lastMigrationMs = System.currentTimeMillis()
                migrationRunning.set(false)
            }
        }
    }

    fun ensureAndMigrateBlocking(context: Context, forceProbe: Boolean = false): File {
        val root = resolveRootDir(context, forceProbe = forceProbe)
        ensureSubdirs(root)
        val sourceBases = listOfNotNull(
            context.getExternalFilesDir(null),
            context.filesDir,
        ).distinctBy { safeCanonical(it) }

        val subdirMappings = listOf(
            "saves" to "saves",
            "states" to "states",
            "bios" to "bios",
            "shaders" to "shaders",
            "custom_shaders" to "shaders/custom",
            "bezels" to "bezels",
            "custom_bezels" to "bezels",
            "custom_covers" to "covers/custom",
            "screenshots" to "screenshots",
        )
        for (base in sourceBases) {
            for ((srcName, dstRel) in subdirMappings) {
                copyDirIfMissingOrNewer(File(base, srcName), File(root, dstRel))
            }
        }

        val legacyPics = runCatching {
            context.getExternalFilesDir(Environment.DIRECTORY_PICTURES)?.let { File(it, "STORM_ATARI") }
        }.getOrNull()
        if (legacyPics != null && legacyPics.isDirectory) {
            copyDirIfMissingOrNewer(legacyPics, File(root, "screenshots"))
        }

        return root
    }

    private fun fallbackRootDir(context: Context): File =
        (context.getExternalFilesDir(null) ?: context.filesDir).apply { runCatching { mkdirs() } }

    private fun safeCanonical(file: File): String =
        runCatching { file.canonicalPath }.getOrDefault(file.absolutePath)

    private fun copyDirIfMissingOrNewer(src: File, dst: File) {
        if (!src.isDirectory) return
        if (safeCanonical(src) == safeCanonical(dst)) return
        val children = src.listFiles() ?: return
        for (entry in children) {
            if (entry.name.startsWith(".storm_write_probe_")) continue
            if (entry.name == "vulkan_drivers") continue
            val target = File(dst, entry.name)
            if (entry.isDirectory) {
                copyDirIfMissingOrNewer(entry, target)
            } else if (entry.isFile) {
                if (!target.exists() || entry.lastModified() > target.lastModified() || target.length() == 0L) {
                    runCatching {
                        target.parentFile?.mkdirs()
                        entry.copyTo(target, overwrite = true)
                        target.setLastModified(entry.lastModified())
                    }
                }
            }
        }
    }
}
