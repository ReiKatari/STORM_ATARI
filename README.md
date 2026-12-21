<p align="center"><img src="logo.png" width="220" alt="STORM ATARI Logo" /></p>
<h1 align="center">STORM ATARI</h1>
<img src="https://img.shields.io/badge/Платформы-Android%20%7C%20Windows%20x64-0ea5e9" alt="Платформы" />
<img src="https://img.shields.io/badge/Ядро-STORM%20CORE%20(Stella%20%7C%20Atari800%20%7C%20ProSystem)-7c3aed" alt="Ядро" />
<img src="https://img.shields.io/badge/Android-Kotlin%20%7C%20Jetpack%20Compose%20%7C%20NDK%2028-16a34a" alt="Android" />
<img src="https://img.shields.io/badge/Desktop-.NET%2010%20%7C%20Avalonia%20UI%20%7C%20SkiaSharp-2563eb" alt="Desktop" />
<img src="https://img.shields.io/badge/Графика-Vulkan%201.1%20%7C%20OpenGL%20ES%203.2%20%7C%20librashader-ea580c" alt="Графика" />
<img src="https://img.shields.io/badge/Лицензия-MPL--2.0%20%2F%20GPL--2.0-475569" alt="Лицензия" />

> Кроссплатформенный бесплатный эмулятор Atari 2600, Coleco Gemini, Atari 5200, Atari 7800 и Atari XEGS для Android и Windows x64. Построен на едином хосте STORM CORE с изолированными ядрами Stella, Atari800 и ProSystem, ускорителем STORM COMPILER, Vulkan 1.1 / librashader, встроенными чистыми OS ROM Altirra и аутентичными 3D-скинами.

