#include "AudioConfig.h"

#if CROSSFADE_AUDIO && CROSSFADE_AUDIO_LE

#include "AudioSettings.h"

#include <Preferences.h>

namespace audio {
namespace {
AudioSettings g_settings;
bool g_loaded = false;
}  // namespace

AudioSettings& settings() {
  if (!g_loaded) loadSettings();
  return g_settings;
}

void loadSettings() {
  g_loaded = true;
  Preferences p;
  if (p.begin("tts_lea", true)) {
    g_settings.earbudLink = p.getUChar("link_mode", 0);
    p.end();
  }
  g_settings.output = 1;  // always LE Audio earbuds in this build
}

void saveSettings() {
  Preferences p;
  if (p.begin("tts_lea", false)) {
    p.putUChar("link_mode", g_settings.earbudLink);
    p.end();
  }
}

}  // namespace audio

#endif  // CROSSFADE_AUDIO && CROSSFADE_AUDIO_LE
