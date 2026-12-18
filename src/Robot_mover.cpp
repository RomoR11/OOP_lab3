#include "Robot_mover.h"

Robot_mover::Robot_mover(const Game_field& field, Battle_context& context)
    : field(field), context(context) {}

Move_result Robot_mover::try_move(Robot& robot, const Coordinates& target) const {
    if (!field.is_passable(target)) {
        return Move_result::wall;
    }

    Robot* occupant = context.get_robot_at(target);
    if (occupant != nullptr) {
        if (robot.get_current_energy() < interaction_energy_cost) {
            return Move_result::not_enough_energy;
        }
        robot.spend_energy(interaction_energy_cost);
        robot.interact_with(*occupant);
        return Move_result::interacted;
    }

    if (robot.is_movement_blocked()) {
        return Move_result::movement_blocked;
    }

    int passability_level = field.get_passability_level(target);
    if (robot.get_speed() < passability_level) {
        return Move_result::not_enough_speed;
    }

    robot.move_to(target, passability_level);
    context.enter_cell(robot);
    return Move_result::moved;
}