**Версия:** `1.0.3` | **GitHub:** [ReiKatari/STORM_ATARI](https://github.com/ReiKatari/STORM_ATARI) | **Релизы:** [STORM ATARI 1.0.3](https://github.com/ReiKatari/STORM_ATARI/releases/tag/1.0.3) | **STORM GAMES WORLD:** [Страница проекта](https://stormgamesworld.ru/programs?repo=STORM_ATARI) | **Конфиденциальность:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) | **Лицензии:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)

---

## О проекте

**STORM ATARI** - это 100% бесплатный эмулятор с открытым исходным кодом (`MPL-2.0`; интегрированные ядра Stella, Atari800 и ProSystem под `GPL-2.0`, без рекламы, подписок и телеметрии) для классического семейства консолей и компьютеров **Atari 2600**, **Coleco Gemini**, **Atari 5200 SuperSystem**, **Atari 7800 ProSystem** и **Atari XEGS** на **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**.

Проект оформлен в едином визуальном стиле экосистемы **STORM** (**Watermelon** на Android и **AuroraFluid** на Windows по стандарту **STORM DS**), открывается мгновенно в полноэкранном режиме, поддерживает 12 языков и хранит все пользовательские данные на Android в единой папке `/storage/emulated/0/STORM ATARI/` (правило E317).

---

## Технологический стек

- **Нативное ядро**: C/C++17, STORM CORE (`storm_atari_core`), изолированные библиотеки `storm_atari_stella` (Stella), `storm_atari_atari800` (Atari800 + Altirra OS/BASIC/5200), `storm_atari_prosystem` (ProSystem + BupBoop / CoreTone)
- **Оптимизация и SIMD**: STORM COMPILER (выравнивание по 64-байтным кэш-линиям), неблокирующие счётчики `FastMemCache`, CPUID, AVX2, SSE2, ARM64 NEON
- **Android**: Kotlin, Jetpack Compose, Material 3, Android NDK 28, CMake, Ninja, Coil
- **Windows x64**: C#, .NET 10, Avalonia UI, SkiaSharp, MSVC Release, XInput
- **Графика и шейдеры**: Vulkan 1.1, OpenGL ES 3.2, librashader (`.slang` / `.slangp` / `.glsl` / `.glslp`), libadrenotools, калибровочные ТВ-таблицы
- **Звук и сохранения**: Google Oboe (задержка 6/12 мс), двухступенчатая стереопанорама с кэшем фильтров, переиспользование буфера `rewind_scratch`
- **Экосистема и сервисы**: RetroAchievements (`rcheevos`), сетевой / локальный мультиплеер, Libretro Thumbnails, GitHub / STORM GAMES WORLD Updater

---

## Поддерживаемые платформы и форматы

### Поддерживаемые системы (5 платформ)

| # | Платформа | Ядро | Форматы образов | BIOS и особенности |
| --- | --- | --- | --- | --- |
| 1 | **Atari 2600** | Stella (`storm_atari_stella`) | `.a26`, `.bin`, `.rom`, `.zip`, `.7z` | BIOS не нужен; переключатели `RESET`, `SELECT`, `COLOR/BW`, `DIFF A/B`, NTSC/PAL |
| 2 | **Coleco Gemini** | Stella (`storm_atari_stella`) | `.a26`, `.bin`, `.rom`, `.zip`, `.7z` | BIOS не нужен; полная совместимость с 2600 и двойной стик |
| 3 | **Atari 5200** | Atari800 (`storm_atari_atari800`) | `.a52`, `.bin`, `.rom`, `.zip`, `.7z` | Встроенный Altirra 5200 OS ROM; сворачиваемая 12-кнопочная клавиатура |
| 4 | **Atari 7800** | ProSystem (`storm_atari_prosystem`) | `.a78`, `.bin`, `.zip`, `.7z` | Контроллер ProLine (2 огня), поддержка POKEY и заголовков A78 |
| 5 | **Atari XEGS** | Atari800 (`storm_atari_atari800`) | `.xex`, `.atr`, `.car`, `.rom`, `.bin`, `.zip`, `.7z` | Встроенные Altirra OS/BASIC ROM; переключатель экранной клавиатуры и POKEY |

### Пакеты релизов

| Артефакт | Платформа | Назначение |
| --- | --- | --- |
| `STORM_ATARI_1.0.3.apk` | Android 8.0+ (`arm64-v8a`, `armeabi-v7a`, `x86_64`) | Подписанная универсальная сборка с изолированными ядрами Stella/Atari800/ProSystem, Google Oboe и librashader |
| `STORM_ATARI_1.0.3_Windows.zip` | Windows 10/11 (x64) | Портативная версия с `STORM ATARI.exe`, `storm_atari_core.dll` и 3 под-ядрами |
| `STORM_ATARI_1.0.3_Setup.exe` | Windows 10/11 (x64) | Подписанный установщик STORM INSTALLER (Standard / Portable, 11 языков) |

---

## Ключевые возможности

- **Изолированные нативные ядра внутри единого хоста STORM CORE**: `storm_atari_stella`, `storm_atari_atari800` и `storm_atari_prosystem` собираются отдельными `.so` / `.dll` без конфликтов символов и динамически загружаются через `dlopen` / `LoadLibrary`, обеспечивая чистый старт благодаря встроенным образам **Altirra OS / BASIC / 5200 OS**.
- **STORM COMPILER и быстрая перемотка**: 64-байтное выравнивание структур, неблокирующие счётчики `FastMemCache`, SIMD-ускорение (`AVX2` / `SSE2` / `ARM64 NEON`) с побитовым тестом паритета и переиспользование буфера `rewind_scratch`.
- **Графика, Vulkan, шейдеры и драйверы**: Vulkan 1.1, OpenGL ES 3.2, `librashader` (`.slang` / `.slangp` / `.glsl` / `.glslp`), калибровочные ТВ-таблицы и поддержка пользовательских драйверов Qualcomm Adreno через `libadrenotools` (`.so` изолированы в `filesDir/vulkan_drivers`).
- **Уникальные 3D-скины, безелы и аутентичные оверлеи**: по 5 уникальных 3D-скинов и по 5 безелей (портрет и ландшафт) для каждой платформы, переключатели 2600 / Gemini / 7800 (`SW +`), сворачиваемая 12-кнопочная клавиатура Atari 5200 (`KEYPAD +`), переключатель клавиатуры XEGS (`KBD +`) и вёрстка без перекрытий от `360x640` до `1024x768`.
- **Быстрые сохранения (Quick Save/Load) и звук**: слоты сохранений и быстрое сохранение/загрузка (`F5` / `F8`), низколатентный аудиовывод Google Oboe (6/12 мс) и двухступенчатая стереопанорама (1-12) с плотным моно-басом.
- **Единая папка данных `/storage/emulated/0/STORM ATARI/` (E317)**: автоматическое создание 13 стандартных подпапок (`bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache`) и безопасная односторонняя миграция сохранений, BIOS, шейдеров, рамок, обложек и скриншотов.
- **RetroAchievements, мультиплеер, STORM GAMES WORLD и 12 языков**: живой рантайм **rcheevos** (Softcore / Hardcore 2x, таблицы лидеров, Rich Presence), сетевой/локальный мультиплеер, единый каталог игр и автообновление на 12 языках.

---

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)

1. Запустите **STORM ATARI** и укажите папку с ROM в **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** (на Android игры также автоматически подхватываются из `/storage/emulated/0/STORM ATARI/roms/`).
2. Для **Atari 5200** нажмите `KEYPAD +` для раскрытия 12-кнопочной клавиатуры; для **Atari XEGS** используйте `KBD +`, а для **Atari 2600 / Coleco Gemini / Atari 7800** - панель переключателей `SW +`.
3. В разделе **«Настройки -> Управление, экраны и 3D-скины»** выберите индивидуальный 3D-скин, безель, тему кнопок и шейдер RetroArch для каждой платформы.
4. Для достижений войдите в **RetroAchievements** в настройках, а для загрузки игр и обновлений откройте вкладку **STORM GAMES WORLD**.

### Горячие клавиши (Windows)

