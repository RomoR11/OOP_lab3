#include "Cell_effect_applier.h"
#include <vector>

Cell_effect_applier::Cell_effect_applier(Game_field& field, Random_generator& random_generator)
    : field(field), random_generator(random_generator) {}

void Cell_effect_applier::apply(Robot& robot) {
    Cell* cell = field.find_cell(robot.get_position());
    if (cell == nullptr) {
        return;
    }

    std::vector<Cell_status> statuses = cell->get_statuses();
    for (const Cell_status& cell_status : statuses) {
        robot.add_status(*cell_status.status, cell_status.amount);
    }
    cell->remove_random_status(random_generator);
}
