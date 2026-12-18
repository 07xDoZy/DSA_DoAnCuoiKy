// Tầng lưu trữ (TV3): CHỈ nạp file CSV vào bộ nhớ khi khởi động và ghi ra khi lưu.
// Không trả lời truy vấn nào: mọi truy vấn chạy trên cấu trúc trong ThuVien.
//
// Ba file trong thư mục dữ liệu:
//   tai_lieu.csv   ma,ten,tac_gia,so_ban
//   phieu_muon.csv ma_phieu,ma_tai_lieu,ma_thanh_vien,ngay_muon,han_tra,ngay_tra (ngày yyyymmdd, 0 = chưa trả)
//   hang_cho.csv   ma_tai_lieu,ma_thanh_vien (theo thứ tự trong hàng)
#pragma once

#include <cstddef>
#include <string>
#include <vector>

class ThuVien;

struct BaoCaoNap {
    bool co_du_lieu = false;  // false: chưa có file, bắt đầu với thư viện rỗng
    std::size_t tai_lieu = 0, phieu = 0, hang_cho = 0;
    std::vector<std::string> loi;  // dòng bị bỏ qua và lý do
};

BaoCaoNap nap_du_lieu(const std::string& thu_muc, ThuVien& tv);
bool luu_du_lieu(const std::string& thu_muc, const ThuVien& tv, std::string* loi = nullptr);

// Dùng chung: tách một dòng CSV (có hỗ trợ dấu ngoặc kép) và viết một ô CSV.
std::vector<std::string> tach_csv(const std::string& dong);
std::string o_csv(const std::string& s);
