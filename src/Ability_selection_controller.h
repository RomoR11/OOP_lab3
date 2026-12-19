#pragma once
#include "Command_input.h"
#include "Game_renderer.h"
#include "IAbility.h"
#include "Robot.h"
#include <vector>

class Ability_selection_controller {
private:
    const std::vector<const IAbility*>& abilities;
    Command_input& command_input;
    Game_renderer& renderer;

    int read_choice(int option_count);

public:
    Ability_selection_controller(const std::vector<const IAbility*>& abilities, Command_input& command_input, Game_renderer& renderer);

    void choose_initial_ability(Robot& player);
    void run_reward_menu(Robot& player);
};
