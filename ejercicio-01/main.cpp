#include <iostream>
#include <fmt/core.h>

int main() {
    const char* name = "xyz";

    std::printf("Hola Mundo, %s!\n", name);

    fmt::print("Hola Mundo, con fmt: {}\n", name);

    return 0;
}