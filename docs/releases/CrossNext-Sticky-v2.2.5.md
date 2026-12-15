# CrossNext for Seeed reTerminal Sticky v2.2.5 (beta)

Bản beta **v2.2.5** bổ sung chọn **font từ thẻ nhớ cho giao diện UI**, **ẩn sách/ứng dụng/trò chơi theo từng hồ sơ**, mẫu vùng chạm **Chạm bất kỳ (Trang sau)**, cùng toàn bộ cải tiến Vùng chạm 3x3 và Thời Tiết từ bản beta v2.2.4.
**v2.2.5** (beta) adds **downloaded SD fonts for the interface UI**, **per-profile hiding for books, apps & games**, a **Tap Anywhere (Next)** touch-zone preset, and includes the 3x3 Touch Zone and Weather redesign from v2.2.4.

## Trước khi cập nhật / Before you update

1. **Sao lưu thẻ nhớ**, đặc biệt là thư mục ẩn `/.crosspoint/`.
   **Back up your microSD**, especially the hidden `/.crosspoint/` folder.
2. **Sau khi cập nhật**, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với ABI firmware mới.
   **After updating**, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack for the new ABI.

> **Lưu ý cập nhật OTA / OTA note:** sau khi bấm Cập nhật, màn hình có thể **đứng ở 0% khoảng 1 phút** (máy đang xoá vùng nhớ flash cũ) và nút bấm tạm không phản hồi. Đừng tắt hay reset máy — toàn bộ mất khoảng 2–3 phút.
> After tapping Update, the screen may **sit at 0% for about a minute** while the old slot is erased, and buttons won't respond. Don't power off or reset; the whole update takes about 2–3 minutes.

---

## Tiếng Việt

### Thay đổi trong v2.2.5
- **Chọn font thẻ nhớ cho giao diện UI**: các font tải về từ Kho font (hoặc chép vào `/fonts/` trên thẻ nhớ) nay chọn được làm font giao diện chung và font từng thành phần trong *Cài đặt → Giao diện* (*Font giao diện* / *Chỉnh font*).
- **Ẩn sách, ứng dụng và trò chơi theo từng hồ sơ**: nhấn giữ sách ở *Trang chủ*, *Thư viện*, *Tệp* hoặc *Bộ sưu tập* để ẩn riêng cho hồ sơ đang dùng; nhấn giữ mục trong *Ứng dụng & Trò chơi* để ẩn/hiện nhanh; quản lý và bỏ ẩn tại *Cài đặt → Thư viện → Sách đã ẩn*.
- **Mẫu Vùng chạm "Chạm bất kỳ (Trang sau)"**: thêm mẫu *Chạm bất kỳ (Trang sau)* trong *Cài đặt → Điều khiển → Vùng chạm → Mẫu có sẵn* (chạm bất kỳ đâu trên trang để sang trang sau, giữ vuốt để lật trang trước).

### Bao gồm từ bản beta v2.2.4
- **Vùng chạm 3x3 khi đọc sách** (*Cài đặt → Điều khiển → Vùng chạm*): tuỳ gán thao tác cho từng ô trên lưới 3x3 cùng các mẫu có sẵn.
- **Ứng dụng Thời Tiết (`weather.elf`) nâng cấp toàn diện**: sửa lỗi đè chữ, bộ icon vector e-ink, tab *24 Giờ & Chi tiết*, dải nhiệt độ `min / max` 5 ngày và tìm kiếm thành phố toàn cầu.

## English

### Changes in v2.2.5
- **SD fonts for the interface UI**: fonts installed from the Font Store (or `/fonts/` on the microSD) can now be selected as the menu/interface font and per-element overrides in *Settings → Interface / Display* (*Menu font* / *Presentation*).
- **Per-profile book, app & game hiding**: long-press any book in *Home*, *Library*, *Files*, or *Collections* to hide it for the active profile; long-press items in *Apps & Games* to hide or show them; manage hidden items in *Settings → Library → Hidden books*.
- **"Tap Anywhere (Next)" Touch Zone preset**: new preset in *Settings → Controls → Touch Zone → Presets* so tapping anywhere turns to the next page (keeps swipe enabled for previous page).

### Included from the v2.2.4 beta
- **3x3 Reading Touch Zones** (*Settings → Controls → Touch Zone*): customize tap actions per cell on a 3x3 grid with presets.
- **Weather App (`weather.elf`) redesign**: fixed hero overlap, crisp vector e-ink weather icons, *24H & Details* tab, 5-day `min / max` range bars, and global city search.
