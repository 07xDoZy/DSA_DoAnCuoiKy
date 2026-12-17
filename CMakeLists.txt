cmake_minimum_required(VERSION 3.16)
project(ThuVienDSA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Dùng được: #include "core/gan_day/ten_file.h"
include_directories(${CMAKE_SOURCE_DIR})
if(MSVC)
  add_compile_options(/W4 /utf-8)
else()
  add_compile_options(-Wall -Wextra)
endif()

# File .cpp mới được tự nhận, không cần sửa file này
file(GLOB_RECURSE THU_VIEN_SRC CONFIGURE_DEPENDS core/*.cpp persistence/*.cpp)
if(THU_VIEN_SRC)
  add_library(thu_vien_lib STATIC ${THU_VIEN_SRC})
endif()

# Chỉ tạo chương trình khi thư mục đã có file .cpp
function(them_chuong_trinh ten thu_muc)
  file(GLOB_RECURSE src CONFIGURE_DEPENDS ${thu_muc}/*.cpp)
  if(src)
    add_executable(${ten} ${src})
    if(TARGET thu_vien_lib)
      target_link_libraries(${ten} PRIVATE thu_vien_lib)
    endif()
  endif()
endfunction()

them_chuong_trinh(thu_vien presentation)
them_chuong_trinh(sinh_du_lieu data/sinh_du_lieu)
them_chuong_trinh(do_hieu_nang benchmark)
them_chuong_trinh(chay_test tests)

enable_testing()
if(TARGET chay_test)
  add_test(NAME chay_test COMMAND chay_test)
endif()
