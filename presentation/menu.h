// Menu dòng lệnh: chỉ đọc input, gọi core và in kết quả.
#pragma once

#include <iosfwd>

class DanhSachGanDay;

// Chạy đến khi người dùng chọn 0 hoặc hết input.
void chay_menu(std::istream& vao, std::ostream& ra, DanhSachGanDay& gan_day);
