# STORM ATARI 1.0.4 - Release Notes

## English (en)
- Block 26 unification and polish (E323-E329): unified STORM GAMES WORLD to the exact 3-dropdown layout matching STORM DREAM (removed inline Translations/Updates pills, full-width platform dropdown), replaced storage permission dialog with dark `StormModalDialog`, added direct `file://` pass-through and 64 KB streaming ROM I/O plus `.part` rename before inspection, scanned `/storage/emulated/0/STORM ATARI/roms` with auto-created directory, wired `bios` `system_dir` via JNI, and vectorized XRGB8888 to ABGR8888 video conversion with AArch64 NEON / SSE2.
- Clean Windows native core ABI rebuild for Block 25 E319 Stereo Panorama DSP (`kDelayBufferSize` 64 -> 512): recompiled all `storm_*_core` translation units with matching struct layout so rewind and audio DSP offsets are 100% aligned.
- Includes all 1.0.3 Block 25 fixes (E318-E322): bounded Update Dialog, aggressive dual-tap Haas Stereo Panorama DSP, first-launch dark storage permission prompt for `/storage/emulated/0/STORM ATARI/`, and Controls-only FF/Rewind speed settings.

## Русский (ru)
- Унификация и полировка блока 26 (E323-E329): каталог STORM GAMES WORLD приведен к единому 3-списковому макету STORM DREAM (убраны лишние кнопки «Переводы» и «Обновления» рядом со списком платформ), диалог доступа к памяти переведен на темный `StormModalDialog`, добавлены прямой запуск `file://` и потоковое чтение ROM буфером 64 КБ с переименованием `.part` до проверки, автосканирование `/storage/emulated/0/STORM ATARI/roms`, передача `bios` `system_dir` через JNI и SIMD-конвертация видео XRGB8888 -> ABGR8888 (AArch64 NEON / SSE2).
- Чистая пересборка ABI нативного ядра Windows для стереопанорамы DSP блока 25 (E319, `kDelayBufferSize` 64 -> 512): все объектные файлы `storm_*_core` пересобраны с единой раскладкой структур для точного совпадения смещений перемотки и аудио DSP.
- Сохранены все исправления 1.0.3 блока 25 (E318-E322): корректная разметка окна обновлений, усиленная двухступенчатая стереопанорама Хааса, темный запрос доступа к `/storage/emulated/0/STORM ATARI/` и перенос скоростей ускорения и перемотки в «Управление и геймпады».

## Español (es)
- Bloque 26 (E323-E329): SGW unificado de 3 desplegables como STORM DREAM, diálogo de almacenamiento `StormModalDialog`, lectura ROM en streaming de 64 KB, escaneo de `/storage/emulated/0/STORM ATARI/roms`, `system_dir` de `bios` por JNI y conversión de video SIMD NEON/SSE2.
- Recompilación limpia de ABI del núcleo nativo de Windows para el DSP de panorama estéreo E319 (`kDelayBufferSize` 64 -> 512), incluyendo todas las correcciones de 1.0.3 (E318-E322).

## Français (fr)
- Bloc 26 (E323-E329): SGW unifié à 3 menus comme STORM DREAM, fenêtre de stockage `StormModalDialog`, lecture ROM en flux 64 Ko, scan de `/storage/emulated/0/STORM ATARI/roms`, `system_dir` `bios` via JNI et conversion vidéo SIMD NEON/SSE2.
- Reconstruction ABI propre du noyau natif Windows pour le DSP panorama stéréo E319 (`kDelayBufferSize` 64 -> 512), incluant tous les correctifs de 1.0.3 (E318-E322).

## Deutsch (de)
- Block 26 (E323-E329): Einheitliches SGW-Layout mit 3 Dropdowns wie STORM DREAM, `StormModalDialog`-Speicherdialog, 64-KB-Streaming-ROM-I/O, Scan von `/storage/emulated/0/STORM ATARI/roms`, `bios` `system_dir` per JNI und SIMD NEON/SSE2 Videokonvertierung.
- Sauberer Windows-ABI-Neuaufbau des nativen Kerns für den E319 Stereo-Panorama-DSP (`kDelayBufferSize` 64 -> 512), inklusive aller Korrekturen aus 1.0.3 (E318-E322).

