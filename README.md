# Hệ Thống Quản Lý Bán Hàng

## 📋 Giới thiệu

Hệ thống quản lý bán hàng được phát triển bằng ngôn ngữ C, giúp quản lý toàn diện các hoạt động bán hàng thông qua 3 file nhị phân chính:
- `MH.BIN` - Quản lý mặt hàng
- `HD.BIN` - Quản lý hóa đơn  
- `CTDH.BIN` - Quản lý chi tiết đơn hàng

## ✨ Tính năng chính

### 🛍️ Quản lý Mặt hàng
- **Thêm mặt hàng mới** với kiểm tra trùng mã
- **Sửa thông tin mặt hàng** (tên, đơn vị, giá, số lượng)
- **Xóa mặt hàng** khỏi hệ thống
- **Nhập thêm hàng** cho mặt hàng đã tồn tại
- Hiển thị danh sách mặt hàng

### 🧾 Quản lý Hóa đơn
- **Tạo hóa đơn mới** với số hóa đơn tự động
- **Chỉnh sửa hóa đơn** (ngày, chiết khấu)
- **Xóa hóa đơn** (kiểm tra ràng buộc với chi tiết đơn hàng)
- Hiển thị danh sách hóa đơn

### 📦 Quản lý Chi tiết Đơn hàng
- **Thêm chi tiết đơn hàng** với kiểm tra tồn kho
- **Sửa số lượng** mặt hàng trong đơn
- **Xóa chi tiết đơn hàng**
- Tự động **cập nhật tồn kho** và **tính toán tổng tiền**

### 🔍 Tìm kiếm & Thống kê
- **Tìm kiếm mặt hàng** theo mã
- **Tìm kiếm hóa đơn** và hiển thị chi tiết
- **Hiển thị hóa đơn đầy đủ** theo định dạng chuẩn
- **Thống kê doanh thu** theo Ngày/Tháng/Năm

## 🛠️ Công nghệ sử dụng

- **Ngôn ngữ**: C
- **Lưu trữ**: File nhị phân (.BIN)
- **Ghi log**: File văn bản (.TXT)

## 📁 Cấu trúc File

```
project/
├── MH.BIN          # Dữ liệu mặt hàng
├── HD.BIN          # Dữ liệu hóa đơn
├── CTDH.BIN        # Dữ liệu chi tiết đơn hàng
├── program_log.txt # Nhật ký hoạt động
└── source_code.c   # Mã nguồn chương trình
```

## 🎯 Đặc điểm nổi bật

### ✅ Đảm bảo Toàn vẹn Dữ liệu
- Kiểm tra ràng buộc khóa chính, khóa ngoại
- Tự động cập nhật dữ liệu liên quan
- Ngăn chặn xung đột dữ liệu

### 🎮 Giao diện Thân thiện
- Menu điều khiển bằng phím chức năng
- Kiểm tra lỗi nhập liệu chặt chẽ
- Hiển thị thông tin rõ ràng, định dạng đẹp

### 📊 Báo cáo Đầy đủ
- In hóa đơn theo mẫu chuẩn
- Thống kê doanh thu chi tiết
- Ghi log toàn bộ hoạt động

## 🚀 Hướng dẫn Sử dụng

1. **Biên dịch chương trình**:
   ```bash
   gcc -o sales_management source_code.c
   ```

2. **Chạy chương trình**:
   ```bash
   ./sales_management
   ```

3. **Tương tác** qua menu chính với các lựa chọn:
   - Quản lý Mặt hàng (1)
   - Quản lý Hóa đơn (2) 
   - Quản lý Chi tiết Đơn hàng (3)
   - Tìm kiếm Thông tin (4)
   - Thống kê Doanh thu (5)

## 📝 Kiến trúc Chương trình

Chương trình được thiết kế theo phương pháp **tinh chỉnh dần**, chia thành các module độc lập:

- **Module Quản lý Mặt hàng**: Xử lý CRUD mặt hàng
- **Module Quản lý Hóa đơn**: Quản lý hóa đơn và tính toán
- **Module Chi tiết Đơn hàng**: Kết nối mặt hàng và hóa đơn
- **Module Tìm kiếm & Thống kê**: Báo cáo và tra cứu
