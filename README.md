<p align="center">
  <img src="logo.png" width="220" alt="STORM ATARI Logo" />
</p>

<h1 align="center">STORM ATARI</h1>

<p align="center">
  <strong>Кроссплатформенный эмулятор Atari 2600, Coleco Gemini, Atari 5200, Atari 7800 и Atari XEGS для Android и Windows x64 (единое оптимизированное ядро STORM CORE + STORM COMPILER + Vulkan 1.1 + RetroArch librashader + по 5 уникальных 3D-скинов и безелов на платформу + аутентичные оверлеи, клавиатура Atari 5200 и переключатель клавиатуры XEGS + RetroAchievements + интерфейс STORM DS Watermelon / AuroraFluid)</strong><br />
  Версия <code>1.0.2</code> | Платформы: <code>Android (arm64-v8a, armeabi-v7a, x86_64)</code> и <code>Windows x64</code>
</p>

<p align="center">
  <a href="https://github.com/ReiKatari/STORM_ATARI">GitHub Repository</a> -
  <a href="https://github.com/ReiKatari/STORM_ATARI/releases/tag/1.0.2">Релиз STORM ATARI 1.0.2</a> -
  <a href="https://stormgamesworld.ru/programs?repo=STORM_ATARI">Страница на STORM GAMES WORLD</a> -
  <a href="PRIVACY_POLICY.md">Политика конфиденциальности (Privacy Policy)</a> -
  <a href="THIRD_PARTY_LICENSES.md">Лицензии и компоненты (Third-Party Licenses)</a>
</p>

---

## О проекте

**STORM ATARI** - это современный 100% бесплатный эмулятор с открытым исходным кодом (MPL-2.0, без рекламы, без платных подписок и без телеметрии) для классического семейства игровых систем **Atari 2600**, **Coleco Gemini**, **Atari 5200 SuperSystem**, **Atari 7800 ProSystem** и **Atari XEGS** для **Android 8.0+ (API 26+)** и **Windows 10/11 (x64)**.

Проект выполнен в фирменном визуальном стиле экосистемы **STORM** (единая дизайн-система **Watermelon** на Android и **AuroraFluid** на Windows по стандарту **STORM DS**), открывается мгновенно в полноэкранном режиме без системных панелей и работает на едином оптимизированном хосте **STORM CORE** с ускорителем **STORM COMPILER** и изолированными нативными ядрами **Stella** (Atari 2600 / Coleco Gemini), **Atari800** (Atari 5200 / Atari XEGS со встроенными чистыми OS ROM Altirra) и **ProSystem** (Atari 7800).

---

## Поддерживаемые платформы и форматы

| # | Платформа | Ядро | Форматы образов | Особенности |
| --- | --- | --- | --- | --- |
| 1 | **Atari 2600** | **Stella** (`storm_atari_stella`) | `.a26`, `.bin`, `.rom`, `.zip`, `.7z` | Переключатели `RESET` / `SELECT` / `COLOR/BW` / `DIFF A` / `DIFF B`, NTSC/PAL |
| 2 | **Coleco Gemini** | **Stella** (`storm_atari_stella`) | `.a26`, `.bin`, `.rom`, `.zip`, `.7z` | Полная совместимость с библиотекой 2600 и аутентичным двойным стиком |
| 3 | **Atari 5200** | **Atari800** (`storm_atari_atari800`) | `.a52`, `.bin`, `.rom`, `.zip`, `.7z` | Встроенный Altirra 5200 OS ROM, два огня и сворачиваемая 12-кнопочная клавиатура |
| 4 | **Atari 7800** | **ProSystem** (`storm_atari_prosystem`) | `.a78`, `.bin`, `.zip`, `.7z` | Контроллер ProLine с двумя кнопками огня, поддержка POKEY и заголовков A78 |
| 5 | **Atari XEGS** | **Atari800** (`storm_atari_atari800`) | `.xex`, `.atr`, `.car`, `.rom`, `.bin`, `.zip`, `.7z` | Встроенные Altirra OS/BASIC ROM, переключатель экранной клавиатуры и POKEY |

---

## Что нового в версии 1.0.2

- **Единая папка данных `/storage/emulated/0/STORM ATARI/` (правило E317)**: автоматическое создание стандартных подпапок (`bios`, `saves`, `states`, `cheats`, `covers`, `screenshots`, `shaders`, `bezels`, `roms`, `logs`, `settings`, `drivers`, `cache`) и безопасная односторонняя миграция сохранений, BIOS, шейдеров, рамок, обложек и скриншотов (с сохранением Vulkan-драйверов внутри `filesDir/vulkan_drivers`).

### Ранее в 1.0.1

- **Уникальная фирменная иконка STORM ATARI без границ**: новая неоновая иконка в едином стиле семейства STORM для Android (Adaptive Icon, legacy/round, логотип) и Windows x64 (`AppIcon.ico`, `icon_512.png`, `logo.png`).
- **Полный русский README и раздел благодарностей**: подробное руководство, список поддерживаемых платформ и форматов, горячие клавиши, команды сборки и полные кредиты всем авторам открытых компонентов.
- **Все улучшения качества блока 24 (316 правил)**: единые тёмные диалоги, ноль горизонтальной прокрутки в списках настроек, сворачиваемая клавиатура Atari 5200 и переключатель XEGS, выровненный по кэш-линиям `STORM COMPILER`, переиспользование буфера перемотки и кэшированные коэффициенты двухступенчатой стереопанорамы.

---

## Ключевые особенности и архитектура

