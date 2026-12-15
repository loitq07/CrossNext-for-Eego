#pragma once

#include <EpdFontFamily.h>
#include <Epub/blocks/TextBlock.h>
#include <HalStorage.h>  // HalFile (kept open for streamed TTFs)
#include <SdCardFontManager.h>
#include <SdCardFontRegistry.h>
#include <VectorFontSupport.h>

#if CROSSPOINT_VECTOR_FONTS
#include <FontPsram.h>  // PsramVector for resident TTF bytes
#endif

#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "components/LanguageUiFonts.h"

class GfxRenderer;
class SdCardFont;
class TtfEpdFont;

/// Facade that owns the SD card font registry, manager, and resolver logic.
/// Hides implementation details behind a single begin() + ensureLoaded() API.
class SdCardFontSystem {
 public:
  struct UiFontBindings {
    EpdFontFamily body{14, nullptr};
    EpdFontFamily small{10, nullptr};
    SdCardFont* sdBody = nullptr;
    SdCardFont* sdSmall = nullptr;
    TtfEpdFont* ttfBody = nullptr;
    TtfEpdFont* ttfSmall = nullptr;
  };
  // Constructor and destructor are out-of-line (defined in the .cpp where
  // TtfEpdFont is a complete type) so the std::unique_ptr<TtfEpdFont> member
  // can be constructed/destroyed with only a forward declaration visible here.
  SdCardFontSystem();
  ~SdCardFontSystem();
  SdCardFontSystem(const SdCardFontSystem&) = delete;
  SdCardFontSystem& operator=(const SdCardFontSystem&) = delete;
  /// Discover SD card fonts and load user's saved selection. Call once during setup.
  void begin(GfxRenderer& renderer);
  // Load the legacy content-size ladder before a tool uses its fixed font IDs.
  void ensureBundledFonts(GfxRenderer& renderer);

  /// Ensure the correct SD font family is loaded for the current settings.
  /// Call before entering the reader or after settings change.
  /// Also re-discovers if the registry has been marked dirty (e.g. by web upload).
  void ensureLoaded(GfxRenderer& renderer);

  /// Ensure the font family selected for sleep highlights is loaded.
  /// Resolves to NOTOSERIF_14_FONT_ID if empty or unavailable.
  int ensureHighlightLoaded(GfxRenderer& renderer);
  // Caller holds RenderLock. Load one face without changing reader settings.
  // Book preparation requires the full bundled family to match reader caches.
  // Returns 0 on failure; ensureLoaded() restores the reader's selected face.
  int loadTemporaryFont(GfxRenderer& renderer, const char* familyName, uint8_t& pointSize, bool requireBundledDefaults);
  int loadForPreparation(GfxRenderer& renderer, const char* familyName, uint8_t& pointSize) {
    return loadTemporaryFont(renderer, familyName, pointSize, true);
  }

  /// Resolve an SD card font ID from family name + reader point size.
  /// Returns 0 if not found. Used by CrossPointSettings::getReaderFontId().
  int resolveFontId(const char* familyName, uint8_t pointSize) const;

  /// Access the registry (e.g. for settings UI to enumerate available fonts).
  const SdCardFontRegistry& registry() const { return registry_; }

  /// Non-const access to the registry (for FontInstaller).
  SdCardFontRegistry& registry() { return registry_; }

  /// Load (or reuse) an SD card font family for the interface (body + small cuts).
  /// Caller must ensure no GfxRenderer entry still points to an old UI SD font
  /// before switching families (see unloadUiFont()).
  bool loadUiFont(const char* familyName, UiFontBindings& out);

  /// Unload the active UI SD card font (caller must rebind renderer away first).
  void unloadUiFont();

  /// Consume pending UI font reload flag after registry changes.
  bool consumeUiRegistryReloadPending() {
    return uiRegistryReloadPending_.exchange(false, std::memory_order_acquire);
  }

  /// Mark the registry as needing re-discovery.
  /// Thread-safe: can be called from the web server task.
  void markRegistryDirty() { registryDirty_.store(true, std::memory_order_release); }

