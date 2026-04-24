cmake_minimum_required(VERSION 3.10)

project(Ejercicio-01)

find_package(fmt CONFIG REQUIRED)

add_executable(ejemplo01 main.cpp)

target_link_libraries(ejemplo01 PRIVATE fmt::fmt)