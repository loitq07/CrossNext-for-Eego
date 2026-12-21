#pragma once
#if CROSSNEXT_TTS_LE

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

class Page;

namespace readertts {

enum class VoiceMode : uint8_t {
  Auto = 0,
  Vi = 1,
  En = 2,
};

enum class Phase : uint8_t {
  Idle = 0,
  WaitRestart,
  WaitStart,
  Speaking,
  EmptyDelay,
};

enum class TickAction : uint8_t {
  None = 0,
  AdvancePage,
  StoppedWithError,
};

/// Extracts readable UTF-8 text from all TextBlocks on a rendered EPUB Page.
std::string extractPageText(const Page& page);

/// Resolves VoiceMode + book BCP-47 language tag to eSpeak voice ("vi" or "en").
const char* resolveVoice(VoiceMode mode, std::string_view bookLang);

/// Returns true if text contains speakable characters.
bool hasSpeakableText(std::string_view text);

/// Coordinates continuous page-by-page TTS playback inside EpubReaderActivity.
struct Controller {
  bool active = false;
  bool startedLeRadio = false;
  VoiceMode voiceMode = VoiceMode::Auto;
  Phase phase = Phase::Idle;
  int lastSpine = -1;
  int lastPage = -1;
  unsigned long phaseAt = 0;
  uint32_t baselineChanges = 0;
  std::string pendingText;
  std::string errorText;

  bool start();
  void stop(bool shutdownRadio = false);

  /// Called when a page is rendered while active; ignores already-started page unless restarted.
  void onPageRendered(int spineIndex, int pageIndex, const Page& page, std::string_view bookLang);

  /// Called on manual page jump/turn while active so the next rendered page is spoken afresh.
  void onManualPageChanged();

  /// Polls eSpeak/LE state; returns AdvancePage when current page finishes cleanly.
  TickAction tick(std::string_view bookLang);

  void cycleVoice();
  void cycleRate();
  void cycleVolume();

  /// Compact badge label for reader status bar, e.g. "TTS:VI".
  const char* statusTag(std::string_view bookLang, char* out, size_t size) const;
};

}  // namespace readertts

#endif  // CROSSNEXT_TTS_LE