  /// If the registry is dirty, re-scan the SD card now and clear the flag.
  /// Used by the web UI so uploaded/deleted fonts appear in the list
  /// without waiting for the reader activity to run ensureLoaded().
  bool refreshIfDirty() {
    if (registryDirty_.exchange(false, std::memory_order_acquire)) {
      registry_.discover();
      registryReloadPending_.store(true, std::memory_order_release);
      uiRegistryReloadPending_.store(true, std::memory_order_release);
      return true;
    }
    return false;
  }

 private:
  // Four bounded content sizes share the SD loader with stable app font IDs.
  // Bitmaps stay on the card; page glyph caches use the existing PSRAM arenas.
  void loadReaderDefaults(GfxRenderer& renderer, uint8_t requestedSize = 0);
  bool refreshRegistry(GfxRenderer& renderer);
  SdCardFontManager readerDefaults_;
  // Directory the default reader face was loaded from ("Noto Serif" or the
  // downloadable "NotoSerif"); readerDefaultId() maps the setting's name to it.
  std::string readerDefaultsName_ = "Noto Serif";
  int readerDefaultId(const char* familyName, uint8_t pointSize) const;
  LanguageUiFonts languageUiFonts_;
  bool readerDefaultsReady_ = false;
  uint32_t readerDefaultsHash_ = 0;
  std::atomic<bool> registryReloadPending_{false};
  std::atomic<bool> uiRegistryReloadPending_{false};
  // Load the active SD family at the built-in UI point sizes and register each
  // as a size-matched script fallback for the corresponding UI font, so book
  // titles/list rows in scripts the built-ins lack (CJK, Greek, Cyrillic, ...)
  // render at the same size as the surrounding Latin UI text. No-op when no SD
  // family is loaded. Safe to call repeatedly (sizes already loaded are
  // reused).
  void setupUiFallbacks(GfxRenderer& renderer);

#if CROSSPOINT_VECTOR_FONTS
  struct TtfSource;
  // --- Vector (.ttf/.otf) font path (FreeInkFont via TtfEpdFont) -------------
  // Load/refresh the selected TTF family at the current reader size, register
  // it with the renderer, and track it so ensureSdCardFontReady() rebuilds its
  // glyph set per page. registryWasDirty forces a reload even if unchanged.
  void loadTtfFamily(const SdCardFontFamilyInfo& family, GfxRenderer& renderer, bool registryWasDirty,
                     uint8_t requestedPointSize = 0, bool temporary = false);
  // Unregister + free the active TTF font (and its UI-size fallbacks), if any.
  void unloadTtf(GfxRenderer& renderer);
  // Register the loaded TTF at each built-in UI size as a script fallback, so UI
  // text (book titles, list rows, menus, status bar) in scripts the built-in
  // fonts lack renders in the chosen TTF. Mirrors setupUiFallbacks for .cpfont.
  void setupTtfUiFallbacks(GfxRenderer& renderer);
  // Open one style source file (resident if small, streamed if large) into
  // `sources[style]`. Returns false on open/read failure.
  static bool openTtfSource(TtfSource (&sources)[4], uint8_t style, const std::string& path);
  // Open every style source `family` ships into `sources` (regular required).
  static bool openTtfFamilySources(const SdCardFontFamilyInfo& family, TtfSource (&sources)[4]);
  // Register every present source with `font` (shared bytes / file handles).
  static void addTtfSources(TtfSource (&sources)[4], TtfEpdFont& font);
  // Close/free all style sources.
  static void freeTtfSources(TtfSource (&sources)[4]);
  // ReadFn for streamed sources: serves the PSRAM prefix cache first, SD after.
  static unsigned long prefixRead(void* ctx, unsigned long offset, unsigned char* buffer, unsigned long count);
#endif  // CROSSPOINT_VECTOR_FONTS

