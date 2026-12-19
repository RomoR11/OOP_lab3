#pragma once
#include "Ability_executor.h"
#include "Command.h"
#include "Game_field.h"
#include "ICommand_source.h"
#include "IGame_view.h"
#include "ILogger.h"
#include "Robot.h"
#include "Robot_mover.h"
#include "Robot_roster.h"

class Player_controller {
private:
    const Game_field& field;
    Robot_roster& roster;
    Robot_mover& mover;
    Ability_executor& ability_executor;
    ICommand_source& command_input;
    IGame_view& view;
    ILogger& logger;

    bool use_ability(Robot& player);
    bool use_item(Robot& player);
    bool move_player(Robot& player, Command command);

public:
    Player_controller(const Game_field& field, Robot_roster& roster, Robot_mover& mover,
                      Ability_executor& ability_executor, ICommand_source& command_input,
                      IGame_view& view, ILogger& logger);

    bool execute_turn(Command command);
};
