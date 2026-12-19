#pragma once
#include "Level_data.h"
#include "Random_generator.h"
#include "Status_catalog.h"
#include <string>
#include <vector>

class Fixed_levels {
private:
    std::vector<Level_data> levels;

public:
    explicit Fixed_levels(const std::string& path);

    bool has_level(int index) const;
    Level_data make_level(int index, Random_generator& random_generator, const Status_catalog& catalog) const;
    std::string id() const;
};
