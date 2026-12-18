#include "Battle_context.h"

Battle_context::Battle_context(const Game_field& field, Robot_roster& roster, Cell_effect_applier& cell_effect_applier)
    : field(field), roster(roster), cell_effect_applier(cell_effect_applier) {}

bool Battle_context::is_cell_free(const Coordinates& coords) const {
    return field.is_passable(coords) && roster.find_at(coords) == nullptr;
}

Robot* Battle_context::get_robot_at(const Coordinates& coords) const {
    return roster.find_at(coords);
}

std::vector<Robot*> Battle_context::get_robots_in_radius(const Coordinates& center, int radius) const {
    return roster.find_in_radius(center, radius);
}

std::vector<Coordinates> Battle_context::get_free_cells_in_radius(const Coordinates& center, int radius) const {
    std::vector<Coordinates> cells;
    for (int y = center.y - radius; y <= center.y + radius; ++y) {
        for (int x = center.x - radius; x <= center.x + radius; ++x) {
            Coordinates coords{x, y};
            if (is_cell_free(coords)) {
                cells.push_back(coords);
            }
        }
    }
    return cells;
}

void Battle_context::enter_cell(Robot& robot) {
    cell_effect_applier.apply(robot);
}