## Italiano (it)
- Blocco 26 (E323-E329): SGW unificato a 3 menu come STORM DREAM, dialogo memoria `StormModalDialog`, streaming ROM da 64 KB, scansione di `/storage/emulated/0/STORM ATARI/roms`, `system_dir` `bios` via JNI e conversione video SIMD NEON/SSE2.
- Ricompilazione ABI pulita del core nativo Windows per il DSP panorama stereo E319 (`kDelayBufferSize` 64 -> 512), incluse tutte le correzioni di 1.0.3 (E318-E322).

## Português (pt-BR)
- Bloco 26 (E323-E329): SGW unificado com 3 menus como STORM DREAM, diálogo de armazenamento `StormModalDialog`, streaming ROM de 64 KB, varredura de `/storage/emulated/0/STORM ATARI/roms`, `system_dir` `bios` via JNI e conversão de vídeo SIMD NEON/SSE2.
- Recompilação limpa de ABI do núcleo nativo Windows para o DSP panorama estéreo E319 (`kDelayBufferSize` 64 -> 512), incluindo todas as correções de 1.0.3 (E318-E322).

## Bahasa Indonesia (id)
- Blok 26 (E323-E329): SGW terpadu 3 dropdown seperti STORM DREAM, dialog penyimpanan `StormModalDialog`, streaming ROM 64 KB, pemindaian `/storage/emulated/0/STORM ATARI/roms`, `system_dir` `bios` via JNI, dan konversi video SIMD NEON/SSE2.
- Kompilasi ulang ABI inti Windows secara bersih untuk DSP panorama stereo E319 (`kDelayBufferSize` 64 -> 512), termasuk seluruh perbaikan 1.0.3 (E318-E322).

## 日本語 (ja)
- ブロック 26 (E323-E329): STORM DREAM と同じ 3 ドロップダウン SGW レイアウトに統一、ストレージ権限ダイアログを `StormModalDialog` 化、64 KB ストリーミング ROM 読込、`/storage/emulated/0/STORM ATARI/roms` 自動スキャン、JNI 経由の `bios` `system_dir` 設定、AArch64 NEON / SSE2 SIMD 映像変換を追加。
- E319 ステレオパノラマ DSP (`kDelayBufferSize` 64 -> 512) 向けに Windows ネイティブコア ABI をクリーン再ビルドし、1.0.3 の全修正 (E318-E322) を収録。

## 한국어 (ko)
- 블록 26 (E323-E329): STORM DREAM 과 동일한 3 드롭다운 SGW 레이아웃 통합, `StormModalDialog` 저장소 권한 창 적용, 64 KB 스트리밍 ROM 입출력, `/storage/emulated/0/STORM ATARI/roms` 자동 스캔, JNI `bios` `system_dir` 연결 및 AArch64 NEON / SSE2 SIMD 영상 변환 추가.
- E319 스테레오 파노라마 DSP (`kDelayBufferSize` 64 -> 512) 용 Windows 네이티브 코어 ABI 클린 재빌드 및 1.0.3 전체 수정 사항 (E318-E322) 포함.

## 简体中文 (zh-Hans)
- 模块 26 (E323-E329): 统一 SGW 为与 STORM DREAM 一致的 3 下拉菜单布局，存储权限对话框改用 `StormModalDialog`，加入 64 KB 流式 ROM 读取、`/storage/emulated/0/STORM ATARI/roms` 自动扫描、JNI `bios` `system_dir` 配置及 AArch64 NEON / SSE2 SIMD 视频转换。
- 针对 E319 立体声全景 DSP (`kDelayBufferSize` 64 -> 512) 干净重建 Windows 原生核心 ABI，并包含 1.0.3 的全部修复 (E318-E322)。

## हिन्दी (hi)
- ब्लॉक 26 (E323-E329): SGW को STORM DREAM जैसे 3-ड्रॉपडाउन लेआउट में एकीकृत किया गया, स्टोरेज अनुमति संवाद `StormModalDialog` में बदला गया, 64 KB स्ट्रीमिंग ROM I/O, `/storage/emulated/0/STORM ATARI/roms` स्कैन, JNI `bios` `system_dir` और AArch64 NEON / SSE2 SIMD वीडियो रूपांतरण जोड़ा गया।
- E319 स्टीरियो पैनोरमा DSP (`kDelayBufferSize` 64 -> 512) के लिए Windows नेटिव कोर ABI का क्लीन रीबिल्ड, 1.0.3 के सभी सुधारों (E318-E322) सहित।
