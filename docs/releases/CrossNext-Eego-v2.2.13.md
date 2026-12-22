# CrossNext for EEGO Reader A4 v2.2.13 (Beta)

## Tiếng Việt

### Có gì mới ở v2.2.13 (beta):
- **Highlight tự lưu kiểu Plato trên màn hình cảm ứng (`ClipSelectionActivity`, `EpubReaderActivity`, `MappedInputManager`, `ClippingsManager`)**:
  - Giữ ngón lên một chữ rồi kéo luôn sang các chữ khác trong một thao tác liền mạch (không cần nhấc tay giữa chừng).
  - Nhấc tay khi chọn từ **2 chữ trở lên**: highlight được lưu ngay vào sách và ghi vào `/My Clippings.txt`, rồi hiện menu **Đã lưu trích dẫn** với **Xóa** (hoàn tác cả trong sách lẫn phần vừa ghi ở cuối `My Clippings.txt`), **Sửa đoạn đánh dấu** và **Xong**.
  - **Không xung đột với Dịch / Định nghĩa**: giữ rồi nhấc trên **1 chữ** (kèm vùng đệm `14 px` tránh rung tay khi giữ) vẫn mở thanh **Dịch / Định nghĩa** như cũ và không tự lưu; giữ lên khoảng trắng sẽ nuốt nhả chạm để không nhảy trang nhầm.
- Bao gồm toàn bộ cải tiến ở v2.2.11 (beta): sửa lỗi pin nhảy 100% ở Đồng hồ chấm và khi mở lại Home.

> **Lưu ý khi thử bản Beta:** Bật **Cài đặt → Hệ thống → Cập nhật Beta (Beta updates)** trước khi kiểm tra cập nhật. Trong khoảng ~1 phút đầu ở **0%** là máy đang xóa phân vùng OTA 8 MB (`esp_ota_begin()`), vui lòng chờ quá trình chạy tiếp.

---

## English

### What's New in v2.2.13 (beta):
- **Plato-style hold-drag-lift auto-save highlights (`ClipSelectionActivity`, `EpubReaderActivity`, `MappedInputManager`, `ClippingsManager`)**:
  - Hold on a word and drag continuously in a single gesture without lifting first (`wasScreenLongPressKeepContact`).
  - Lifting off a multi-word selection (**2+ words**) saves the highlight immediately to both the book and `/My Clippings.txt`, then opens a follow-up **Clipping Saved** popup with **Delete** (undoes both the saved clipping and the `/My Clippings.txt` tail append if untouched), **Edit**, and **Done**.
  - **Single-word Translate / Define preserved**: holding and lifting on a single word (protected by a `14 px` hold deadzone) still opens the **Translate / Define** action bar without auto-saving; holding on blank space swallows the release so it never triggers an accidental page tap.
- Includes all v2.2.11 (beta) fixes for ADC battery stability across Dot Clock sleep and Home wake.
