# CrossNext for EEGO Reader A4 v2.2.18 (Beta)

Bản beta **v2.2.18** (trên nền `v2.2.17`) sửa tính năng sửa highlight, bỏ nút Xong ở popup sau khi bôi đen, khôi phục thao tác kéo hai cạnh màn hình để chỉnh độ sáng/độ ấm đèn nền, và hiện thông báo khi thoát chế độ không cảm ứng.

**v2.2.18** (beta, on top of `v2.2.17`) fixes highlight editing handle drags, removes the Done button from the saved-highlight popup, restores side-edge dragging for frontlight brightness and warmth, and shows a toast when exiting No Touch mode.

> **Lưu ý khi thử bản Beta / Beta note:** Bật **Cài đặt → Hệ thống → Cập nhật Beta (Beta updates)** trước khi kiểm tra cập nhật. Trong khoảng ~1 phút đầu ở **0%** là máy đang xóa phân vùng OTA 8 MB (`esp_ota_begin()`), vui lòng chờ quá trình chạy tiếp. Sau khi cập nhật, vào Home và chọn **Cập nhật ngay** (cần Wi-Fi) để đồng bộ module và gói tiếng Việt.
> Turn on **Settings → System → Beta updates** before checking for updates. The first minute or so at **0%** is the 8 MB OTA slot being erased; please wait. After updating, accept the app update on Home (needs Wi-Fi) to sync modules and the Vietnamese pack.

---

## Tiếng Việt

### Có gì mới ở v2.2.18 (beta):
- **Sửa highlight kéo tay nắm dễ dàng hơn**: mở rộng vùng chạm của 2 tay nắm đầu/cuối và tự dời thanh nút `Lưu trích dẫn` xuống dưới khi đoạn highlight nằm sát mép trên trang.
- **Popup sau khi bôi đen gọn hơn**: bỏ nút **Xong**, chỉ giữ **Xóa** và **Sửa đoạn đánh dấu**; chạm ra ngoài popup tương đương với Xong.
- **Kéo 2 cạnh màn hình chỉnh đèn nền trên EEGO**: khôi phục thao tác kéo lên/xuống ở cạnh trái (mặc định chỉnh **Độ sáng**) và cạnh phải (mặc định chỉnh **Độ ấm**); tùy chỉnh lại được trong **Cài đặt → Điều khiển**.
- **Thông báo thoát chế độ không cảm ứng**: hiển thị thông báo nhỏ `"Đã thoát chặn cảm ứng"` trong 2 giây khi bật lại cảm ứng.

---

## English

### What's New in v2.2.18 (beta):
- **Highlight editing handle drag fix**: enlarged touch hit targets for the start/end handles and moved the `Save quote` bar below the selection when near the top of the page.
- **Streamlined saved-highlight popup**: removed the **Done** button (keeping **Delete** and **Edit highlight**); tapping outside dismisses the popup.
- **Side-edge frontlight drag on EEGO**: restored vertical drag on the left edge (default **Brightness**) and right edge (default **Warmth**), configurable in **Settings → Controls**.
- **No Touch exit notification**: displays a brief `"Touch unlocked"` toast for 2 seconds when exiting No Touch mode.
