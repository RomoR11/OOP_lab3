#pragma once
#include "Ability_executor.h"
#include "Ability_factory.h"
#include "Ability_selection_controller.h"
#include "Battle_context.h"
#include "Cell_effect_applier.h"
#include "Cell_status_generator.h"
#include "Command_input.h"
#include "Enemy_controller.h"
#include "Game_field.h"
#include "Game_outcome.h"
#include "Game_renderer.h"
#include "Item_factory.h"
#include "Player_controller.h"
#include "Random_generator.h"
#include "Robot_factory.h"
#include "Robot_mover.h"
#include "Robot_roster.h"
#include "Status_registry.h"

class Game {
private:
    Random_generator random_generator;
    Cell_status_generator cell_status_generator;
    Game_field field;
    Item_factory item_factory;
    Status_registry status_registry;
    Ability_factory ability_factory;
    Robot_factory robot_factory;
    Robot_roster roster;
    Cell_effect_applier cell_effect_applier;
    Battle_context battle_context;
    Robot_mover mover;
    Ability_executor ability_executor;
    Game_renderer renderer;
    Command_input command_input;
    Player_controller player_controller;
    Enemy_controller enemy_controller;
    Ability_selection_controller selection_controller;
    bool is_game_over;

    void end_of_turn_restore();
    void grant_rewards();
    void update_outcome();
    Game_outcome get_outcome() const;

public:
    Game();
    void run();
};
