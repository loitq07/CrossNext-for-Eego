# CrossNext for EEGO Reader A4 v2.2.11 (Beta)

## Tiếng Việt

### Có gì mới ở v2.2.11 (beta):
- **Sửa lỗi pin luôn báo 100% ở màn hình khóa Đồng hồ chấm (`DOT_CLOCK`) và khi mở lại Màn hình chính trên EEGO A4 (`BatteryMonitor`, `HalPowerManager`, `DotClockSleep`)**:
  - Đọc đa mẫu ADC trên `GPIO 10` (bỏ 2 mẫu warmup đầu, lấy trung bình 5 mẫu giữa trong 9 lần đọc) để loại bỏ nhiễu gai ADC sau khi wake.
  - Nội suy tuyến tính từng **1%** từ bảng điện áp Li-ion cho `EEGO A4` thay vì làm tròn theo bậc 10% tại mốc `4130 mV`.
  - Lưu trạng thái pin đã làm mượt qua `deep sleep` bằng `RTC_DATA_ATTR` (`rtcBatteryTenths`, `rtcBatteryHadCharger`) và đồng bộ `DotClockSleep` dùng chung `HalPowerManager`, tránh việc điện áp nghỉ nhích nhẹ khiến cả Đồng hồ chấm và màn hình chính nhảy lên `100%` rồi chỉ tụt lại khi chuyển trang.

> **Lưu ý khi thử bản Beta:** Bật **Cài đặt → Hệ thống → Cập nhật Beta (Beta updates)** trước khi kiểm tra cập nhật. Trong khoảng ~1 phút đầu ở **0%** là máy đang xóa phân vùng OTA 8 MB (`esp_ota_begin()`), vui lòng chờ quá trình chạy tiếp.

---

## English

### What's New in v2.2.11 (beta):
- **Fix battery jumping to `100%` on Dot Clock sleep screen and Home unlock on EEGO A4 (`BatteryMonitor`, `HalPowerManager`, `DotClockSleep`)**:
  - Multi-sample ADC reads on `GPIO 10` (2 warmup discards + trimmed mean of middle 5 of 9 readings) to eliminate post-wake first-sample ADC spikes.
  - Linear **1%** interpolation over `LIION_NOTCH_MV` for `EEGO A4` instead of coarse 10% notch rounding jumping to `100%` at `4130 mV`.
  - Persist smoothed battery state across deep sleep in `RTC_DATA_ATTR` and align `DotClockSleep` with `HalPowerManager`, preventing idle rest-voltage rebound from latching `100%` until subsequent page turns.
