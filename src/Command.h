#pragma once

enum class Command {
    move_up,
    move_down,
    move_left,
    move_right,
    use_ability,
    use_item,
    switch_mode,
    end_turn,
    save,
    load,
    menu,
    quit,
    invalid
};
