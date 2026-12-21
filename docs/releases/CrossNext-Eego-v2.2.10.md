# CrossNext for EEGO Reader A4 v2.2.10

## Tiếng Việt

### Có gì mới ở v2.2.10:
- Bản phát hành chính thức đầu tiên cho **EEGO Reader A4** (`eego_a4`, ESP32-S3 552×768 UC8279C + cảm ứng GSLX680 + đèn nền LM3630A), hỗ trợ cập nhật OTA qua Wi-Fi và đồng bộ App Store.
- Sửa xung đột chân MISO (`GPIO 40`) giữa bus màn hình (`FSPI`) và khe thẻ microSD (`HSPI` riêng) trong `EpdBus`, giúp thẻ nhớ hoạt động ổn định và vào `Home` không bị treo.
- Hỗ trợ cấp phát Wi-Fi ưu tiên PSRAM (8 MB) khi Internal RAM dưới ngưỡng 76 KB, giúp scan và kết nối Wi-Fi ổn định.
- Tối ưu tốc độ chuyển trang trên `Uc8279cA4Driver`: bật `supportsAsyncDisplay`, chồng lấn render AA (`LSB`) trong PSRAM song song với waveform B/W, dùng ngắt `BUSY` (`waitRefreshComplete`) và bỏ các bước fill `DTM1` dư thừa.
- Bao gồm đầy đủ tính năng từ CrossNext v2.2.9 beta: đọc to sách EPUB qua eSpeak-NG + Bluetooth LE Audio, nút Home cảm ứng, thanh chỉnh Brightness & Warmth trên Quick Settings, gói ngôn ngữ Tiếng Việt và toàn bộ app/game native modules trên App Store.

> **Lưu ý khi cập nhật OTA:** Lúc màn hình ở **0%** trong khoảng ~1 phút đầu là máy đang xóa vùng nhớ OTA 8 MB (`esp_ota_begin()`), hãy giữ nguyên máy và không tắt nguồn cho tới khi tiến trình chạy tiếp và tự khởi động lại.

---

## English

### What's New in v2.2.10:
- First published OTA & App Store release for **EEGO Reader A4** (`eego_a4`, ESP32-S3 552×768 UC8279C + GSLX680 touch + LM3630A dual-temp frontlight).
- Fixed shared `GPIO 40` MISO conflict between display `FSPI` and dedicated `HSPI` microSD in `EpdBus`, resolving post-boot SD timeouts and `Home` freezes.
- Enabled PSRAM-first Wi-Fi allocation fallback below 76 KB internal RAM so Wi-Fi scanning and connecting succeed reliably.
- Improved page-turn responsiveness in `Uc8279cA4Driver` with async B/W base refreshes, parallel PSRAM AA staging, BUSY ISR waits, and removal of redundant `DTM1` fills.
- Built on CrossNext v2.2.9 beta with eSpeak-NG + Bluetooth LE Audio TTS, capacitive Home key bindings, compact Quick Settings frontlight sliders, and full App Store native modules + language packs.
