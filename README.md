# PGM Image Processor (`pgm_processor`)

Chương trình xử lý ảnh xám định dạng **PGM (P2 - ASCII)** được viết bằng ngôn ngữ **C (chuẩn C11)**. Dự án hỗ trợ đọc, ghi và thực hiện các thao tác xử lý ảnh cơ bản thông qua giao diện dòng lệnh (CLI).

## Cấu trúc thư mục

```text
pgm_processor/
├── main.c                  # Chương trình chính xử lý tham số dòng lệnh và luồng thực thi
├── pgm_io.h / pgm_io.c     # Các hàm đọc và ghi file ảnh định dạng PGM (P2 ASCII)
├── image_ops.h / image_ops.c # Các hàm xử lý ma trận điểm ảnh
├── sample.pgm              # File ảnh mẫu (4x4) để kiểm thử nhanh
├── anh1.pgm                # File ảnh đầu vào mẫu
├── anh_sau_khi_xu_ly.pgm   # File ảnh đầu ra mẫu sau khi xử lý
└── .gitignore              # Cấu hình bỏ qua các file biên dịch (*.exe, *.o, *.out, .vscode/)
