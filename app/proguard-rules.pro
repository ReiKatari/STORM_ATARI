-keepattributes SourceFile,LineNumberTable
-keepattributes *Annotation*,Signature,InnerClasses,EnclosingMethod
-keepclassmembers enum * { *; }

# Keep JNI bridge and native DTOs intact
-keep class ru.stormgames.atari.NativeCore { *; }
-keep class ru.stormgames.atari.RomInfo { *; }
-keep class ru.stormgames.atari.** { *; }

# Keep app models, preferences, RetroAchievements, and Dual-Mirror Updater DTOs
-keep class com.stormatari.emulator.model.** { *; }
-keep class com.stormatari.emulator.data.** { *; }
-keep class com.stormatari.emulator.update.** { *; }
-keep class com.stormatari.emulator.vulkandriver.** { *; }
-keep class com.stormatari.emulator.sgw.** { *; }

# Keep Parcelables & standard JSON/Coil integrations
-keepclassmembers class * implements android.os.Parcelable {
    public static final ** CREATOR;
}
-keep class org.json.** { *; }
-keep class coil.** { *; }
-keep class * implements coil.fetch.Fetcher { *; }
-keep class * implements coil.fetch.Fetcher$Factory { *; }
