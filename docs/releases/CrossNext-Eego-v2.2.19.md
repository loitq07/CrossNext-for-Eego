# CrossNext for EEGO Reader A4 v2.2.19 (Beta)

Bản beta **v2.2.19** (trên nền `v2.2.18`) bổ sung thanh trượt tiến độ đọc kiểu Kobo để kéo nhảy nhanh tới trang/vị trí trong sách EPUB và XTC (kèm chấm đánh dấu vị trí gốc và nút quay lại trang cũ), đồng thời làm gọn thanh trượt độ sáng và độ ấm ở Quick Settings thành một hàng.

**v2.2.19** (beta, on top of `v2.2.18`) adds a Kobo-style reading progress slider for quick page/position scrubbing in EPUB and XTC books (with an origin marker dot and a one-tap return link), and compacts the Quick Settings brightness and warmth sliders into single rows.

> **Lưu ý khi thử bản Beta / Beta note:** Bật **Cài đặt → Hệ thống → Cập nhật Beta (Beta updates)** trước khi kiểm tra cập nhật. Trong khoảng ~1 phút đầu ở **0%** là máy đang xóa phân vùng OTA 8 MB (`esp_ota_begin()`), vui lòng chờ quá trình chạy tiếp. Sau khi cập nhật, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt.
> Turn on **Settings → System → Beta updates** before checking for updates. The first minute or so at **0%** is the 8 MB OTA slot being erased; please wait. After updating, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack.

---

## Tiếng Việt

### Có gì mới ở v2.2.19 (beta):
- **Thanh trượt tiến độ đọc kiểu Kobo (EPUB & XTC)**: khi mở menu đọc sách, thanh bar gọn hiện ở mép dưới mà không che phần nội dung trang phía trên.
  - Kéo hoặc chạm trực tiếp trên thanh trượt để nhảy nhanh tới vị trí bất kỳ (hiển thị xem trước `%` và tên chương khi kéo).
  - Sau khi nhảy sang trang khác, thanh trượt hiển thị **chấm đen tại vị trí xuất phát** và nút **Về trang X / Về X%** ở góc trên phải để quay lại chỉ với một chạm.
  - Nút **|<** / **>|** chuyển nhanh chương trước/sau, hàng dưới truy cập nhanh **Mục lục**, **Cỡ chữ/Giao diện**, **Tìm kiếm** (EPUB) và **Thêm**.
- **Thanh trượt đèn nền 1 hàng ở Quick Settings**: gộp biểu tượng độ sáng / độ ấm cùng nút `-` / `+` và thanh kéo vào một hàng gọn hơn.
- **Bao gồm các sửa lỗi từ v2.2.18 (beta)**: kéo tay nắm sửa highlight nhạy hơn, popup highlight gọn không cần nút Xong, kéo 2 cạnh chỉnh độ sáng/độ ấm, và thông báo `"Đã thoát chặn cảm ứng"`.

---

## English

### What's New in v2.2.19 (beta):
- **Kobo-style reading progress slider (EPUB & XTC)**: opening the reader menu now brings up a compact bottom bar that keeps the book page visible above it.
  - Drag or tap along the track to scrub to any position in the book (showing live `%` and chapter preview while dragging).
  - After jumping away, the track keeps a **black marker dot at your starting position** along with a **Back to page X / Back to X%** button for one-tap return.
  - Includes **|<** / **>|** chapter step buttons and quick bottom shortcuts to **Contents**, **Text/Layout**, **Search** (EPUB), and **More**.
- **Single-row Quick Settings sliders**: compacted brightness and warmth controls into a single row with `-` / `+` icon buttons and slider track.
- **Includes all fixes from v2.2.18 (beta)**: easier highlight handle dragging, streamlined post-highlight popup, side-edge frontlight drag, and `"Touch unlocked"` toast.