- **Изолированные нативные ядра внутри единого хоста STORM CORE**: `storm_atari_stella`, `storm_atari_atari800` и `storm_atari_prosystem` собираются как отдельные разделяемые библиотеки (`.so` / `.dll`) без конфликтов символов и динамически загружаются через `dlopen` / `LoadLibrary` единым ядром `storm_atari_core`.
- **Чистый старт без ручной настройки BIOS**: встроенные чистые образы **Altirra OS / BASIC / 5200 OS** позволяют запускать игры Atari 5200 и Atari XEGS сразу после установки (с поддержкой пользовательских файлов в папке `BIOS/`).
- **STORM COMPILER и быстрая перемотка**: выравнивание структур по 64-байтным кэш-линиям, неблокирующие счётчики `FastMemCache`, SIMD-ускорение (`AVX2` / `SSE2` / `ARM64 NEON`) с побитовым тестом паритета против скалярного кода и переиспользование буфера `rewind_scratch`.
- **Звук с минимальной задержкой (6/12 мс) и стереопанорама (1-12)**: вывод через **Google Oboe** (Android) и нативный аудиоконвейер Windows, двухступенчатая стереопанорама с сохранением плотного моно-баса и кэшированием коэффициентов фильтров.
- **Графика, шейдеры и ТВ-калибровка**: **Vulkan 1.1**, **OpenGL ES 3.2**, **librashader** (`.slang` / `.slangp` / `.glsl` / `.glslp`), калибровочные ТВ-таблицы, по 5 уникальных **3D-скинов** и по 5 уникальных **безелей** (портрет и ландшафт) для каждой из 5 платформ.
- **Аутентичные оверлеи и управление**: переключатели консоли 2600/Gemini/7800, сворачиваемая 12-кнопочная клавиатура Atari 5200, переключатель клавиатуры XEGS, отсутствие перекрытий на узких экранах (`360x640` - `1024x768`), поддержка геймпадов **XInput** и клавиатуры на Windows.
- **RetroAchievements, мультиплеер и STORM GAMES WORLD**: живой рантайм **rcheevos** с режимами **Softcore** и **Hardcore 2x**, сетевой/локальный мультиплеер, встроенный каталог **STORM GAMES WORLD** и автообновление на **12 языках**.

---

## Инструкция по использованию и горячие клавиши

### Быстрый старт (Android и Windows)
1. Запустите **STORM ATARI** и добавьте папку с ROM в **«Настройки -> Библиотека, обложки и бейджи -> Папки с ROM»** (или откройте отдельный файл `.a26`, `.a52`, `.a78`, `.xex`, `.atr`, `.car`, `.bin`, `.zip`, `.7z`).
2. Для **Atari 5200** используйте кнопку `KEYPAD +` в игровом оверлее, чтобы раскрыть 12-кнопочную цифровую клавиатуру; для **Atari XEGS** доступна кнопка `KBD +`, а для **Atari 2600 / Coleco Gemini / Atari 7800** - панель переключателей `SW +`.
3. В разделе **«Настройки -> Управление, экраны и 3D-скины»** выберите индивидуальный 3D-скин, безель, тему кнопок и шейдер RetroArch для каждой платформы.
4. Для достижений войдите в **RetroAchievements** в соответствующем разделе настроек.
5. Для загрузки игр, переводов и обновлений откройте вкладку **STORM GAMES WORLD**.

### Горячие клавиши (Windows)
- **Управление**: Стрелки / `WASD` (джойстик), `Z` / `J` (`FIRE 2`), `X` / `K` (`FIRE`), `Enter` (`START`), `Backspace` (`SELECT`), полная поддержка геймпадов **XInput**.
- **`Ctrl+K`** - Быстрый поиск и запуск игры
- **`Esc`** - Открыть / закрыть меню паузы
- **`F5` / `F8`** - Быстрое сохранение / Быстрая загрузка
- **`Space`** - Ускорение эмуляции (Fast-Forward)
- **`R`** - Перемотка времени назад (Rewind)
- **`F11`** - Полноэкранный режим
- **`F12`** - Сохранить скриншот в PNG

---

## Сборка из исходного кода

### Требования (Android)
- **JDK**: 21
- **Android SDK**: Platform 36 (`compileSdk = 36`, `minSdk = 26`)
- **Android NDK**: `28.0.13004108`
- **CMake**: `3.22.1+` + **Ninja**

### Требования (Windows x64)
- **Visual Studio 2022 / Insiders (MSVC)** + **CMake** + **Ninja** + **Windows SDK 10.0**
- **.NET 10 SDK** (`10.0+`)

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

Готовые артефакты релиза сохраняются в папку `releases/`:
- `releases/STORM_ATARI_1.0.1.apk`
- `releases/STORM_ATARI_1.0.1_Windows.zip`
- `releases/STORM_ATARI_1.0.1_Setup.exe`

---

## Благодарности и открытые проекты (Credits)

Проект **STORM ATARI** создан благодаря ценному вкладу тестировщиков и выдающейся работе авторов открытых проектов:

- **[master1274 (4PDA)](https://4pda.to/forum/index.php?showuser=5042804)** - особая благодарность за тестирование, подробные отчёты об ошибках и предложения по улучшению интерфейса и производительности экосистемы STORM.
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

## Лицензия, конфиденциальность и раскрытие монетизации

- **Монетизация:** STORM ATARI полностью бесплатен и распространяется с открытым исходным кодом (**MPL-2.0**; интегрированные ядра Stella, Atari800 и ProSystem лицензированы под **GPL-2.0**) без платных версий, встроенных покупок, подписок, рекламы и телеметрии.
- **Политика конфиденциальности:** [PRIVACY_POLICY.md](PRIVACY_POLICY.md) (ноль телеметрии, хранение только локальных файлов и токена RA при явном входе).
- **Сторонние лицензии:** [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) (полный перечень зафиксированных коммитов, лицензий и исходных репозиториев всех компонентов).
