#pragma once
#include "Coordinates.h"
#include "Status_catalog.h"
#include <string>
#include <vector>

struct Level_enemy {
    Coordinates position;
    int rank;
};

struct Level_cell_status {
    Coordinates position;
    std::string name;
    int amount;
};

struct Level_data {
    int width = 0;
    int height = 0;
    std::vector<int> passability;
    Coordinates player_start{0, 0};
    std::vector<Level_enemy> enemies;
    std::vector<Level_cell_status> statuses;
};

std::string validate_level(const Level_data& level, const Status_catalog& catalog);
