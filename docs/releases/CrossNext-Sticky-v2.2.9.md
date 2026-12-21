# CrossNext for Seeed reTerminal Sticky v2.2.9 (beta)

Bản beta thử nghiệm **v2.2.9** từ nhánh `feat/tts-leaudio` tích hợp **đọc sách bằng giọng nói (eSpeak-NG)** phát qua **tai nghe Bluetooth LE Audio** (port stack LE Audio + codec `liblc3` từ [CrossFade](https://github.com/crossfade-reader/crossfade-reader)), bỏ phần thử nghiệm buzzer ở v2.2.8; cùng toàn bộ các cải tiến từ bản v2.2.7.
**v2.2.9** (beta, from `feat/tts-leaudio`) integrates **eSpeak-NG text-to-speech** playback over **Bluetooth LE Audio** earbuds (using the CrossFade LE Audio link layer and `liblc3` codec), replacing the non-working v2.2.8 buzzer output; and includes all improvements from v2.2.7.

> **Lưu ý thử nghiệm & bản quyền / Experimental & license note:**
> - **Yêu cầu tai nghe Bluetooth LE Audio** hỗ trợ ghép đôi trực tiếp qua LE (Just Works) và codec **LC3 48 kHz / khung 10 ms** (ví dụ: Creative Zen Air Plus). Tai nghe Bluetooth Classic (A2DP) thông thường không kết nối được vì ESP32-S3 chỉ có sóng BLE.
> - Stack LE Audio trên phần cứng Sticky hiện mới kiểm tra biên dịch, chưa kiểm thử phát âm thanh thực tế trước khi đóng gói; một số tai nghe có thể không tương thích. Wi-Fi sẽ không dùng chung sóng khi đang phát LE Audio.
> - Bản beta này tích hợp `arduino-espeak-ng` (**GPLv3**) và `liblc3` (**Apache-2.0**).
> - **Requires Bluetooth LE Audio earbuds** supporting Just-Works LE pairing and **LC3 48 kHz / 10 ms** frames (e.g. Creative Zen Air Plus). Classic Bluetooth (A2DP) headphones/speakers are not supported on ESP32-S3.
> - LE Audio playback on Sticky is compile-verified only and has not been hardware-tested prior to packaging.
> - Includes `arduino-espeak-ng` (**GPLv3**) and `liblc3` (**Apache-2.0**).

## Trước khi cập nhật / Before you update

1. **Sao lưu thẻ nhớ**, đặc biệt là thư mục ẩn `/.crosspoint/`.
   **Back up your microSD**, especially the hidden `/.crosspoint/` folder.
2. **Sau khi cập nhật**, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với ABI firmware mới.
   **After updating**, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack for the new ABI.

> **Lưu ý cập nhật OTA / OTA note:** sau khi bấm Cập nhật, màn hình có thể **đứng ở 0% khoảng 1 phút** (máy đang xoá vùng nhớ flash cũ) và nút bấm tạm không phản hồi. Đừng tắt hay reset máy — toàn bộ mất khoảng 2–3 phút.
> After tapping Update, the screen may **sit at 0% for about a minute** while the old slot is erased, and buttons won't respond. Don't power off or reset; the whole update takes about 2–3 minutes.

---

## Tiếng Việt

### Thay đổi trong v2.2.9
- **Đọc to sách EPUB (eSpeak-NG qua Bluetooth LE Audio)**: trong trình đọc EPUB, mở thanh công cụ **Thêm / Menu → Đọc to (TTS)** để nghe đọc toàn trang hiện tại và tự động lật trang sang trang/chương kế tiếp; hỗ trợ **Tùy chọn đọc to** để đổi giọng (`Tự động` theo ngôn ngữ sách / `VI` / `EN`), tốc độ (`130–250` từ/phút), âm lượng (`40%–100%` qua VCS) và chọn/ghép đôi tai nghe LE Audio; nhấn **Back** ngắn hoặc tắt trong menu để dừng.
- **Ứng dụng TTS (LE Audio) trong Kệ Apps**: mở **Apps → TTS (LE Audio)** để quét, ghép đôi, kết nối/quên tai nghe LE Audio, đọc câu mẫu tiếng Việt/Anh hoặc file `/tts.txt` trên thẻ nhớ; đã bỏ mã phát qua buzzer của v2.2.8.

### Bao gồm từ v2.2.7
- **Cân đối tỉ lệ & nét vẽ icon (`PET`, `Apps`, Home, Quick Settings, Settings)**, **hiển thị `README.md` plugin có định dạng**, font thẻ nhớ UI, ẩn mục theo hồ sơ, vùng chạm 3x3 và Thời Tiết.

## English

### Changes in v2.2.9
- **EPUB Read Aloud (eSpeak-NG over Bluetooth LE Audio)**: open **More / Reader Menu → Read Aloud** inside an EPUB to synthesize pages continuously and turn pages automatically across chapters; includes **Read Aloud Options** for voice (`Auto` from book metadata / `VI` / `EN`), speech rate (`130–250` WPM), live VCS volume (`40%–100%`), and LE Audio earbud pairing; short-press **Back** or toggle Read Aloud off to stop.
- **Standalone TTS (LE Audio) app**: under **Apps → TTS (LE Audio)** to scan, pair, connect/forget LE Audio earbuds, play VI/EN samples or `/tts.txt` from microSD; removed non-working v2.2.8 buzzer output.

### Included from v2.2.7
- **Balanced 1:1 UI icons (`PET`, `Apps`, Home, Quick Settings, Settings)**, **formatted plugin `README.md` viewer**, SD UI fonts, per-profile item hiding, 3x3 Touch Zones and redesigned Weather app.
