#include "Cell_effect_applier.h"
#include <vector>

Cell_effect_applier::Cell_effect_applier(Game_field& field, const Status_registry& status_registry, Random_generator& random_generator)
    : field(field), status_registry(status_registry), random_generator(random_generator) {}

void Cell_effect_applier::apply(Robot& robot) {
    Cell* cell = field.find_cell(robot.get_position());
    if (cell == nullptr) {
        return;
    }

    std::vector<Status_kind> kinds = cell->get_status_kinds();
    for (Status_kind kind : kinds) {
        robot.add_status(kind, status_registry.get(kind).default_amount);
    }
    cell->remove_random_status_kind(random_generator);
}
