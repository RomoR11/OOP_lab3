#pragma once
#include "Visualization_base.h"
#include <vector>

class Standard_visualization : public Visualization_base {
public:
    Standard_visualization();

    static std::vector<Display_mode_style> make_modes();
};
