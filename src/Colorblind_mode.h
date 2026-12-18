#pragma once
#include "IDisplay_mode.h"

class Colorblind_mode : public IDisplay_mode {
public:
    std::string get_name() const override;
    Color get_cell_color(int passability_level, bool apply_status) const override;
    Color get_robot_color(Robot_role role) const override;
};
