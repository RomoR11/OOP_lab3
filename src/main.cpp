#include "Game_launcher.h"
#include <exception>
#include <iostream>

int main() {
    try {
        Game_launcher launcher;
        return launcher.run();
    } catch (const std::exception& problem) {
        std::cerr << "Critical error: " << problem.what() << std::endl;
        return 1;
    }
}