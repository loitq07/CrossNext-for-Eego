# CrossNext for EEGO Reader A4 v2.2.17

Bản phát hành chính thức **v2.2.17** tổng hợp toàn bộ tính năng và bản sửa lỗi từ các bản beta `v2.2.11`, `v2.2.13`, `v2.2.15` cùng **USB-C Audio (UAC 1.0/2.0)** và **sửa lỗi khử răng cưa UC8279C / bù áp pin** trên nền `v2.2.10`.

Public release **v2.2.17** rolls up all features and fixes from the `v2.2.11`, `v2.2.13`, and `v2.2.15` betas along with **USB-C Audio (UAC 1.0/2.0)** and **UC8279C anti-aliasing / battery charge-compensation fixes** on top of `v2.2.10`.

> **Lưu ý khi cập nhật OTA / OTA note:** Lúc màn hình ở **0%** trong khoảng ~1 phút đầu là máy đang xóa vùng nhớ OTA 8 MB (`esp_ota_begin()`), nút bấm tạm thời không phản hồi. Vui lòng giữ nguyên máy và không tắt nguồn cho tới khi tiến trình chạy tiếp và tự khởi động lại. Sau khi cập nhật, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với firmware mới.
> During OTA, the screen may sit at **0%** for about a minute while the 8 MB OTA slot is erased and buttons will not respond. Do not power off or reset; the whole update takes ~2–3 minutes. After updating, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack.

---

## Tiếng Việt

### Có gì mới ở v2.2.17:
- **Âm thanh TTS qua USB-C DAC & Bluetooth LE Audio**:
  - Port thư viện **USB Audio Host (`EspIdfUsbHost` + `UsbHostUac`)** hỗ trợ tai nghe / DAC USB-C (UAC 1.0/2.0) song song với **Bluetooth LE Audio** (`LC3 48 kHz`). Chọn nguồn phát **USB-C (có dây)** hoặc **Bluetooth LE** trong **Apps → TTS DEMO** hoặc **Tùy chọn đọc to** trong trình đọc EPUB. *(Lưu ý: cần khởi động lại nếu đổi giữa USB-C và LE Audio; một số tai nghe USB-C cần nguồn VBUS ngoài qua hub nếu mạch không tự cấp 5V).*
  - Khắc phục lỗi panic `espeak_free()` giải phóng vùng nhớ Flash `.rodata` khi thoát màn hình TTS.
- **Khử răng cưa UC8279C mượt & ổn định hơn**:
  - Sửa bảng waveform LUT xám 4 mức trong `Uc8279cA4Luts.h` (khắc phục pass AA trước đây không chạy) và chốt `CMD_VCOM_DATA_INTERVAL = 0x97`.
  - Dựng cả hai lớp xám trong PSRAM khi RAM trong bị đầy hoặc phân mảnh, song song với lúc màn hình làm mới; giảm bóng mờ (danh sách làm sạch mỗi 8 lần vẽ, Home mỗi 6 lần, đọc sách mặc định máy mới mỗi 10 trang); chuẩn bị trang sau sớm hơn và chờ 1,5 giây mới giảm xung CPU.
  - Thêm cỡ chữ **20, 22 và 24 pt** cho font vector và font bitmap trên thẻ nhớ.
- **Highlight tự lưu kiểu Plato**: giữ ngón lên một chữ, kéo liền mạch sang các chữ khác (`>= 2` chữ) rồi nhấc tay để lưu ngay vào sách và `/My Clippings.txt` (kèm popup **Xóa** / **Sửa** / **Xong**); giữ 1 chữ vẫn mở **Dịch / Định nghĩa**.
- **Ổn định đọc pin ADC**: đọc đa mẫu ADC trên `GPIO 10`, nội suy 1%, bù sụt/tăng áp khi đang sạc và giữ trạng thái pin qua `deep sleep` (`RTC_DATA_ATTR`).
- **Trang Truyền file trên web**: khôi phục ô chọn file/thư mục và đồng bộ nút Chọn tất cả.

---

## English

### What's New in v2.2.17:
- **TTS Audio via USB-C DAC & Bluetooth LE Audio**:
  - Ported **USB Audio Host (`EspIdfUsbHost` + `UsbHostUac`)** for UAC 1.0/2.0 USB-C headphones/DACs alongside **Bluetooth LE Audio** (`LC3 48 kHz`). Switch between **USB-C (wired)** and **Bluetooth LE** in **Apps → TTS DEMO** or **Read Aloud Options** inside the EPUB reader. *(Reboot when switching between USB-C and LE Audio; passive devices without external VBUS may need a powered hub if 5V VBUS is not supplied by the board).*
  - Fixed `espeak_free()` panic on flash-mapped `.rodata` phoneme tables when leaving the TTS screen.
- **UC8279C anti-aliasing & smoother reading**:
  - Fixed the 4-level grayscale waveform LUT in `Uc8279cA4Luts.h` and `CMD_VCOM_DATA_INTERVAL = 0x97`.
  - Builds both gray planes in PSRAM when internal RAM is short while overlapping with panel refresh; reduces ghosting (8 list paints, 6 Home paints, 10 reading pages on new installs); earlier next-page prefetch and 1.5 s idle CPU downclock delay.
  - Added **20, 22 and 24 pt** reader font sizes for vector fonts and microSD bitmap fonts.
- **Plato-style auto-save highlights**: hold, drag continuously across 2+ words, and lift to save immediately to the book and `/My Clippings.txt` (with **Delete** / **Edit** / **Done** popup); holding a single word still opens **Translate / Define**.
- **ADC battery stability**: trimmed multi-sample ADC reads on `GPIO 10`, 1% linear interpolation, charge-voltage compensation, and deep-sleep state persistence (`RTC_DATA_ATTR`).
- **Web File Transfer page**: restores file/folder checkboxes and Select all synchronization.
