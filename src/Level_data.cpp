#include "Level_data.h"
#include "Game_field.h"
#include <map>
#include <set>

namespace {

constexpr int max_rank = 50;
constexpr int max_amount = 99;

bool inside(const Level_data& level, const Coordinates& position) {
    return position.x >= 0 && position.x < level.width && position.y >= 0 && position.y < level.height;
}

bool passable(const Level_data& level, const Coordinates& position) {
    return inside(level, position) && level.passability[position.y * level.width + position.x] > 0;
}

std::string at(const Coordinates& position) {
    return "(" + std::to_string(position.x) + ", " + std::to_string(position.y) + ")";
}

}

std::string validate_level(const Level_data& level, const Status_catalog& catalog) {
    if (level.width < Game_field::min_size || level.width > Game_field::max_size
        || level.height < Game_field::min_size || level.height > Game_field::max_size) {
        return "field size must be between 5 and 50";
    }
    if (level.passability.size() != static_cast<std::size_t>(level.width) * static_cast<std::size_t>(level.height)) {
        return "field data does not match the field size";
    }
    for (int value : level.passability) {
        if (value < 0 || value > 2) {
            return "field contains an unknown cell type";
        }
    }
    if (!passable(level, level.player_start)) {
        return "player start " + at(level.player_start) + " is not a passable cell";
    }
    if (level.enemies.empty()) {
        return "level has no enemies";
    }

    std::set<std::pair<int, int>> occupied;
    occupied.insert({level.player_start.x, level.player_start.y});
    for (const Level_enemy& enemy : level.enemies) {
        if (!passable(level, enemy.position)) {
            return "enemy position " + at(enemy.position) + " is not a passable cell";
        }
        if (!occupied.insert({enemy.position.x, enemy.position.y}).second) {
            return "cell " + at(enemy.position) + " is occupied by several robots";
        }
        if (enemy.rank < 1 || enemy.rank > max_rank) {
            return "enemy rank must be between 1 and 50";
        }
    }

    std::map<std::pair<int, int>, std::set<std::string>> by_cell;
    for (const Level_cell_status& status : level.statuses) {
        if (!passable(level, status.position)) {
            return "status position " + at(status.position) + " is not a passable cell";
        }
        if (catalog.find(status.name) == nullptr) {
            return "unknown status '" + status.name + "'";
        }
        if (status.amount < 1 || status.amount > max_amount) {
            return "status amount must be between 1 and 99";
        }
        std::set<std::string>& names = by_cell[{status.position.x, status.position.y}];
        if (!names.insert(status.name).second) {
            return "cell " + at(status.position) + " has the status '" + status.name + "' twice";
        }
        if (names.size() > 2) {
            return "cell " + at(status.position) + " has more than two statuses";
        }
    }
    return "";
}
