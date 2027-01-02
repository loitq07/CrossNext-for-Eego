# CrossNext changes

## EEGO Reader A4 v2.2.19 (Beta) — 2027-01-02

- Add a Kobo-style bottom progress slider and navigation toolbar in EPUB and XTC readers (`ReaderProgressToolbar`, `ReaderToolbarUi`, `EpubReaderActivity`, `XtcReaderActivity`) with live scrub preview, `|<` / `>|` chapter jumps, starting-position marker dot, and one-tap **Back to page / percent** return.
- Make Quick Settings brightness and warmth sliders single-row icon + slider controls (`QuickSettingsScreen`).

See [EEGO v2.2.19 release notes](docs/releases/CrossNext-Eego-v2.2.19.md).

## EEGO Reader A4 v2.2.18 (Beta) — 2026-12-31

- Fix highlight edit handle dragging (`ClipSelectionActivity`, `SelectionGeometry`) and drop the **Done** button from the post-highlight popup (`EpubReaderActivity`; tapping outside dismisses it).
- Restore left/right side-edge vertical drag for frontlight brightness and warmth on EEGO A4 (`EdgeLightGesture`, `MappedInputManager`, `main.cpp`, default Left=Brightness, Right=Warmth).
- Show a 2-second `"Touch unlocked"` / `"Đã thoát chặn cảm ứng"` toast when exiting No Touch mode (`ActivityManager`, `main.cpp`, `SettingsActivity`, `FrontlightPanelActivity`).

See [EEGO v2.2.18 release notes](docs/releases/CrossNext-Eego-v2.2.18.md).

## EEGO Reader A4 v2.2.17 — 2026-12-27

- Public release combining `v2.2.11`, `v2.2.13`, and `v2.2.15` beta features with USB-C Audio Host (UAC 1.0/2.0), UC8279C LUT/AA fixes, and ADC charge-voltage compensation on top of `v2.2.10`.
- Port `EspIdfUsbHost` + `UsbHostUac` for wired USB-C DAC TTS output alongside Bluetooth LE Audio (`AudioOutput`, `TtsUsbOutput`, `EspeakTts`, `ReaderTts`) and wrap `espeak_free` to skip flash-mapped `.rodata` tables.
- Fix UC8279C 4-level grayscale LUT (`Uc8279cA4Luts.h`) and dual-plane PSRAM AA staging, reduce ghosting (8 list / 6 Home / 10 reader pages), add 20/22/24 pt fonts, and wait 1.5 s idle before lowering CPU clock.
- Include Plato-style auto-save highlights, ADC battery stabilization + charge compensation + deep-sleep persistence, and web File Transfer checkboxes.

See [EEGO v2.2.17 release notes](docs/releases/CrossNext-Eego-v2.2.17.md).

## EEGO Reader A4 v2.2.15 (Beta) — 2026-12-25

- Build both anti-aliasing gray planes in PSRAM when internal RAM is short, keeping page turns overlapped with the panel refresh.
- Reduce ghosting: clean refresh every 8 list paints and 6 Home paints, and every 10 pages while reading on new installs.
- Prefetch the next page sooner and wait 1.5 s idle before lowering the CPU clock.
- Add 20, 22 and 24 pt reader font sizes for vector fonts and microSD bitmap fonts that include them.
- Restore file and folder checkboxes on the web File Transfer page.

See [EEGO v2.2.15 release notes](docs/releases/CrossNext-Eego-v2.2.15.md).

## EEGO Reader A4 v2.2.13 (Beta) — 2026-12-22

- Add Plato-style hold-drag-lift auto-save highlights in the EPUB reader (`ClipSelectionActivity`, `EpubReaderActivity`, `MappedInputManager`, `ClippingsManager`): dragging across 2+ words saves the highlight immediately to the book and `/My Clippings.txt` with a **Clipping Saved** popup (**Delete**, **Edit**, **Done**), while holding on a single word preserves **Translate / Define**.
- Includes all ADC battery stability fixes from v2.2.11 (Beta).

