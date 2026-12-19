#pragma once
#include "Coordinates.h"
#include "Game_rules.h"
#include "Robot.h"
#include <string>
#include <vector>

struct Snapshot_status {
    std::string name;
    int amount;
};

struct Snapshot_ability {
    std::string name;
    int level;
};

struct Snapshot_cell_status {
    Coordinates position;
    std::string name;
    int amount;
};

struct Snapshot_robot {
    Robot_role role;
    Robot_state state;
    std::vector<Snapshot_status> statuses;
    std::vector<std::string> items;
    std::vector<Snapshot_ability> abilities;
};

struct Game_snapshot {
    std::string strategy_id;
    int level_index = 0;
    Game_rules rules;
    int width = 0;
    int height = 0;
    std::vector<int> passability;
    std::vector<Snapshot_cell_status> cell_statuses;
    std::vector<Snapshot_robot> robots;
};
