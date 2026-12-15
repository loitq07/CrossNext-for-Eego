# CrossNext for Seeed reTerminal Sticky v2.2.4 (beta)

Bản beta **v2.2.4** bổ sung tuỳ chỉnh **Vùng chạm 3x3** khi đọc sách (kiểu Boox) và thiết kế lại hoàn toàn ứng dụng **Thời Tiết** trên App Store.
**v2.2.4** (beta) adds Boox-style **3x3 Touch Zone** customization for reading and a full redesign of the **Weather** App Store module.

## Trước khi cập nhật / Before you update

1. **Sao lưu thẻ nhớ**, đặc biệt là thư mục ẩn `/.crosspoint/`.
   **Back up your microSD**, especially the hidden `/.crosspoint/` folder.
2. **Sau khi cập nhật**, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt khớp với ABI firmware mới.
   **After updating**, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack for the new ABI.

> **Lưu ý cập nhật OTA / OTA note:** sau khi bấm Cập nhật, màn hình có thể **đứng ở 0% khoảng 1 phút** (máy đang xoá vùng nhớ flash cũ) và nút bấm tạm không phản hồi. Đừng tắt hay reset máy — toàn bộ mất khoảng 2–3 phút.
> After tapping Update, the screen may **sit at 0% for about a minute** while the old slot is erased, and buttons won't respond. Don't power off or reset; the whole update takes about 2–3 minutes.

---

## Tiếng Việt

### Thay đổi trong v2.2.4
- **Vùng chạm 3x3 khi đọc sách** (*Cài đặt → Điều khiển → Vùng chạm*): tự gán thao tác cho từng ô trong lưới 3x3 (Trang sau, Trang trước, Chương sau, Chương trước, Menu, Không thao tác) cùng các mẫu sẵn có (*Mặc định*, *Một tay trái*, *Một tay phải*, *Trên / Dưới*, *Xóa tất cả*).
- **Ứng dụng Thời Tiết (`weather.elf`) — Sửa lỗi hiển thị & nâng cấp toàn diện**:
  - Sửa triệt để lỗi chữ nhiệt độ cỡ lớn đè lên mô tả và dòng cảm giác trong thẻ chính; căn giữa chuẩn tất cả nút và thêm ký hiệu độ `°`.
  - Thêm bộ icon thời tiết vector e-ink (nắng, trăng đêm, mây, sương mù, mưa, tuyết, dông bão) cho thẻ chính và từng mốc dự báo.
  - Thêm tab **24 Giờ & Chi tiết**: dự báo 24 giờ theo từng mốc 4 tiếng (nhiệt độ, icon ngày/đêm, `% mưa`) cùng bảng Mặt trời mọc/lặn, Khả năng mưa, Chỉ số UV cao nhất và Áp suất khí quyển.
  - Bổ sung thanh dải nhiệt độ `min / max` và `% mưa` trong bảng dự báo 5 ngày, kèm tên thứ dễ đọc (`Hôm nay`, `T4 16/12`...).
  - Hỗ trợ **tìm kiếm bất kỳ thành phố nào trên thế giới** (Open-Meteo Geocoding), lưu danh sách thành phố tuỳ chỉnh, xoá thành phố và cache riêng theo từng thành phố.

## English

### Changes in v2.2.4
- **3x3 Reading Touch Zones** (*Settings → Controls → Touch Zone*): assign actions per cell on a 3x3 tap grid (Next Page, Previous Page, Next Chapter, Previous Chapter, Menu, No Action) with presets (*Default*, *One-handed Left*, *One-handed Right*, *Top / Bottom*, *Clear All*).
- **Weather App (`weather.elf`) — Layout fixes & full upgrade**:
  - Fixed the hero temperature text overlapping the weather condition and feels-like line; aligned all controls using ink bounds and added `°` degree symbols throughout.
  - Added crisp vector e-ink weather icons (sun, crescent moon, clouds, fog, rain, showers, snow, thunderstorm) across hero and forecast views.
  - Added a **24H & Details** tab: 24-hour forecast in 4-hour steps (temperature, day/night icon, rain chance) plus Sunrise/Sunset, Rain Chance, UV Max, and Atmospheric Pressure.
  - Enhanced the 5-day forecast with readable weekdays (`Today`, `Wed 16/12`...), rain probability, and relative `min / max` temperature range bars.
  - Added global **city search** (Open-Meteo Geocoding API), persistent saved city list with delete support, and per-city offline caching.
