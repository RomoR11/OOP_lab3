#include "Visualization_base.h"

std::size_t Visualization_base::mode_count() const {
    return modes.size();
}

const Display_mode_style& Visualization_base::get_mode(std::size_t index) const {
    return modes.at(index);
}
