#pragma once
#include "Command.h"
#include <map>
#include <string>
#include <vector>

struct Bindable_command {
    Command command;
    const char* name;
    char default_key;
};

class Key_bindings {
private:
    std::map<char, Command> by_key;

public:
    static const std::vector<Bindable_command>& bindable_commands();
    static Key_bindings defaults();

    bool bind(char key, Command command);
    Command command_for(char key) const;
    char key_for(Command command) const;
};
