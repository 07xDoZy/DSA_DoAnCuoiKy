// YC3 (TV3): hàng chờ đặt trước của MỘT tài liệu, đến trước phục vụ trước.
// Cài đặt: hàng đợi bằng danh sách liên kết đơn có con trỏ cuối (Chương 7).
//
// - Vào cuối hàng: O(L) vì phải kiểm tra người này đã có trong hàng chưa.
// - Lấy người đầu hàng: O(1).
// - Hủy chỗ ở giữa hàng: O(L). L là số người chờ một cuốn, thường rất nhỏ.
#pragma once

#include <cstddef>
#include <string>
#include <vector>

class HangCho {
public:
    HangCho() = default;
    ~HangCho();

    HangCho(const HangCho&) = delete;
    HangCho& operator=(const HangCho&) = delete;
    HangCho(HangCho&& khac) noexcept;
    HangCho& operator=(HangCho&& khac) noexcept;

    bool vao(const std::string& ma_thanh_vien);     // false nếu đã có trong hàng
    bool huy(const std::string& ma_thanh_vien);     // false nếu không có trong hàng
    bool lay_ra(std::string& ma_thanh_vien);        // false nếu hàng rỗng
    bool co(const std::string& ma_thanh_vien) const;

    std::size_t so_luong() const { return so_luong_; }
    bool rong() const { return so_luong_ == 0; }
    std::vector<std::string> danh_sach() const;  // từ đầu đến cuối hàng

private:
    struct Nut {
        std::string ma;
        Nut* sau;
    };

    void xoa_het();

    Nut* dau_ = nullptr;
    Nut* cuoi_ = nullptr;
    std::size_t so_luong_ = 0;
};
