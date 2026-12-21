#pragma once

#include <cstdint>

namespace audio {

struct AudioSettings {
  uint8_t output = 1;      // 1 = Bluetooth LE Audio earbuds
  uint8_t earbudLink = 0;  // 0 = Indoor (2M, full quality), 1 = Outdoor (1M, 100 octets)
};

AudioSettings& settings();
void loadSettings();
void saveSettings();

}  // namespace audio
