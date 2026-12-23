<h1 align="center">
  <img src="site/assets/logo.svg#gh-light-mode-only" width="72" alt="CrossNext"><img src="site/assets/logo-dark.svg#gh-dark-mode-only" width="72" alt="CrossNext"><br>
  CrossNext for EEGO Reader A4
</h1>

<p align="center">
  A customized port of <b>CrossNext</b> bringing e-reading, productivity tools, study workflows, Bluetooth LE Audio TTS, and games to the <b>EEGO Reader A4</b> (ESP32-S3 E-Ink).
</p>

<p align="center">
  <a href="README.es.md">Español</a> •
  <a href="USER_GUIDE.md">User Guide</a> •
  <a href="CHANGELOG.md">Changelog</a>
</p>

<p align="center">
  <a href="https://discord.gg/kChkaFdEyB"><img src="https://img.shields.io/badge/Discord-Join%20Community-5865F2?style=for-the-badge&logo=discord&logoColor=white" alt="Discord"></a>
</p>

<p align="center">
  <a href="#-credits--acknowledgements">Credits</a> •
  <a href="#-key-features--hardware-adaptations">Features</a> •
  <a href="#-flashing--installation">Installation</a> •
  <a href="#-community--support">Community</a> •
  <a href="#-building-from-source">Build from Source</a> •
  <a href="#-license--attribution">License</a>
</p>

---

## 🌟 Credits & Acknowledgements

This distribution is built on top of incredible open-source foundations. Sincere gratitude and full credit go to:

