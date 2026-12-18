#include "Plain_mode.h"

std::string Plain_mode::get_name() const {
    return "Plain";
}

Color Plain_mode::get_cell_color(int passability_level, bool apply_status) const {
    if (passability_level <= 0) return Color::default_color;
    if (passability_level == 1) return Color::default_color;
    return Color::default_color;
}

Color Plain_mode::get_robot_color(Robot_role role) const {
    return role == Robot_role::player ? Color::default_color : Color::default_color;
}
