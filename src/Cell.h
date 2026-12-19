#pragma once
#include "Cell_status.h"
#include "Random_generator.h"
#include <cstddef>
#include <vector>

class Cell {
private:
    int passability_level;
    std::vector<Cell_status> statuses;

public:
    static constexpr std::size_t max_statuses = 2;

    explicit Cell(int passability_level = 1);
    int get_passability_level() const;
    bool is_passable() const;

    bool add_status(const Cell_status& status);
    bool remove_random_status(Random_generator& random_generator);
    const std::vector<Cell_status>& get_statuses() const;
};
