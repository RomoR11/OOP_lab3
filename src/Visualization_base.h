#pragma once
#include "IVisualization.h"
#include <vector>

class Visualization_base : public IVisualization {
protected:
    std::vector<Display_mode_style> modes;

public:
    std::size_t mode_count() const override;
    const Display_mode_style& get_mode(std::size_t index) const override;
};
