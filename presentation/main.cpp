// Tầng Presentation: chỉ nhận input và hiển thị output.
#include <iostream>

#include "core/gan_day/danh_sach_gan_day.h"
#include "presentation/menu.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {
// N của YC4, theo đề xuất trong D2. Đổi ở đây khi nhóm chốt.
constexpr std::size_t SO_TAI_LIEU_GAN_DAY = 20;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // hiển thị đúng tiếng Việt trên Windows
#endif
    DanhSachGanDay gan_day(SO_TAI_LIEU_GAN_DAY);
    chay_menu(std::cin, std::cout, gan_day);
    return 0;
}
