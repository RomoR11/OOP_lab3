#include "Contrast_mode.h"

std::string Contrast_mode::get_name() const {
    return "High contrast";
}

Color Contrast_mode::get_cell_color(int passability_level, bool apply_status) const {
    if (passability_level <= 0) return Color::white;
    if (passability_level == 1) return Color::gray;
    return Color::bright_yellow;
}

Color Contrast_mode::get_robot_color(Robot_role role) const {
    return role == Robot_role::player ? Color::bright_green : Color::bright_red;
}
