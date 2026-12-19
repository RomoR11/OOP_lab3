#pragma once
#include "Random_generator.h"
#include <string>
#include <vector>

enum class Difficulty {
    easy,
    normal,
    hard
};

struct Game_rules {
    Difficulty difficulty = Difficulty::normal;
    int enemy_strength_percent = 100;
    bool one_ability_per_turn = false;
    bool random_status_each_turn = false;
    bool keep_statuses_between_levels = false;
    bool no_ability_upgrades = false;
};

Game_rules make_rules(Difficulty difficulty, Random_generator& random_generator);
std::vector<std::string> describe_modifiers(const Game_rules& rules);
