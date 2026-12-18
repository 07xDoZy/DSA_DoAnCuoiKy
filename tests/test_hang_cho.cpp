// Test YC3: đến trước phục vụ trước, không trùng, hủy ở mọi vị trí.
#include <string>
#include <utility>
#include <vector>

#include "core/hang_cho.h"
#include "tests/kiem_thu.h"

void test_hang_cho() {
    HangCho h;
    std::string ra;
    KIEM_TRA(h.rong() && !h.lay_ra(ra) && !h.huy("A"));
    KIEM_TRA(h.vao("A") && h.vao("B") && h.vao("C") && h.vao("D"));
    KIEM_TRA(!h.vao("B") && h.so_luong() == 4);  // đăng ký trùng
    KIEM_TRA(!h.vao(""));
    KIEM_TRA(h.huy("C"));                        // giữa hàng
    KIEM_TRA(h.danh_sach() == (std::vector<std::string>{"A", "B", "D"}));
    KIEM_TRA(h.huy("D"));                        // cuối hàng: con trỏ cuối phải lùi lại
    KIEM_TRA(h.vao("E") && h.danh_sach() == (std::vector<std::string>{"A", "B", "E"}));
    KIEM_TRA(h.huy("A"));                        // đầu hàng
    KIEM_TRA(h.lay_ra(ra) && ra == "B");
    KIEM_TRA(h.lay_ra(ra) && ra == "E" && h.rong());
    KIEM_TRA(h.vao("F") && h.danh_sach() == (std::vector<std::string>{"F"}));  // dùng lại sau khi rỗng
    KIEM_TRA(h.vao("A"));                        // người đã rời hàng được xếp lại

    HangCho chuyen(std::move(h));
    KIEM_TRA(h.rong() && chuyen.so_luong() == 2 && chuyen.co("F"));
    HangCho gan;
    gan.vao("X");
    gan = std::move(chuyen);
    KIEM_TRA(gan.danh_sach() == (std::vector<std::string>{"F", "A"}) && !gan.co("X"));
}
