#pragma once

#include <atomic>
#include <cstdint>

#include "AudioConfig.h"
#include "AudioEngine.h"
#if CROSSFADE_AUDIO_LE
#include "LeAudioLink.h"
#endif

namespace audio {

#if CROSSFADE_AUDIO_LE
class LeStream;
#endif

constexpr int kFeedFrames = 240;  // 5 ms at 48 kHz

enum class SinkWrite : uint8_t {
  Ok,
  Full,
  Inactive,
};

class OutputSink {
 public:
  virtual ~OutputSink() = default;
  virtual SinkWrite write(const int16_t* stereo, uint32_t frames) = 0;
};

enum class FeedStep : uint8_t {
  Idle,
  Dry,
  Sent,
  Full,
  Inactive,
};

class Output {
 public:
  static Output& get();
  static constexpr bool earbudsFor(const uint8_t) { return true; }

  bool usbHostStarted() const { return false; }

#if CROSSFADE_AUDIO_LE
  LeStream& leStream();
  void setLeLink(LeLink* link);
  LeLink* leLink() const;

  bool leStart();
  bool openAndStartStream(const std::atomic<bool>& abort, uint32_t timeoutMs = 15000);
  void writeStereo(const int16_t* stereo, uint32_t frames, const std::atomic<bool>& abort);
  void drain(const std::atomic<bool>& abort);
  void flushAndStop();
  void releaseEncoderIfOff();

  void setVolume(int percent);
  int volume() const { return volume_.load(); }

  void leWatch();
  FeedStep leFeedOnce();
  int leEncodeOnce();
  bool leFeederBusy() const { return leFeederBusy_.load(); }
#endif

 private:
  Output() = default;
#if CROSSFADE_AUDIO_LE
  void leApplyVolume();
  void leLogStats();
  void lePlatformStart();
  void lePlatformEncoder();
  void lePlatformEncoderRelease();

  uint8_t* ringMem_ = nullptr;
  RingBuffer ring_;
  int16_t feedBuf_[kFeedFrames * 2] = {};
  uint32_t feedHeldFrames_ = 0;

  std::atomic<bool> leStarted_{false};
  std::atomic<bool> running_{false};
  std::atomic<bool> leFeederBusy_{false};
  std::atomic<bool> leWatchBusy_{false};
  std::atomic<int> volume_{35};
  std::atomic<int> leVolumeApplied_{-1};
  std::atomic<int> leAdoptVcs_{-1};
  uint32_t leVolumeSeen_[le::kLanes] = {};
  uint8_t leBudsSet_ = 0;
  uint8_t leLanesSeen_ = 0;
  bool lePresent_ = false;
  bool leWatchedOnce_ = false;
  uint32_t leVersionSeen_ = 0;
  unsigned long leStatsAt_ = 0;
  LeFrameEncoder* leEncoder_ = nullptr;
#endif
};

}  // namespace audio
