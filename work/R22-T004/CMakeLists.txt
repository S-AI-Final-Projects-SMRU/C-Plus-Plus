cmake_minimum_required(VERSION 3.22)
project(R22_T004_Digit_Count_Check LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wno-register -Werror=vla)
endif()

set(R22_T004_SOURCE
    "${CMAKE_CURRENT_LIST_DIR}/../../math/finding_number_of_digits_in_a_number.cpp"
    CACHE FILEPATH "Implementation source exercised by this check")

add_executable(digit_count_check check.cpp)
target_compile_definitions(digit_count_check PRIVATE
    R22_T004_SOURCE="${R22_T004_SOURCE}")