See [EEGO v2.2.13 release notes](docs/releases/CrossNext-Eego-v2.2.13.md).

## EEGO Reader A4 v2.2.11 (Beta) — 2026-12-22

- Fix ADC battery readings jumping to `100%` on the Dot Clock sleep screen and Home unlock on EEGO Reader A4 (`BatteryMonitor`, `HalPowerManager`, `DotClockSleep`): multi-sample trimmed ADC reads on `GPIO 10`, 1% linear interpolation over `LIION_NOTCH_MV`, and deep-sleep persistence via `RTC_DATA_ATTR`.

See [EEGO v2.2.11 release notes](docs/releases/CrossNext-Eego-v2.2.11.md).

## EEGO Reader A4 v2.2.10 — 2026-12-21

- First official OTA & App Store release for **EEGO Reader A4** (`eego_a4`, ESP32-S3, 768×552 UC8279C + GSLX680 touch + LM3630A dual-temp frontlight).
- Fix `GPIO 40` MISO conflict between display `FSPI` and dedicated `HSPI` microSD in `EpdBus`.
- Enable PSRAM-first Wi-Fi allocation fallback below 76 KB internal RAM for reliable Wi-Fi scanning and connection.
- Optimize `Uc8279cA4Driver` page-turn speed with async B/W base refreshes, parallel PSRAM AA staging, `BUSY` ISR waits, and removal of redundant `DTM1` fills.
- Port CrossNext v2.2.9 beta features including eSpeak-NG + Bluetooth LE Audio TTS, capacitive Home key bindings, Quick Settings frontlight sliders, Vietnamese language pack (`vi.cplang`), and App Store native modules.

See [EEGO v2.2.10 release notes](docs/releases/CrossNext-Eego-v2.2.10.md).

## Sticky v1.4.11 — 2026-11-11

- Add Plugin Hub support: Settings → System → Plugins offers "Install Plugin Hub" until the Hub is on the SD card, then lists and installs community plugins from it.
- Plugin catalogs can load named lists from a remote `browse.lists_url`, and show a one-time notice before opening a list.
- `/api/status` reports `firmwareFamily`, `pluginApi` and `pluginCapabilities` so browser plugins can check compatibility.
- A plugin folder that was only partly installed (`.installing` marker) is no longer treated as a plugin.
- Fix a crash (`ESP_ERROR_CHECK` abort) when starting the hotspot while Developer Mode was still joining Wi-Fi.
- Book highlights on the sleep screen: choose the font family (including SD fonts) and text alignment.
- Bluetooth keyboard (BLE HID host) build support and Bluetooth settings updates; haptic feedback in shelf folders.

See [v1.4.11 release notes](docs/releases/CrossNext-Sticky-v1.4.11.md).

## Sticky v1.4.10 — 2026-11-10

- Fix overlapping diacritics on Jersey 25: stacked circumflex/breve and tone marks (sắc, huyền, hỏi, ngã) with clear 1px spacing.
- Full Vietnamese diacritics support across all UI fonts (Jersey 25, Noto Sans, Noto Serif, Classic) preventing font mismatch and ugly fallbacks.
- Implement robust system fallback font (`kSystemFallbackFontId`) in `ToyboxFonts.cpp`.
- Restore standard power button behavior (`shortPwrBtn`) and fix Bookshelf theme opening games drawer when drawer is closed.

See [v1.4.10 release notes](docs/releases/CrossNext-Sticky-v1.4.10.md).

## Sticky v1.4.9 — 2026-11-10

- Integrate Baemin Daniel Bold font family (`baemin_10`, `baemin_12`, `baemin_14`, `baemin_18`) with full Vietnamese diacritics.
- Match authentic CrossNext numeral design with Baemin Daniel numerals for reading stats, clocks, and counters.
- Expand battery percentage box from 58px to 76px, preventing 100% truncation.
- Preserve natural mixed-case subtitles in Settings and Quotes lists.
- Smart Home badge fallback ("TIẾP TỤC") preventing truncation dots.
- Configure exact bezel insets for Seeed reTerminal Sticky.
- Touch gesture enhancements for Shelf and Reading Tools.

