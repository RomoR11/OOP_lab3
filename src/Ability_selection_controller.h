#pragma once
#include "Game_rules.h"
#include "IAbility.h"
#include "ICommand_source.h"
#include "IGame_view.h"
#include "Robot.h"
#include <vector>

class Ability_selection_controller {
private:
    const std::vector<const IAbility*>& abilities;
    ICommand_source& command_input;
    IGame_view& renderer;
    const Game_rules& rules;

    int read_choice(int option_count);

public:
    Ability_selection_controller(const std::vector<const IAbility*>& abilities, ICommand_source& command_input,
                                 IGame_view& renderer, const Game_rules& rules);

    void choose_initial_ability(Robot& player);
    void run_reward_menu(Robot& player);
};
