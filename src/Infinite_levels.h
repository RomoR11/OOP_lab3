#pragma once
#include "Level_data.h"
#include "Random_generator.h"
#include "Status_catalog.h"
#include <string>

class Infinite_levels {
public:
    bool has_level(int index) const;
    Level_data make_level(int index, Random_generator& random_generator, const Status_catalog& catalog) const;
    std::string id() const;
};
