// Test tầng lưu trữ: lưu rồi nạp lại phải ra đúng trạng thái; dòng hỏng bị bỏ qua.
#include <filesystem>
#include <fstream>
#include <string>

#include "core/thu_vien.h"
#include "persistence/luu_tru.h"
#include "tests/kiem_thu.h"

void test_luu_tru() {
    KIEM_TRA(tach_csv("a,\"b, c\",\"d \"\"x\"\"\",") == (std::vector<std::string>{"a", "b, c", "d \"x\"", ""}));
    KIEM_TRA(tach_csv(o_csv("Tên, có \"ngoặc\"")).front() == "Tên, có \"ngoặc\"");

    namespace fs = std::filesystem;
    const fs::path thu_muc = fs::temp_directory_path() / "thu_vien_dsa_test";
    fs::remove_all(thu_muc);

    ThuVien a;
    TaiLieu t;
    t.ma = "S1"; t.ten = "Cấu trúc, dữ liệu"; t.tac_gia = "A \"B\""; t.so_ban = 1;
    a.them_tai_lieu(t);
    t.ma = "S2"; t.so_ban = 2;
    a.them_tai_lieu(t);
    a.hoan_tat_nap();
    PhieuMuon p;
    a.muon("S1", "TV1", {20261201, 1}, &p);
    a.muon("S2", "TV2", {20261203, 2});
    a.dat_truoc("S1", "TV8");
    a.dat_truoc("S1", "TV9");
    KIEM_TRA(luu_du_lieu(thu_muc.string(), a));

    ThuVien b;
    const BaoCaoNap bc = nap_du_lieu(thu_muc.string(), b);
    KIEM_TRA(bc.co_du_lieu && bc.tai_lieu == 2 && bc.phieu == 2 && bc.hang_cho == 2 && bc.loi.empty());
    KIEM_TRA(b.tra_cuu("S1")->ten == "Cấu trúc, dữ liệu" && b.tra_cuu("S1")->tac_gia == "A \"B\"");
    KIEM_TRA(b.tra_cuu("S1")->so_ban_con == 0 && b.tra_cuu("S2")->so_ban_con == 1);
    KIEM_TRA(b.tra_cuu("S1")->luot_muon == 1);
    KIEM_TRA(b.hang_cho("S1") == (std::vector<std::string>{"TV8", "TV9"}));
    KIEM_TRA(b.phieu_trong_khoang(20261201, 20261231).size() == 2);
    KIEM_TRA(b.phieu_trong_khoang(20261215, 20261215).front()->ma_phieu == p.ma_phieu);

    // File có dòng hỏng: nạp phần đúng, báo dòng sai.
    {
        std::ofstream f(thu_muc / "phieu_muon.csv", std::ios::app);
        f << "P9,S404,TV1,20261201,20261215,0\n"     // tài liệu không tồn tại
          << "P10,S2,TV1,2026x,20261215,0\n"         // ngày sai
          << "P11,S2,TV1\n";                         // thiếu cột
    }
    ThuVien c;
    const BaoCaoNap bc2 = nap_du_lieu(thu_muc.string(), c);
    KIEM_TRA(bc2.phieu == 2 && bc2.loi.size() == 3);

    // Thư mục chưa có: bắt đầu rỗng, không lỗi.
    ThuVien d;
    KIEM_TRA(!nap_du_lieu((thu_muc / "khong_co").string(), d).co_du_lieu && d.so_tai_lieu() == 0);
    fs::remove_all(thu_muc);
}
