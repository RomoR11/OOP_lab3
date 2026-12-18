#include "Classic_mode.h"

std::string Classic_mode::get_name() const {
    return "Classic";
}

Color Classic_mode::get_cell_color(int passability_level, bool apply_status) const {
    if (passability_level <= 0) return Color::red;
    if (passability_level == 1) return Color::green;
    return Color::yellow;
}

Color Classic_mode::get_robot_color(Robot_role role) const {
    return role == Robot_role::player ? Color::cyan : Color::magenta;
}