  // --- Sized variants of the reader font (CSS font-size, headings, drop caps) ---
  // Served to the renderer through FontVariantProvider. Variant ids derive from the
  // reader font id and point size, so ids cached in section files can be reloaded after
  // eviction or a reboot. Least recently used variants are evicted at the caps below.
  int resolveVariant(int fontId, float scale);
  bool loadVariant(int fontId);
  bool loadCpfontVariant(const SdCardFontFamilyInfo& family, uint8_t pointSize, int fontId);
  void unloadCpfonts(GfxRenderer& renderer);
  static int variantFontId(int readerFontId, uint8_t pointSize);

  struct CpfontVariant {
    int fontId;
    uint32_t lastUse;
  };
  static constexpr size_t MAX_CPFONT_VARIANTS = TextBlock::MAX_WORD_FONTS + 2;  // Inline, block, and drop-cap fonts.
  std::vector<CpfontVariant> cpfontVariants_;
  uint32_t variantClock_ = 0;
  GfxRenderer* renderer_ = nullptr;

  SdCardFontRegistry registry_;
  SdCardFontManager manager_;
  std::atomic<bool> registryDirty_{false};

#if CROSSPOINT_VECTOR_FONTS
  // One style source file. SMALL files are read fully into `bytes` (resident,
  // PSRAM when present); LARGE files stream from `file` (kept open) so a multi-MB
  // file never sits in RAM. All faces (reader + UI sizes) share these sources.
  struct TtfSource {
    // Resident form: the whole file. Streamed form: a PSRAM prefix cache of the
    // file head (cmap/loca/hmtx) — empty when PSRAM couldn't fund it.
    freeink::font::PsramVector<uint8_t> bytes;
    HalFile file;  // open handle (streamed form)
    bool streamed = false;
    unsigned long size = 0;
    bool present = false;
  };

  // Active TTF font (at most one reader-size vector family loaded at a time).
  std::unique_ptr<TtfEpdFont> ttf_;
  // One previous reader size, sharing sources and registered for heap-pressure eviction.
  std::unique_ptr<TtfEpdFont> previousTtf_;
  int previousTtfFontId_ = 0;
  uint8_t previousTtfPointSize_ = 0;
  void clearPreviousTtf(GfxRenderer& renderer);
  // Up to 4 style sources: 0=regular (required), 1=bold, 2=italic, 3=bold-italic.
  TtfSource ttfSources_[4];
  std::string ttfFamily_;     // loaded vector family name ("" = none)
  int ttfFontId_ = 0;         // renderer font id for ttf_ (0 = none)
  uint8_t ttfPointSize_ = 0;  // size ttf_ was built at
  // UI-size TTF fallbacks (share ttfSources_); parallel to their renderer font ids.
  std::vector<std::unique_ptr<TtfEpdFont>> ttfUi_;
  std::vector<int> ttfUiIds_;

  // Reader-font faces at other sizes (share ttfSources_).
  struct TtfVariant {
    int fontId;
    uint32_t lastUse;
    std::unique_ptr<TtfEpdFont> font;
  };
  static constexpr size_t MAX_TTF_VARIANTS = TextBlock::MAX_WORD_FONTS + 2;
  std::vector<TtfVariant> ttfVariants_;
  bool loadTtfVariant(uint8_t pointSize, int fontId);
  void clearTtfVariants(GfxRenderer& renderer);

  // Dedicated UI TTF font state (independent of reader font lifetime).
  TtfSource uiTtfSources_[4];
  std::unique_ptr<TtfEpdFont> uiTtfBody_;
  std::unique_ptr<TtfEpdFont> uiTtfSmall_;
#endif  // CROSSPOINT_VECTOR_FONTS

  // Dedicated UI .cpfont state (independent of reader font lifetime).
  std::string uiFamily_;
  bool uiLoadedIsVector_ = false;
  std::unique_ptr<SdCardFont> uiCpBody_;
  std::unique_ptr<SdCardFont> uiCpSmall_;
  EpdFontFamily uiCpBodyFamily_{14, nullptr};
  EpdFontFamily uiCpSmallFamily_{10, nullptr};
};

// Global SD card font system instance (defined in main.cpp).
extern SdCardFontSystem sdFontSystem;
