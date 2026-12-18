#pragma once
#include "Random_generator.h"
#include "Status_kind.h"
#include <cstddef>
#include <vector>

class Cell {
private:
    int passability_level;
    std::vector<Status_kind> status_kinds;

public:
    static constexpr std::size_t max_statuses = 2;

    explicit Cell(int passability_level = 1);
    int get_passability_level() const;
    bool is_passable() const;

    bool add_status_kind(Status_kind kind);
    bool remove_random_status_kind(Random_generator& random_generator);
    const std::vector<Status_kind>& get_status_kinds() const;
};
