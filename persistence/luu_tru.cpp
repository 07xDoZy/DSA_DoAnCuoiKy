#include "persistence/luu_tru.h"

#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>

#include "core/thu_vien.h"

namespace fs = std::filesystem;

std::vector<std::string> tach_csv(const std::string& dong) {
    std::vector<std::string> o(1);
    bool trong_ngoac = false;
    for (std::size_t i = 0; i < dong.size(); ++i) {
        const char c = dong[i];
        if (trong_ngoac) {
            if (c == '"' && i + 1 < dong.size() && dong[i + 1] == '"') {
                o.back() += '"';
                ++i;
            } else if (c == '"') {
                trong_ngoac = false;
            } else {
                o.back() += c;
            }
        } else if (c == '"') {
            trong_ngoac = true;
        } else if (c == ',') {
            o.emplace_back();
        } else if (c != '\r') {
            o.back() += c;
        }
    }
    return o;
}

std::string o_csv(const std::string& s) {
    if (s.find_first_of(",\"\n") == std::string::npos) {
        return s;
    }
    std::string kq = "\"";
    for (const char c : s) {
        kq += c;
        if (c == '"') {
            kq += '"';
        }
    }
    return kq + "\"";
}

namespace {

bool doc_so(const std::string& s, int& so) {
    if (s.empty()) {
        return false;
    }
    char* het = nullptr;
    errno = 0;
    const long v = std::strtol(s.c_str(), &het, 10);
    if (*het != '\0' || errno != 0 || v < 0 || v > 99999999) {
        return false;
    }
    so = static_cast<int>(v);
    return true;
}

const char* ly_do(KetQua k) {
    switch (k) {
        case KetQua::KhongCoTaiLieu: return "mã tài liệu không tồn tại";
        case KetQua::TrungMa: return "trùng mã";
        case KetQua::HetBan: return "nhiều phiếu chưa trả hơn số bản";
        case KetQua::DaTrongHangCho: return "đã có trong hàng chờ";
        default: return "dữ liệu sai";
    }
}

// Đọc từng dòng (bỏ dòng tiêu đề), xử lý bằng ham. Trả về false nếu không mở được file.
bool doc_file(const fs::path& tep, std::size_t so_cot, BaoCaoNap& bc,
              const std::function<KetQua(const std::vector<std::string>&)>& ham, std::size_t& dem) {
    std::ifstream vao(tep);
    if (!vao) {
        return false;
    }
    std::string dong;
    std::size_t so_dong = 0;
    while (std::getline(vao, dong)) {
        ++so_dong;
        if (so_dong == 1 || dong.empty() || dong == "\r") {
            continue;  // dòng tiêu đề hoặc dòng trống
        }
        const std::vector<std::string> o = tach_csv(dong);
        const KetQua k = o.size() == so_cot ? ham(o) : KetQua::DuLieuSai;
        if (k == KetQua::ThanhCong) {
            ++dem;
        } else {
            bc.loi.push_back(tep.filename().string() + " dòng " + std::to_string(so_dong) + ": " +
                             ly_do(k));
        }
    }
    return true;
}

}  // namespace

BaoCaoNap nap_du_lieu(const std::string& thu_muc, ThuVien& tv) {
    BaoCaoNap bc;
    const fs::path goc(thu_muc);
    bc.co_du_lieu = doc_file(goc / "tai_lieu.csv", 4, bc, [&](const std::vector<std::string>& o) {
        TaiLieu t;
        t.ma = o[0];
        t.ten = o[1];
        t.tac_gia = o[2];
        return doc_so(o[3], t.so_ban) ? tv.them_tai_lieu(t) : KetQua::DuLieuSai;
    }, bc.tai_lieu);
    if (!bc.co_du_lieu) {
        return bc;
    }
    doc_file(goc / "phieu_muon.csv", 6, bc, [&](const std::vector<std::string>& o) {
        PhieuMuon p;
        p.ma_phieu = o[0];
        p.ma_tai_lieu = o[1];
        p.ma_thanh_vien = o[2];
        const bool so_dung = doc_so(o[3], p.ngay_muon) && doc_so(o[4], p.han_tra) &&
                             doc_so(o[5], p.ngay_tra);
        return so_dung ? tv.nap_phieu(p) : KetQua::DuLieuSai;
    }, bc.phieu);
    doc_file(goc / "hang_cho.csv", 2, bc, [&](const std::vector<std::string>& o) {
        return tv.nap_hang_cho(o[0], o[1]);
    }, bc.hang_cho);
    tv.hoan_tat_nap();
    return bc;
}

bool luu_du_lieu(const std::string& thu_muc, const ThuVien& tv, std::string* loi) {
    const fs::path goc(thu_muc);
    std::error_code ec;
    fs::create_directories(goc, ec);

    // Ghi ra file tạm rồi mới thay file cũ, để lỡ hỏng giữa chừng vẫn còn bản cũ.
    auto ghi = [&](const char* ten, const std::function<void(std::ofstream&)>& noi_dung) {
        const fs::path tam = goc / (std::string(ten) + ".tmp");
        {
            std::ofstream ra(tam, std::ios::trunc);
            if (!ra) {
                return false;
            }
            noi_dung(ra);
            if (!ra) {
                return false;
            }
        }
        fs::rename(tam, goc / ten, ec);
        return !ec;
    };

    const bool ok =
        ghi("tai_lieu.csv", [&](std::ofstream& ra) {
            ra << "ma,ten,tac_gia,so_ban\n";
            tv.duyet_tai_lieu([&](const TaiLieu& t) {
                ra << o_csv(t.ma) << ',' << o_csv(t.ten) << ',' << o_csv(t.tac_gia) << ','
                   << t.so_ban << '\n';
            });
        }) &&
        ghi("phieu_muon.csv", [&](std::ofstream& ra) {
            ra << "ma_phieu,ma_tai_lieu,ma_thanh_vien,ngay_muon,han_tra,ngay_tra\n";
            tv.duyet_phieu([&](const PhieuMuon& p) {
                ra << o_csv(p.ma_phieu) << ',' << o_csv(p.ma_tai_lieu) << ','
                   << o_csv(p.ma_thanh_vien) << ',' << p.ngay_muon << ',' << p.han_tra << ','
                   << p.ngay_tra << '\n';
            });
        }) &&
        ghi("hang_cho.csv", [&](std::ofstream& ra) {
            ra << "ma_tai_lieu,ma_thanh_vien\n";
            tv.duyet_hang_cho([&](const std::string& ma, const std::vector<std::string>& ds) {
                for (const std::string& tv_ma : ds) {
                    ra << o_csv(ma) << ',' << o_csv(tv_ma) << '\n';
                }
            });
        });
    if (!ok && loi != nullptr) {
        *loi = "không ghi được vào thư mục " + thu_muc;
    }
    return ok;
}