- **[manuelx900](https://github.com/manuelx900)** for **[CrossNext](https://github.com/manuelx900/CrossNext)**: The core firmware, Toybox UI architecture, PET virtual companion, study tools, and e-ink games.
- **[CrossPoint Reader organization](https://github.com/crosspoint-reader/crosspoint-reader)** for **CrossPoint**: The underlying open-source e-reader operating system for ESP32.
- **[ma-r-s](https://github.com/ma-r-s/crossplay)** ([CrossPlay](https://github.com/ma-r-s/crossplay)) & **FreeInk SDK**, along with community contributors ([CrossInk](https://github.com/uxjulia/CrossInk), [CrossDiTo](https://github.com/dito94/CrossDiTo), [VCodex](https://github.com/franssjz/cpr-vcodex)).
- **[CrossFade](https://github.com/crossfade-reader/crossfade-reader)**, **[arduino-espeak-ng](https://github.com/pschatzmann/arduino-espeak-ng)** (GPLv3), and **liblc3** (Apache-2.0) for the Bluetooth LE Audio text-to-speech stack.

---

## ✨ Key Features & Hardware Adaptations

### 1. Hardware Support for EEGO Reader A4 (`eego_a4`)
- **SoC & Memory**: **ESP32-S3 N16R8** with 16 MB DIO Flash (dual ~7.94 MB OTA app slots in [`partitions.csv`](partitions.csv)) and 8 MB OPI PSRAM.
- **Display (`UC8279C`)**: **768 × 552** panel (552 × 768 portrait logical frame with rounded-corner viewable insets `{24, 24, 8, 24}`), async B/W base refreshes, parallel PSRAM anti-aliased grayscale staging, and `BUSY` ISR waits.
- **Touch & Physical Keys**:
  - **GSLX680** capacitive touch panel + capacitive **Home** key (configurable short tap, double tap, and 700 ms hold in **Settings → Controls → Home Button Gestures**).
  - Side navigation keys (**Up** / **Down**) and **Power** button; **Back** via left-to-right edge swipe.
- **Frontlight (`LM3630A`)**: Runtime-probed I²C dual-temperature frontlight with live **Brightness** and **Warmth** sliders in Quick Settings (automatically hidden on lightless retail units).
- **Storage, RTC & USB**: Dedicated **HSPI** microSD bus, **PCF8563** RTC on the shared I²C bus, and native **USB-MSC** drive mode.
- **Power & Wi-Fi Reliability**: Multi-sample ADC battery monitoring with 1% linear interpolation and deep-sleep RTC persistence, plus PSRAM-first Wi-Fi allocation fallback for reliable scanning, App Store syncing, and OTA updates.

### 2. EPUB Read Aloud & Bluetooth LE Audio TTS
- **EPUB Read Aloud**: Open **Reader Menu → Read Aloud** inside an EPUB to synthesize pages with **eSpeak-NG** over **Bluetooth LE Audio** earbuds (LC3 48 kHz / 10 ms) with automatic page turns across chapters, voice selection (`Auto` / `VI` / `EN`), speech rate (`130–250` WPM), and live volume control (`40%–100%`).
- **Standalone TTS App**: Manage LE Audio earbud pairing/connection and play Vietnamese/English samples or `/tts.txt` from microSD via **Apps → TTS (LE Audio)**.
  > **Note**: Classic Bluetooth (A2DP) audio devices are not supported on ESP32-S3; LE Audio earbuds with Just-Works LE pairing and LC3 48 kHz / 10 ms are required.

### 3. Reader Highlights, UTF-8 Typography & Localization
- **Plato-style Hold-Drag-Lift Highlights** *(v2.2.13-beta+)*: Hold on a word and drag across text in one continuous gesture to auto-save multi-word highlights (2+ words) to the book and `/My Clippings.txt`. Holding and lifting on a single word preserves the **Translate / Define** action bar.
- **Multi-byte UTF-8 Typography Engine (`PixelText.h`)**: Clean Unicode & Vietnamese diacritic rendering across shelf headers, menus, reader UI, and virtual keyboards.
- **Localization**: English is built into the firmware, with downloadable language packs (including `vi.cplang` for Vietnamese) available on the [Releases page](https://github.com/loitq07/CrossNext-for-Eego/releases) and via App Store sync, selectable in **Settings → System → Language**.

### 4. Read, Study & Play
- **Reader**: EPUB, TXT, Markdown, and XTC/XTCH support with customizable typography, bookmarks, clippings, KOReader Sync, and OPDS catalogs.
- **Study Suite**: Flashcards with spaced repetition (FSRS), vocabulary review (Words), Anki import, and dictionary lookup.
- **PET Companion**: Virtual reading pet that grows with your reading goals, room furnishings, and reading streaks.
- **Apps, Plugins & Games**: Built-in productivity tools, App Store native modules & Plugin Hub, and e-ink optimized games (Chess, Checkers, Go, Minesweeper, Picross, Wordle, 2048, The Intercept, Battleship, Solitaire, Hearts, Murdle, Carnivoro, Sudoku, and more).

---

## 🚀 Flashing & Installation

Pre-built binaries are available on the [Releases page](https://github.com/loitq07/CrossNext-for-Eego/releases).

### Release Assets
- `CrossNext-Eego-<TAG>-factory.bin`: Full factory image flashed at offset `0x0` (contains bootloader, partition table, and application). Use this for initial USB installation.
- `CrossNext-Eego-<TAG>-app.bin` / `firmware-eego_a4.bin`: Application-only image (flashed at `0x10000`, or used for microSD / Wi-Fi OTA updates).
- `CrossNext-Eego-<TAG>.zip`: Complete distribution package including binaries, `otadata-blank.bin`, and `SHA256SUMS.txt`.
- `vi.cplang`: Vietnamese language pack (copy to `/languages/` on microSD, or sync from Home / App Store).

### Flashing via `esptool.py` (Recommended for First Install)

Connect your EEGO Reader A4 to your computer via USB-C and identify the serial port (e.g. `COM9` on Windows or `/dev/ttyACM0` / `/dev/ttyUSB0` on Linux/macOS):

```bash
# Flash the complete factory firmware image (example: v2.2.10)
esptool.py --chip esp32s3 --port <PORT> --baud 921600 write_flash 0x0 CrossNext-Eego-v2.2.10-factory.bin

# Optional: erase the coredump region
esptool.py --chip esp32s3 --port <PORT> --baud 921600 erase_region 0xff0000 0x10000
```

### Flashing via Web Browser (Web Flasher)
You can use [ESP Web Tools (esptool-js)](https://espressif.github.io/esptool-js/) in Chrome or Edge:
1. Connect the EEGO Reader A4 via USB-C.
2. Select your serial port and choose `CrossNext-Eego-<TAG>-factory.bin` at offset `0x0`.
3. Click **Program**.

### Updating via Wi-Fi OTA or microSD
- **Wi-Fi OTA**: Open **Settings → Device → Check for Updates** (enable **Beta updates** in **Settings → Device** if you want to test pre-releases such as `v2.2.13`).
- **microSD Update**: Copy `CrossNext-Eego-<TAG>-app.bin` (or `firmware-eego_a4.bin`) to your microSD card and select it in **Settings → Device → Update firmware** (do **not** select `-factory.bin`).

> **OTA Note**: During the first ~1 minute of an OTA update, progress stays at **0%** while the device erases the 8 MB OTA partition (`esp_ota_begin()`). Keep the device powered on until the download progresses and it reboots automatically.

---

## 💬 Community & Support

Join our Discord server to connect with other users, ask questions, propose features, and report bugs:

- **Discord Server:** [https://discord.gg/kChkaFdEyB](https://discord.gg/kChkaFdEyB)
  - `#💡-feature-requests`: Suggest and upvote new feature ideas.
  - `#🐛-bug-reports`: Report bugs, display issues, or crashes with screenshots.
  - `#🔌-plugins-showcase`: Share and discover custom plugins for Plugin Hub.

---

## 🛠️ Building from Source

### Prerequisites
- Python 3.10+
- PlatformIO Core (`pioarduino/platformio-core`)
- `esptool` (if creating a merged factory image)

### Build Steps

```bash
# Clone the repository
git clone https://github.com/loitq07/CrossNext-for-Eego.git
cd CrossNext-for-Eego

# Set up virtual environment
python -m venv .venv
source .venv/bin/activate  # On Windows: .venv\Scripts\activate
pip install -U https://github.com/pioarduino/platformio-core/archive/refs/tags/v6.1.19.zip esptool pyyaml

# Generate App Store resource header
python tools_local/sticky_sd_resources.py --ota .cache/ota_res --cache .cache

# Build firmware for EEGO Reader A4
pio run -e gh_release_eego_a4
```

The compiled application image is generated at `.pio/build/gh_release_eego_a4/firmware.bin`. To merge a full factory image for flashing at `0x0`:

```bash
esptool.py --chip esp32s3 merge_bin -o firmware-eego_a4-factory.bin \
  --flash_mode keep --flash_size keep \
  0x0     .pio/build/gh_release_eego_a4/bootloader.bin \
  0x8000  .pio/build/gh_release_eego_a4/partitions.bin \
  0x10000 .pio/build/gh_release_eego_a4/firmware.bin
```

---

## 📄 License & Attribution

This project is licensed under the same open-source terms as upstream CrossNext and CrossPoint (GPL / MIT respectively), with `arduino-espeak-ng` under GPLv3 and `liblc3` under Apache-2.0. Please respect original licenses, copyright notices, and bundled asset attributions when redistributing or modifying.

### Third-Party MIT App Credits

CrossNext App Store modules include native ports from MIT-licensed community e-reader projects (full attributions in [`THIRD-PARTY-NOTICES.md`](THIRD-PARTY-NOTICES.md)):

- **PocketPlay / PocketBGG** by [Srijith (`jsrijith/pocketplay`)](https://github.com/jsrijith/pocketplay) — MIT
- **Sticky Toybox** (`Blackjack`, `Tower of Hanoi`, `Memory`, `Codebreaker`, `Higher or Lower`, `Coin/Picker/Recipes`, `Spirit Level`) by [z4b333 (`z4b333/sticky-toybox`)](https://github.com/z4b333/sticky-toybox) — MIT
- **EDC Sticky / Castle Duel** & **Sticky Lab** by [markussstaub-dot (`markussstaub-dot/reterminal-sticky`, `sticky-lab`)](https://github.com/markussstaub-dot/reterminal-sticky) — MIT
- **Sticky Lotus** by [ink (`inkOne/sticky-lotus`)](https://github.com/inkOne/sticky-lotus) — MIT
- **Handwriting Pad**, **Pregnancy Journal**, **InkSalah**, & **Book of Answers** by [limengdu (`limengdu`, `sky18Dragon`)](https://github.com/limengdu) — MIT
- **RxNudge** & **MicroNotes** by [Joshua Hinton / LowFlowIO (`LowFlowIO/RxNudge`, `sticky-micronotes`)](https://github.com/LowFlowIO/RxNudge) — MIT
- **StickyOS Geometry Tutor (Tutor7)** by [The Sticky OS contributors (`Sticky-OS/sticky-os`)](https://github.com/Sticky-OS/sticky-os) — MIT
- **SD Card Debugger** by [Lukilyy (`Lukilyy/SD-Card-Debugger`)](https://github.com/Lukilyy/SD-Card-Debugger) — MIT
- **Sticky Tiempo (Weather)** by [estebangel-crypto (`estebangel-crypto/sticky-weather`)](https://github.com/estebangel-crypto/sticky-weather) — MIT
- **Bus ETA (SG / HK)** by [Clair2929 (`Clair2929/reterminal-sticky-bus-eta`)](https://github.com/Clair2929/reterminal-sticky-bus-eta) — MIT
- **Sticky Stream Deck Controller** by [gokuxmaker (`gokuxmaker/Sticky-Stream-Deck-Controller`)](https://github.com/gokuxmaker/Sticky-Stream-Deck-Controller) — MIT
