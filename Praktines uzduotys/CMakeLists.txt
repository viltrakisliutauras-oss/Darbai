cmake_minimum_required(VERSION 4.3)
project(Praktines_uzduotys)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
elseif(MINGW OR CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
endif()

add_executable(Praktines_uzduotys "1Praktine uzduotis.cpp")
add_executable(Praktines_uzduotys2 "2Praktine uzduotis.cpp")
add_executable(Praktines_uzduotys3 "3Praktine uzduotis.cpp")
add_executable(Praktines_uzduotys4 "4Praktine uzduotis.cpp")

configure_file("meniu.txt" "meniu.txt" COPYONLY)