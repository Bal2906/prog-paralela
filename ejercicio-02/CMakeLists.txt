cmake_minimum_required(VERSION 3.10)

project(Ejercicio-02)

find_package(fmt CONFIG REQUIRED)
find_package(SFML COMPONENTS System Graphics Window CONFIG REQUIRED)

add_executable(ejemplo02 main.cpp)

target_link_libraries(ejemplo02 PRIVATE 
    fmt::fmt 
    SFML::System 
    SFML::Graphics 
    SFML::Window
)