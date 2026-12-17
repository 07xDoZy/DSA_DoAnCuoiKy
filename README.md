# Đồ án DSA: Thư viện / mượn tài liệu

Thành viên mượn và trả tài liệu. Nhân viên cần tra cứu nhanh, duyệt theo phạm vi, cơ chế đặt trước / xếp hàng chờ (hold/waitlist), và khái niệm "gần đây" hoặc "đang được quan tâm".

Học phần Cấu trúc Dữ liệu và Giải thuật (DASA230179). Ngôn ngữ: C++17.

## Cấu trúc project

| Thư mục | Tầng | Nội dung |
|---|---|---|
| `presentation/` | Giao diện | Menu: nhận input, hiển thị output |
| `core/` | DSA Core | Cấu trúc dữ liệu và chức năng MC1, MC2, YC3–YC5 |
| `persistence/` | Lưu trữ | Chỉ nạp và ghi dữ liệu, không trả lời truy vấn |
| `tests/` | | Test tự động |
| `docs/` | | Tài liệu và biên bản họp |

## Phân công

| | Họ tên | MSSV | Chức năng | File trong `core/` | Trạng thái |
|---|---|---|---|---|---|
| TV1 | | | MC1: tra cứu tài liệu theo mã | `tra_cuu` | Chưa làm |
| TV2 | | | MC2: phiếu mượn theo khoảng hạn trả | `han_tra` | Chưa làm |
| TV3 | | | YC3: đặt trước, hàng chờ | `dat_truoc` | Chưa làm |
| TV4 | | | YC4: tài liệu vừa mượn/trả | `gan_day` | Đã có code và test |
| TV5 | | | YC5: tài liệu được quan tâm nhất | `quan_tam` | Chưa làm |

YC3–YC5 là dự kiến, nội dung chính thức theo D2 sau khi nhóm họp.

## Cách chạy

Cần CMake và trình biên dịch C++17.

```
cmake -S . -B build
cmake --build build
```

Chạy `thu_vien` để mở menu, `chay_test` để chạy test. Hai chương trình nằm trong `build/Debug/` (Visual Studio) hoặc `build/` (g++).

## Quy tắc

1. Mỗi người làm trên nhánh của mình, tạo Pull Request để đưa vào `main`.
2. Phân tích Q1–Q4 xong mới code chức năng đó.
3. Viết test cho phần của mình: tạo `tests/test_<tên>.cpp` và gọi trong `tests/test_main.cpp`.
