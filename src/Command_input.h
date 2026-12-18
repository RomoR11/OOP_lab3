#pragma once
#include "Coordinates.h"
#include <optional>
#include <string>

enum class Command {
    move_up,
    move_down,
    move_left,
    move_right,
    use_ability,
    use_item,
    switch_mode,
    end_turn,
    quit,
    invalid
};

class Command_input {
private:
    bool input_closed;

    bool read_line(std::string& line);

public:
    Command_input();

    Command get_command();
    std::optional<Coordinates> read_target();
    std::optional<int> read_menu_choice(int max_choice);
    bool is_input_closed() const;
};
