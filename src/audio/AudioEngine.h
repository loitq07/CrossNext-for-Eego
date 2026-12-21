#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>

namespace audio {

void* allocate(size_t bytes);
void release(void* ptr);
inline void noteStrain() {}

// Single-producer single-consumer byte ring over caller-owned memory.
class RingBuffer {
 public:
  RingBuffer() = default;
  void init(uint8_t* mem, uint32_t capacity);
  uint32_t write(const void* data, uint32_t n);  // producer only
  uint32_t read(void* dst, uint32_t n);          // consumer only
  uint32_t skip(uint32_t n);                     // consumer only: drops up to n bytes unread
  uint32_t available() const;
  uint32_t space() const;
  uint32_t capacity() const { return cap_; }
  void clear();  // only when both sides are stopped

 private:
  uint8_t* mem_ = nullptr;
  uint32_t cap_ = 0;
  std::atomic<uint32_t> head_{0};
  std::atomic<uint32_t> tail_{0};
};

}  // namespace audio
