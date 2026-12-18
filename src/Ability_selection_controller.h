#pragma once
#include "Ability_factory.h"
#include "Command_input.h"
#include "Game_renderer.h"
#include "Robot.h"

class Ability_selection_controller {
private:
    const Ability_factory& ability_factory;
    Command_input& command_input;
    Game_renderer& renderer;

    int read_choice(int option_count);

public:
    Ability_selection_controller(const Ability_factory& ability_factory, Command_input& command_input, Game_renderer& renderer);

    void choose_initial_ability(Robot& player);
    void run_reward_menu(Robot& player);
};
