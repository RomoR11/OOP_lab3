#pragma once
#include "Level_data.h"
#include "Random_generator.h"
#include "Random_level_builder.h"
#include "Status_catalog.h"
#include <string>

template <int Level_count>
class Random_levels {
public:
    bool has_level(int index) const {
        return index >= 0 && index < Level_count;
    }

    Level_data make_level(int index, Random_generator& random_generator, const Status_catalog& catalog) const {
        return build_random_level(index, random_generator, catalog);
    }

    std::string id() const {
        return "random" + std::to_string(Level_count);
    }
};
