#include "Key_bindings.h"
#include <cctype>

const std::vector<Bindable_command>& Key_bindings::bindable_commands() {
    static const std::vector<Bindable_command> commands = {
        {Command::move_up, "move_up", 'w'},
        {Command::move_down, "move_down", 's'},
        {Command::move_left, "move_left", 'a'},
        {Command::move_right, "move_right", 'd'},
        {Command::use_ability, "use_ability", 'e'},
        {Command::use_item, "use_item", 'i'},
        {Command::switch_mode, "switch_mode", 'm'},
        {Command::end_turn, "end_turn", 'x'},
        {Command::save, "save", 'p'},
        {Command::load, "load", 'l'},
        {Command::menu, "menu", 'q'}
    };
    return commands;
}

Key_bindings Key_bindings::defaults() {
    Key_bindings bindings;
    for (const Bindable_command& entry : bindable_commands()) {
        bindings.bind(entry.default_key, entry.command);
    }
    return bindings;
}

bool Key_bindings::bind(char key, Command command) {
    char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    return by_key.emplace(normalized, command).second;
}

Command Key_bindings::command_for(char key) const {
    char normalized = static_cast<char>(std::tolower(static_cast<unsigned char>(key)));
    auto found = by_key.find(normalized);
    if (found == by_key.end()) {
        return Command::invalid;
    }
    return found->second;
}

char Key_bindings::key_for(Command command) const {
    for (const auto& entry : by_key) {
        if (entry.second == command) {
            return entry.first;
        }
    }
    return '?';
}