See [v1.4.9 release notes](docs/releases/CrossNext-Sticky-v1.4.9.md).

## Sticky v1.4.8 — 2026-11-09

- Add Book highlights as a sleep screen, showing a saved passage, book title and author.
- Rotate highlights during deep sleep every 1–240 minutes (default 5); 0 disables rotation.
- Reuse the latest 512 complete saved quote records and honor hidden quotes.
- Avoid immediate repeats and skip empty, incomplete and bookmark records.
- Keep book/app resume state and the frontlight unchanged during scheduled changes;
  skip Bluetooth keyboard reconnection on unattended wakes.
- Add English, Spanish and Vietnamese labels and an empty-collection hint.

See [v1.4.8 release notes](docs/releases/CrossNext-Sticky-v1.4.8.md).

## CrossNext v1.1.0 — 2026-10-25

- Add PET: three companions, reading-based growth, care, four minigames,
  240 decorations and 50 progressively discovered memory types.
- Refresh the album and accessory previews; allow removing furnishings while
  keeping ownership. Fit English/Spanish stage names on one line.
- Store The Intercept artwork on microSD. PET and The Intercept show the same
  missing-content installation guidance as Reading Quest.
- Integrate reader startup/prefetch, EPUB event caching, batched page/index writes,
  idle deadlines, glyph drawing and Home return fixes. No device speed or battery
  figures are claimed without physical measurements.
- Review PET's English/Spanish wording and update the bilingual README with
  the maintainer's PET illustration.
- Prepare X4 Pro application, factory and OTA release files with version 1.1.0.

See [release notes](docs/releases/CrossNext-v1.1.0.md).

## Local release candidate — 2026-10-21

- Replace Words' Anki shortcut and small gear with a full-width Settings bar;
  Anki importing remains in the dedicated Flashcards app.
- Remove the redundant divider before Words' labeled example sentence.
- Prepare high-resolution Anki images at import; open that store and allocate its
  4 KiB read band only after Zoom plus. Normal cards keep their small preview.
- Use the same built-in Latin fonts in Words and Flashcards. Question-side Words
  cards show only the term; answers retain bold Word/Definition/Example labels.
- Smart sizing probes one page before reducing, keeps a readable 12 pt floor for
  ordinary long text and paginates; manual 10 pt and oversized-word fallback remain.
- Queue Counter taps and button presses while rendering, and merge their updates.
- Toggle Calendar, Clock and Anki image rotation between two positions.
- Bold quote title/author metadata; buffer quote scanning and reuse its index.
- Reuse Notes/Tasks page starts, debounce Pomodoro interaction saves, and accelerate
  Habits checksums without changing its verified two-slot persistence.
- Reading Quest resources use a verified index and per-image checksums instead of
  reading the entire artwork pack at startup; history scanning reads eight records
  per SD operation. Install the updated Resources ZIP for the artwork improvement.
- Reserve margins above/below Wallpapers pagination and retain swipes/buttons.
- Build and package this delivery for Xteink X4 Pro only.

- Add separate question/word and content text sizes (10, 12, 14, 16, 18 pt)
  to Flashcards and Words, with Smart sizing enabled by default.
- Label vocabulary word, definition and example clearly, retain full pagination,
  and reuse page positions instead of measuring the complete entry on every turn.
- Make Pomodoro's physical button toggle Start/Pause and simplify timeline arrows.
- Keep Library cover generation off the input path and merge pending selection
  changes before presenting the final cursor position.
- Prepare CrossNext source, device and microSD packages and a populated simulator.

See [the fork summary and upstream credits](docs/crossnext-changes.md) for the
inherited CrossPoint/CrossPlay foundation and other local interface changes.
This candidate still requires physical-device verification before public release.
