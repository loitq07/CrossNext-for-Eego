# CrossNext for Seeed reTerminal Sticky v2.2.6 (beta)

Bản beta **v2.2.6** làm lại toàn bộ **hệ thống icon sắc nét 1:1** từ vector `24×24` chuẩn trên màn hình Home, Header, Cài đặt nhanh, Menu nguồn, Cài đặt, Kệ ứng dụng & Thư viện; bổ sung **hiển thị có định dạng cho `README.md` plugin**; cùng toàn bộ tính năng font thẻ nhớ UI, ẩn sách/app theo hồ sơ, Vùng chạm 3x3 và Thời Tiết từ các bản beta v2.2.4–v2.2.5.
**v2.2.6** (beta) overhauls the **UI icon system for crisp 1:1 pixel-perfect rendering** from clean `24×24` vectors across Home, Header, Quick Settings, Power Menu, Settings, Shelf & Library; adds **formatted Markdown rendering for plugin `README.md` guides**; and includes SD UI fonts, per-profile hiding, 3x3 Touch Zones and Weather from v2.2.4–v2.2.5.

## Trước khi cập nhật / Before you update

1. **Sao lưu thẻ nhớ**, đặc biệt là thư mục ẩn `/.crosspoint/`.
   **Back up your microSD**, especially the hidden `/.crosspoint/` folder.
2. **Sau khi cập nhật**, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với ABI firmware mới.
   **After updating**, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack for the new ABI.

> **Lưu ý cập nhật OTA / OTA note:** sau khi bấm Cập nhật, màn hình có thể **đứng ở 0% khoảng 1 phút** (máy đang xoá vùng nhớ flash cũ) và nút bấm tạm không phản hồi. Đừng tắt hay reset máy — toàn bộ mất khoảng 2–3 phút.
> After tapping Update, the screen may **sit at 0% for about a minute** while the old slot is erased, and buttons won't respond. Don't power off or reset; the whole update takes about 2–3 minutes.

---

## Tiếng Việt

### Thay đổi trong v2.2.6
- **Icon giao diện sắc nét 1:1 (pixel-perfect)**: thay thế toàn bộ SVG trace mờ/lệch bằng icon vector `24×24` chuẩn lưới pixel và rasterize đúng kích thước hiển thị (`20 / 24 / 32 / 40 / 48 px`, loại bỏ scale nearest-neighbor khi vẽ) trên *Trang chủ*, *Header*, *Cài đặt nhanh*, *Menu nguồn*, *Cài đặt*, *Kệ ứng dụng* và *Thư viện / Bộ sưu tập*.
- **Hiển thị `README.md` plugin có định dạng**: khi xem hướng dẫn plugin trong Kho ứng dụng, các tiêu đề, in đậm/nghiêng, danh sách lồng, trích dẫn, bảng và khối mã được chuyển sang HTML hiển thị gọn gàng thay vì văn bản thô.

### Bao gồm từ các bản beta v2.2.4 – v2.2.5
- **Chọn font thẻ nhớ cho giao diện UI**: font tải từ Kho font hoặc chép vào `/fonts/` dùng được làm Font giao diện và chỉnh từng mục trong *Cài đặt → Giao diện*.
- **Ẩn sách, ứng dụng & trò chơi theo từng hồ sơ**: nhấn giữ mục để ẩn riêng theo hồ sơ và quản lý tại *Cài đặt → Thư viện → Sách đã ẩn*.
- **Vùng chạm 3x3 & mẫu Chạm bất kỳ (Trang sau)** (*Cài đặt → Điều khiển → Vùng chạm*) và **Ứng dụng Thời Tiết (`weather.elf`)** nâng cấp toàn diện.

## English

### Changes in v2.2.6
- **Pixel-perfect 1:1 UI icons**: replaced screenshot-traced SVGs with clean pixel-grid `24×24` vector sources rasterized directly at exact display sizes (`20 / 24 / 32 / 40 / 48 px`, eliminating runtime nearest-neighbor scaling) across *Home*, *Header*, *Quick Settings*, *Power Menu*, *Settings*, *Shelf*, *Library*, and *Collections*.
- **Formatted plugin `README.md` viewer**: renders Markdown headings, bold/italic, nested lists, quotes, tables, links and code blocks with proper formatting instead of raw syntax when viewing plugin guides.

### Included from v2.2.4 – v2.2.5 beta
- **SD fonts for the interface UI**: `/fonts/` families selectable as Menu font and per-element overrides in *Settings → Interface / Display*.
- **Per-profile book, app & game hiding**: long-press to hide items per profile and manage them in *Settings → Library → Hidden books*.
- **3x3 Reading Touch Zones & "Tap Anywhere (Next)" preset** (*Settings → Controls → Touch Zone*) and the redesigned **Weather App (`weather.elf`)**.
