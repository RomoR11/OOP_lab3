#include "Infinite_levels.h"
#include "Random_level_builder.h"

bool Infinite_levels::has_level(int index) const {
    return index >= 0;
}

Level_data Infinite_levels::make_level(int index, Random_generator& random_generator, const Status_catalog& catalog) const {
    return build_random_level(index, random_generator, catalog);
}

std::string Infinite_levels::id() const {
    return "infinite";
}
