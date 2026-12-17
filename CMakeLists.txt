cmake_minimum_required(VERSION 3.16)
project(ThuVienDSA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra)
endif()
include_directories(${CMAKE_SOURCE_DIR})

# File .cpp mới trong các thư mục này được tự nhận
file(GLOB LOI CONFIGURE_DEPENDS core/*.cpp persistence/*.cpp)
file(GLOB GIAO_DIEN CONFIGURE_DEPENDS presentation/*.cpp)
file(GLOB KIEM_THU CONFIGURE_DEPENDS tests/*.cpp)

add_executable(thu_vien ${GIAO_DIEN} ${LOI})   # chương trình chính
add_executable(chay_test ${KIEM_THU} ${LOI})   # chạy test
