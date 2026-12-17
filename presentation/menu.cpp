#include "presentation/menu.h"

#include <ctime>
#include <istream>
#include <ostream>
#include <string>

#include "core/gan_day/danh_sach_gan_day.h"

namespace {

std::string cat_khoang_trang(const std::string& s) {
    const char* trang = " \t\r\n";
    const std::size_t dau = s.find_first_not_of(trang);
    if (dau == std::string::npos) {
        return "";
    }
    return s.substr(dau, s.find_last_not_of(trang) - dau + 1);
}

// Trả về false khi hết input.
bool doc_dong(std::istream& vao, std::ostream& ra, const std::string& loi_nhac, std::string& dong) {
    ra << loi_nhac << std::flush;
    if (!std::getline(vao, dong)) {
        return false;
    }
    dong = cat_khoang_trang(dong);
    return true;
}

std::string dinh_dang_gio(long long thoi_diem) {
    const std::time_t t = static_cast<std::time_t>(thoi_diem);
    std::tm lich{};
#ifdef _WIN32
    localtime_s(&lich, &t);
#else
    localtime_r(&t, &lich);
#endif
    char chu[32];
    std::strftime(chu, sizeof(chu), "%d/%m/%Y %H:%M:%S", &lich);
    return chu;
}

bool nhap_luot(std::istream& vao, std::ostream& ra, DanhSachGanDay& gan_day, ThaoTac thao_tac) {
    std::string ma;
    if (!doc_dong(vao, ra, "Mã tài liệu: ", ma)) {
        return false;
    }
    // Khi ghép MC1: kiểm tra mã có tồn tại trước khi ghi nhận.
    if (gan_day.ghi_nhan(ma, thao_tac, static_cast<long long>(std::time(nullptr)))) {
        ra << "Đã ghi nhận " << (thao_tac == ThaoTac::Muon ? "mượn " : "trả ") << ma << ".\n";
    } else {
        ra << "Mã tài liệu không được để trống.\n";
    }
    return true;
}

void hien_gan_day(std::ostream& ra, const DanhSachGanDay& gan_day) {
    const auto ds = gan_day.lay(gan_day.suc_chua());
    if (ds.empty()) {
        ra << "Chưa có lượt mượn/trả nào.\n";
        return;
    }
    ra << "Tài liệu vừa mượn/trả, mới nhất trước (tối đa " << gan_day.suc_chua() << "):\n";
    std::size_t stt = 1;
    for (const MucGanDay& m : ds) {
        ra << "  " << stt++ << ". " << m.ma_tai_lieu << " | "
           << (m.thao_tac == ThaoTac::Muon ? "Mượn" : "Trả") << " | "
           << dinh_dang_gio(m.thoi_diem) << "\n";
    }
}

}  // namespace

void chay_menu(std::istream& vao, std::ostream& ra, DanhSachGanDay& gan_day) {
    while (true) {
        ra << "\n===== THƯ VIỆN =====\n"
              "1. Ghi nhận mượn\n"
              "2. Ghi nhận trả\n"
              "3. Xem tài liệu vừa mượn/trả\n"
              "0. Thoát\n";
        std::string chon;
        if (!doc_dong(vao, ra, "Chọn: ", chon)) {
            break;
        }
        if (chon == "0") {
            break;
        }
        if (chon == "1" || chon == "2") {
            if (!nhap_luot(vao, ra, gan_day, chon == "1" ? ThaoTac::Muon : ThaoTac::Tra)) {
                break;
            }
        } else if (chon == "3") {
            hien_gan_day(ra, gan_day);
        } else {
            ra << "Lựa chọn không hợp lệ, hãy nhập 0, 1, 2 hoặc 3.\n";
        }
    }
    ra << "\nTạm biệt!\n";
}
