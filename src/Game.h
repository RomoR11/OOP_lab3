#pragma once
#include "Ability_executor.h"
#include "Area_strike_ability.h"
#include "Heal_ability.h"
#include "Heal_on_damage_policy.h"
#include "IAbility.h"
#include "IEnemy_ability_policy.h"
#include "Ranged_strike_ability.h"
#include "Teleport_ability.h"
#include "Teleport_closer_policy.h"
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
#include "Attack_boost_status.h"
#include "Burning_status.h"
#include "Cell_status.h"
#include "Item_pickup_status.h"
#include "Overload_status.h"
#include "Shield_status.h"
#include "Slow_status.h"
#include <vector>

class Game {
private:
    Random_generator random_generator;
    Slow_status slow_status;
    Overload_status overload_status;
    Burning_status burning_status;
    Shield_status shield_status;
    Attack_boost_status attack_boost_status;
    Item_factory item_factory;
    Item_pickup_status item_pickup_status;
    Cell_status_generator cell_status_generator;
    Game_field field;
    Area_strike_ability area_strike_ability;
    Ranged_strike_ability ranged_strike_ability;
    Heal_ability heal_ability;
    Teleport_ability teleport_ability;
    std::vector<const IAbility*> player_abilities;
    std::vector<const IAbility*> enemy_abilities;
    Heal_on_damage_policy heal_policy;
    Teleport_closer_policy teleport_policy;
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

    std::vector<Cell_status> build_cell_status_pool() const;
    void end_of_turn_restore();
    void grant_rewards();
    void update_outcome();
    Game_outcome get_outcome() const;

public:
    Game();
    void run();
};
