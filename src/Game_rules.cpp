#include "Game_rules.h"
#include <algorithm>

namespace {
constexpr int modifier_count = 4;
}

Game_rules make_rules(Difficulty difficulty, Random_generator& random_generator) {
    Game_rules rules;
    rules.difficulty = difficulty;

    int modifiers_to_add = 0;
    switch (difficulty) {
        case Difficulty::easy:
            rules.enemy_strength_percent = 75;
            modifiers_to_add = 0;
            break;
        case Difficulty::normal:
            rules.enemy_strength_percent = 100;
            modifiers_to_add = 1;
            break;
        case Difficulty::hard:
            rules.enemy_strength_percent = 150;
            modifiers_to_add = 2;
            break;
    }

    std::vector<int> pool;
    for (int i = 0; i < modifier_count; ++i) {
        pool.push_back(i);
    }
    std::shuffle(pool.begin(), pool.end(), random_generator.get_engine());
    for (int i = 0; i < modifiers_to_add; ++i) {
        switch (pool[i]) {
            case 0: rules.one_ability_per_turn = true; break;
            case 1: rules.random_status_each_turn = true; break;
            case 2: rules.keep_statuses_between_levels = true; break;
            case 3: rules.no_ability_upgrades = true; break;
        }
    }
    return rules;
}

std::vector<std::string> describe_modifiers(const Game_rules& rules) {
    std::vector<std::string> result;
    if (rules.one_ability_per_turn) {
        result.push_back("Only one ability can be used per turn");
    }
    if (rules.random_status_each_turn) {
        result.push_back("A random status is applied to the player every turn");
    }
    if (rules.keep_statuses_between_levels) {
        result.push_back("Statuses are kept between levels");
    }
    if (rules.no_ability_upgrades) {
        result.push_back("Abilities cannot be upgraded on rank up");
    }
    return result;
}
