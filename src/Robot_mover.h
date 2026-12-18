#pragma once
#include "Battle_context.h"
#include "Coordinates.h"
#include "Game_field.h"
#include "Robot.h"

enum class Move_result {
    wall,
    interacted,
    not_enough_energy,
    movement_blocked,
    not_enough_speed,
    moved
};

class Robot_mover {
private:
    const Game_field& field;
    Battle_context& context;

public:
    static constexpr int interaction_energy_cost = 10;

    Robot_mover(const Game_field& field, Battle_context& context);

    Move_result try_move(Robot& robot, const Coordinates& target) const;
};