- **Управление**: Стрелки / `WASD` (джойстик), `Z` / `J` (`FIRE 2`), `X` / `K` (`FIRE`), `Enter` (`START`), `Backspace` (`SELECT`), полная поддержка геймпадов **XInput**
- **`Ctrl+K`** - Быстрый поиск и запуск игры
- **`Esc`** - Открыть / закрыть меню паузы
- **`F5` / `F8`** - Быстрое сохранение / Быстрая загрузка
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F11`** - Полноэкранный режим
- **`F12`** - Сохранить скриншот в PNG

---

## Сборка из исходного кода

### Требования

- **Android**: JDK 21, Android SDK Platform 36 (`compileSdk = 36`, `minSdk = 26`), Android NDK `28.0.13004108`, CMake `3.22.1+`, Ninja.
- **Windows x64**: Visual Studio 2022 / Insiders (MSVC), Windows SDK 10.0, CMake, Ninja, `.NET 10 SDK`.

### Команды сборки

```bash
git clone https://github.com/ReiKatari/STORM_ATARI.git
cd STORM_ATARI

# 1. Нативное ядро и изолированные библиотеки (Windows x64, низконагруженная сборка)
cmake -S core -B core/build_win -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build core/build_win --parallel 4
./core/build_win/core_smoke_test.exe

# 2. Клиент Windows x64 (.NET 10 + Avalonia UI)
dotnet publish windows/src/StormAtari.Desktop/StormAtari.Desktop.csproj -c Release -r win-x64 --self-contained true -m:2 /nr:false

# 3. Релизная сборка Android APK (низконагруженная сборка)
./gradlew :app:assembleRelease --max-workers=2 -Dorg.gradle.priority=low
```

Готовые артефакты релиза сохраняются в папку `releases/` (`STORM_ATARI_1.0.3.apk`, `STORM_ATARI_1.0.3_Windows.zip`, `STORM_ATARI_1.0.3_Setup.exe`).

---

## Благодарности и открытые проекты (Credits)

Проект **STORM ATARI** создан благодаря ценному вкладу тестировщиков и выдающейся работе авторов открытых проектов:

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и производительности.
- **[Stella (`stella-libretro`)](https://github.com/libretro/stella-libretro)** (**Bradford W. Mott**, **Stephen Anthony**, команда Stella и участники libretro) - ядро эмуляции **Atari 2600** и **Coleco Gemini** (`GPL-2.0`).
- **[Atari800 (`libretro-atari800`)](https://github.com/libretro/libretro-atari800)** (**David Firth**, **Piotr Fusik**, команда Atari800 и участники libretro) - ядро эмуляции **Atari 5200** и **Atari XEGS** (`GPL-2.0`), включая встроенные чистые OS ROM **Altirra** (**Avery Lee**).
- **[ProSystem (`prosystem-libretro`)](https://github.com/libretro/prosystem-libretro)** (**Greg Stanton** и участники libretro, аудиоподсистема **BupBoop / CoreTone**) - ядро эмуляции **Atari 7800 ProSystem** (`GPL-2.0`).
- **[RetroAchievements / rcheevos](https://github.com/RetroAchievements/rcheevos)** (**Jamiras** и сообщество RetroAchievements) - официальная C-библиотека хеширования ROM, живого исполнения достижений, таблиц лидеров, Rich Presence и проверки режима **Hardcore** (`MIT`).
- **[librashader](https://github.com/SnowflakePowered/librashader)** (**Ronny Chan / SnowflakePowered**) - кросс-API движок шейдеров RetroArch `.slangp` для OpenGL ES 3 и Vulkan (`MPL-2.0` / `GPL-3.0`).
- **[Google Oboe](https://github.com/google/oboe)** - библиотека низколатентного вывода аудио AAudio / OpenSL ES для Android (`Apache-2.0`).
- **[libadrenotools](https://github.com/bylaws/libadrenotools)** (**Bylaws**) - загрузчик пользовательских драйверов Vulkan для Qualcomm Adreno (`BSD-2-Clause`).
- **[WatermelonDS](https://github.com/SapphireRhodonite/WatermelonDS)** (**SapphireRhodonite**) - референс визуальной дизайн-системы, структуры настроек, меню паузы, процедурных 3D-скинов и двойного зеркала обновлений.
- **[Avalonia UI](https://avaloniaui.net/)**, **[SkiaSharp](https://github.com/mono/SkiaSharp)**, **Jetpack Compose**, **Coil** и **[Libretro Thumbnails](https://github.com/libretro-thumbnails)** - UI-фреймворки, 2D/3D-рендеринг и база обложек игр.

---

## Лицензия, конфиденциальность и информация о бесплатности

- **Полная бесплатность:** **STORM ATARI** полностью бесплатен и распространяется с открытым исходным кодом (**MPL-2.0**; интегрированные ядра Stella, Atari800 и ProSystem лицензированы под **GPL-2.0**) - без рекламы, без встроенных покупок, без подписок и без телеметрии.
- **Лицензия проекта:** [LICENSE](LICENSE).
- **Политика конфиденциальности:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) (ноль телеметрии; сохраняются только локальные файлы пользователя и токен RetroAchievements при явном входе).
- **Лицензии сторонних компонентов:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) (полный перечень зафиксированных коммитов, лицензий и исходных репозиториев всех компонентов).
- **Официальная страница:** [stormgamesworld.ru](https://stormgamesworld.ru/programs?repo=STORM_ATARI).
