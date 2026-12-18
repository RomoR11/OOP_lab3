#pragma once
#include "Ability_executor.h"
#include "Command_input.h"
#include "Game_field.h"
#include "Game_renderer.h"
#include "Robot.h"
#include "Robot_mover.h"
#include "Robot_roster.h"

class Player_controller {
private:
    const Game_field& field;
    Robot_roster& roster;
    Robot_mover& mover;
    Ability_executor& ability_executor;
    Command_input& command_input;
    Game_renderer& renderer;

    bool use_ability(Robot& player);
    bool use_item(Robot& player);

public:
    Player_controller(const Game_field& field, Robot_roster& roster, Robot_mover& mover,
                      Ability_executor& ability_executor, Command_input& command_input, Game_renderer& renderer);

    bool execute_turn(Command command, bool& is_game_over);
};
