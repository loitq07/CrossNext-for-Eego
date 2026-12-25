# CrossNext for EEGO Reader A4 v2.2.15 (Beta)

## Tiếng Việt

### Có gì mới ở v2.2.15 (beta):
- **Lật trang có khử răng cưa ổn định hơn**: khi RAM trong bị đầy hoặc phân mảnh, trình đọc EPUB dựng cả hai lớp xám trong PSRAM, song song với lúc màn hình đang làm mới.
- **Ít bóng mờ hơn**: danh sách tự làm sạch màn hình sau mỗi 8 lần vẽ (trước là 15), Home sau mỗi 6 lần (trước là 10). Khi đọc, máy cài mới làm mới sau mỗi 10 trang (trước là 15); máy đang dùng giữ giá trị đã lưu, đổi được trong Cài đặt.
- **Phản hồi nhanh hơn**: trang kế tiếp được chuẩn bị sớm hơn, và máy chờ 1,5 giây không thao tác mới giảm xung nhịp (trước là 0,3 giây).
- **Thêm cỡ chữ 20, 22 và 24 pt**: dùng được với font vector và font bitmap trên thẻ nhớ có sẵn các cỡ này. Bộ font bitmap mặc định vẫn tối đa 18 pt.
- **Trang Truyền file trên web**: hiện lại ô chọn file và thư mục, ô Chọn tất cả cập nhật đúng theo các mục đã chọn.
- Bao gồm toàn bộ cải tiến ở v2.2.13 (beta): highlight tự lưu kiểu Plato.

> **Lưu ý khi thử bản Beta:** Bật **Cài đặt → Hệ thống → Cập nhật Beta (Beta updates)** trước khi kiểm tra cập nhật. Trong khoảng ~1 phút đầu ở **0%** là máy đang xóa phân vùng OTA 8 MB, vui lòng chờ quá trình chạy tiếp. Sau khi cập nhật, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt.

---

## English

### What's New in v2.2.15 (beta):
- **Steadier anti-aliased page turns**: when internal RAM is full or fragmented, the EPUB reader now builds both gray layers in PSRAM while the panel is refreshing.
- **Less ghosting**: lists do a clean refresh every 8 paints (was 15) and Home every 6 (was 10). New installs refresh every 10 pages while reading (was 15); existing devices keep their saved value, which you can change in Settings.
- **Faster response**: the next page is prepared sooner, and the CPU slows down after 1.5 seconds idle instead of 0.3.
- **New 20, 22 and 24 pt font sizes**: available for vector fonts and for microSD bitmap fonts that include those sizes. The bundled bitmap fonts still stop at 18 pt.
- **Web File Transfer page**: file and folder checkboxes are back, and Select all follows the current selection.
- Includes everything in v2.2.13 (beta): Plato-style auto-save highlights.

> **Beta note:** turn on **Settings → System → Beta updates** before checking for updates. The first minute or so at **0%** is the 8 MB OTA slot being erased; please wait. After updating, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack.
