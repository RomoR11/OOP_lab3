#include "Game.h"
#include <iostream>

int main() {
    try {
        Game game_instance;
        game_instance.run();
    } catch (const std::exception& e) {
        std::cerr << "Critical error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
