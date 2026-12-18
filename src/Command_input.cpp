#include "Command_input.h"
#include <iostream>
#include <sstream>

Command_input::Command_input() : input_closed(false) {}

bool Command_input::read_line(std::string& line) {
    if (input_closed) {
        return false;
    }
    if (!std::getline(std::cin, line)) {
        input_closed = true;
        return false;
    }
    return true;
}

bool Command_input::is_input_closed() const {
    return input_closed;
}

Command Command_input::get_command() {
    std::cout << "Enter move (W=Up, S=Down, A=Left, D=Right), E=Ability, I=Item, M=Display mode, X=End turn, Q=Quit: ";

    std::string line;
    while (true) {
        if (!read_line(line)) {
            return Command::quit;
        }
        std::size_t position = line.find_first_not_of(" \t\r\n");
        if (position == std::string::npos) {
            continue;
        }

        char input = line[position];
        if (input == 'W' || input == 'w') return Command::move_up;
        if (input == 'S' || input == 's') return Command::move_down;
        if (input == 'A' || input == 'a') return Command::move_left;
        if (input == 'D' || input == 'd') return Command::move_right;
        if (input == 'E' || input == 'e') return Command::use_ability;
        if (input == 'I' || input == 'i') return Command::use_item;
        if (input == 'M' || input == 'm') return Command::switch_mode;
        if (input == 'X' || input == 'x') return Command::end_turn;
        if (input == 'Q' || input == 'q') return Command::quit;
        return Command::invalid;
    }
}

std::optional<Coordinates> Command_input::read_target() {
    std::cout << "Enter target as \"x y\": ";

    std::string line;
    if (!read_line(line)) {
        return std::nullopt;
    }

    std::istringstream stream(line);
    Coordinates target{0, 0};
    std::string extra;
    if (!(stream >> target.x >> target.y) || (stream >> extra)) {
        return std::nullopt;
    }
    return target;
}

std::optional<int> Command_input::read_menu_choice(int max_choice) {
    std::cout << "Choose number (1-" << max_choice << "): ";

    std::string line;
    if (!read_line(line)) {
        return std::nullopt;
    }

    std::istringstream stream(line);
    int choice = 0;
    std::string extra;
    if (!(stream >> choice) || (stream >> extra)) {
        return std::nullopt;
    }
    if (choice < 1 || choice > max_choice) {
        return std::nullopt;
    }
    return choice;
}
