#include "Command_input.h"
#include <iostream>
#include <sstream>

Command_input::Command_input(Key_bindings bindings) : bindings(std::move(bindings)), input_closed(false) {}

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

bool Command_input::is_closed() const {
    return input_closed;
}

std::string Command_input::build_prompt() const {
    std::string prompt = "Command: ";
    prompt += std::string("move ") + bindings.key_for(Command::move_up) + bindings.key_for(Command::move_left)
              + bindings.key_for(Command::move_down) + bindings.key_for(Command::move_right);
    prompt += std::string(", ability ") + bindings.key_for(Command::use_ability);
    prompt += std::string(", item ") + bindings.key_for(Command::use_item);
    prompt += std::string(", mode ") + bindings.key_for(Command::switch_mode);
    prompt += std::string(", end turn ") + bindings.key_for(Command::end_turn);
    prompt += std::string(", save ") + bindings.key_for(Command::save);
    prompt += std::string(", load ") + bindings.key_for(Command::load);
    prompt += std::string(", menu ") + bindings.key_for(Command::menu);
    return prompt + ": ";
}

Command Command_input::next_command() {
    std::cout << build_prompt();

    std::string line;
    while (true) {
        if (!read_line(line)) {
            return Command::quit;
        }
        std::size_t position = line.find_first_not_of(" \t\r\n");
        if (position == std::string::npos) {
            continue;
        }
        return bindings.command_for(line[position]);
    }
}

std::optional<Coordinates> Command_input::next_target() {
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

std::optional<int> Command_input::next_choice(int max_choice) {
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
