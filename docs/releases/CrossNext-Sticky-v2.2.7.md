# CrossNext for Seeed reTerminal Sticky v2.2.7 (beta)

Bản beta **v2.2.7** tinh chỉnh lại độ đồng đều về **kích thước quang học và độ dày nét vẽ** của toàn bộ icon trên Home (sửa `PET` nhỏ hơn dãy icon và nét `Apps` bị dày), Cài đặt nhanh (`Plugins`, các ô `24×24`) và Cài đặt (`32×32`), đồng thời bao gồm toàn bộ cải tiến từ các bản beta v2.2.4–v2.2.6.
**v2.2.7** (beta) balances **optical sizing and stroke thickness** across Home (fixing `PET` being smaller than adjacent dock icons and `Apps` having heavier strokes), Quick Settings (`Plugins` and `24×24` tiles) and Settings (`32×32`), and includes all improvements from v2.2.4–v2.2.6.

## Trước khi cập nhật / Before you update

1. **Sao lưu thẻ nhớ**, đặc biệt là thư mục ẩn `/.crosspoint/`.
   **Back up your microSD**, especially the hidden `/.crosspoint/` folder.
2. **Sau khi cập nhật**, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với ABI firmware mới.
   **After updating**, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack for the new ABI.

> **Lưu ý cập nhật OTA / OTA note:** sau khi bấm Cập nhật, màn hình có thể **đứng ở 0% khoảng 1 phút** (máy đang xoá vùng nhớ flash cũ) và nút bấm tạm không phản hồi. Đừng tắt hay reset máy — toàn bộ mất khoảng 2–3 phút.
> After tapping Update, the screen may **sit at 0% for about a minute** while the old slot is erased, and buttons won't respond. Don't power off or reset; the whole update takes about 2–3 minutes.

---

## Tiếng Việt

### Thay đổi trong v2.2.7
- **Cân đối tỉ lệ & nét vẽ icon Home (`PET`, `Apps` và dock)**: sửa lỗi các shortcut từ Kệ (`PET` dùng `Paw32`) bị nhỏ trên thanh dock `40×40` bằng cách sinh thêm cỡ `40×40` / `48×48` theo kích thước ô; chuẩn hóa nét `1.75` (`VECTOR_THRESHOLD = 135`) và thu khung các icon vuông giúp `Apps`, `Stats`, `Settings`, `Games`, `Library`, `PET` đều nét và cân mắt hơn.
- **Cân đối icon Cài đặt nhanh & Cài đặt**: đồng bộ icon `Plugins` về cùng cỡ và độ nét với các ô `24×24` khác trên Cài đặt nhanh; đưa toàn bộ 8 mục danh mục chính ở Cài đặt (`32×32`) cùng các hàng cài đặt phụ (`Servers`, `Touch`, `Keyboard`, `Translate`, v.v.) về chung một biên lề quang học `22–26 px`.

### Bao gồm từ các bản beta v2.2.4 – v2.2.6
- **Hiển thị `README.md` plugin có định dạng**: render tiêu đề, chữ đậm/nghiêng, danh sách, bảng và khối mã gọn gàng khi xem hướng dẫn plugin.
- **Chọn font thẻ nhớ cho giao diện UI** và **ẩn sách/ứng dụng/trò chơi theo từng hồ sơ**.
- **Vùng chạm 3x3 & mẫu Chạm bất kỳ (Trang sau)** và **Ứng dụng Thời Tiết (`weather.elf`)** nâng cấp.

## English

### Changes in v2.2.7
- **Balanced Home dock icons (`PET`, `Apps` & shortcuts)**: added `40×40` / `48×48` variants (`navicons::forSize`) and wired Shelf shortcuts so `PET` and other pinned apps render at full `40×40` dock proportions; tuned vector stroke weight (`1.75`, `VECTOR_THRESHOLD = 135`) and optical framing so `Apps`, `Stats`, `Settings`, `Games`, `Library` and `PET` share consistent visual weight.
- **Balanced Quick Settings & Settings icons**: aligned Quick Settings `Plugins` with the rest of the `24×24` tiles and unified Settings Home (`32×32` `settingsrowart`) plus all settings submenu rows inside a consistent `22–26 px` optical box.

### Included from v2.2.4 – v2.2.6 beta
- **Formatted plugin `README.md` viewer**, **SD UI fonts**, **per-profile item hiding**, **3x3 Touch Zones & "Tap Anywhere (Next)" preset**, and the redesigned **Weather App (`weather.elf`)**.
