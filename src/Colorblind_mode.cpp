#include "Colorblind_mode.h"

std::string Colorblind_mode::get_name() const {
    return "Colorblind-safe";
}

Color Colorblind_mode::get_cell_color(int passability_level, bool apply_status) const {
    if (apply_status) return Color::red;
    return Color::gray;
}

Color Colorblind_mode::get_robot_color(Robot_role role) const {
    return role == Robot_role::player ? Color::bright_cyan : Color::magenta;
}
