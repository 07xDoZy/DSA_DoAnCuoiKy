# Đồ án DSA: Thư viện / mượn tài liệu

Thành viên mượn và trả tài liệu. Nhân viên cần tra cứu nhanh, duyệt theo phạm vi, cơ chế đặt trước / xếp hàng chờ (hold/waitlist), và khái niệm "gần đây" hoặc "đang được quan tâm".

Học phần Cấu trúc Dữ liệu và Giải thuật (DASA230179). Ngôn ngữ: C++17.

## Thành viên

| | Họ tên | MSSV | Phụ trách |
|---|---|---|---|
| TV1 | | | MC1: tra cứu tài liệu theo mã |
| TV2 | | | MC2: phiếu mượn theo khoảng hạn trả |
| TV3 | | | YC3: đặt trước và hàng chờ |
| TV4 | | | YC4: tài liệu vừa được mượn/trả |
| TV5 | | | YC5: tài liệu đang được quan tâm |

> YC3–YC5 là dự kiến, nội dung chính thức theo tài liệu D2 sau khi nhóm họp.

## Kiến trúc 3 tầng

| Tầng | Thư mục | Được làm | Không được làm |
|---|---|---|---|
| Presentation | `presentation/` | Nhận input, hiển thị output | Chứa logic cấu trúc dữ liệu |
| DSA Core | `core/` | Thực thi MC1, MC2, YC3–YC5 | Nhận input, in ra màn hình, đọc/ghi file |
| Persistence | `persistence/` | Nạp khi khởi động, ghi khi lưu/tắt | Trả lời truy vấn thay cho Core |

Các thư mục khác: `data/sinh_du_lieu/` (dữ liệu giả lập), `tests/` (test tự động), `benchmark/` (đo hiệu năng), `docs/` (tài liệu và biên bản họp). Mỗi thư mục có README ghi người phụ trách.

## Cách chạy

Cần trình biên dịch C++17 và CMake 3.16 trở lên.

**Bằng VS Code:** cài tiện ích C/C++ và CMake Tools, mở thư mục dự án, nhấn `Ctrl+Shift+P`, chạy `CMake: Configure` và chọn bộ biên dịch 64-bit (amd64). Sau đó nhấn `F7` để biên dịch, `Shift+F5` để chạy.

**Bằng dòng lệnh:**

```
cmake -S . -B build
cmake --build build --config Release
```

Chương trình là `build/thu_vien.exe`, hoặc `build/Release/thu_vien.exe` nếu dùng Visual Studio.

**Nếu Windows chặn chạy file `.exe` (Smart App Control):** chạy trong Ubuntu (WSL) có sẵn `g++` và `cmake`. Mở terminal ở thư mục dự án, gõ `wsl`, rồi:

```
cmake -S . -B build-linux
cmake --build build-linux
./build-linux/thu_vien
./build-linux/chay_test
```

File `.cpp` mới đặt đúng thư mục sẽ được tự biên dịch, không cần sửa `CMakeLists.txt`.

## Quy tắc làm việc

1. Không push thẳng code vào `main`: push lên nhánh của mình rồi tạo Pull Request.
2. Mỗi Pull Request cần một người duyệt và phải biên dịch được, test phải chạy qua.
3. Mỗi người commit bằng tài khoản của mình. Ghi rõ chức năng, ví dụ: `YC4: giới hạn N tài liệu`.
4. Phân tích Q1–Q4 xong mới code chức năng đó.
