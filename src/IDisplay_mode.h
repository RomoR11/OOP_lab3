#pragma once
#include "Color.h"
#include "Robot.h"
#include <string>

class IDisplay_mode {
public:
    virtual ~IDisplay_mode() {}

    virtual std::string get_name() const = 0;
    virtual Color get_cell_color(int passability_level, bool apply_status) const = 0;
    virtual Color get_robot_color(Robot_role role) const = 0;
};
