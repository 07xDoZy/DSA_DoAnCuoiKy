// Tầng Presentation: chỉ nhận input và hiển thị output.
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);  // hiển thị đúng tiếng Việt trên Windows
#endif
    std::cout << "Hệ thống thư viện / mượn tài liệu\n";
    std::cout << "Khung dự án đã chạy. Menu sẽ được thêm ở Ngày 2.\n";
    return 0;
}
