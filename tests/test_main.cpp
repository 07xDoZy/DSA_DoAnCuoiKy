// Khung tạm để chạy test YC4. TV5 thay bằng khung test chung của nhóm.
#include <iostream>

int test_gan_day();  // trả về số kiểm tra bị sai

int main() {
    const int sai = test_gan_day();
    std::cout << (sai == 0 ? "TAT CA TEST DAT\n" : "CO TEST BI SAI\n");
    return sai == 0 ? 0 : 1;
}
