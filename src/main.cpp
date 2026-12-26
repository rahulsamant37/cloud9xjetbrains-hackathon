#include "scout/version.hpp"

#include <iostream>

int main() {
    std::cout << scout::kProjectName << " v" << scout::kVersion << '\n'
              << scout::kCategory << '\n'
              << "Ready to open in CLion and start building.\n";
    return 0;
}
