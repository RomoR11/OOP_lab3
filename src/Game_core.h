#pragma once
#include "Ability_executor.h"
#include "Ability_selection_controller.h"
#include "Area_strike_ability.h"
#include "Attack_boost_status.h"
#include "Battle_context.h"
#include "Burning_status.h"
#include "Cell_effect_applier.h"
#include "Enemy_controller.h"
#include "Game_field.h"
#include "Game_rules.h"
#include "Game_snapshot.h"
#include "Heal_ability.h"
#include "Heal_on_damage_policy.h"
#include "IAbility.h"
#include "ICommand_source.h"
#include "IEnemy_ability_policy.h"
#include "IGame_view.h"
#include "ILogger.h"
#include "ISave_system.h"
#include "Item_factory.h"
#include "Item_pickup_status.h"
#include "Level_data.h"
#include "Overload_status.h"
#include "Player_controller.h"
#include "Random_generator.h"
#include "Ranged_strike_ability.h"
#include "Robot_factory.h"
#include "Robot_mover.h"
#include "Robot_roster.h"
#include "Shield_status.h"
#include "Slow_status.h"
#include "Status_catalog.h"
#include "Teleport_ability.h"
#include "Teleport_closer_policy.h"
#include <optional>
#include <string>
#include <vector>

enum class Level_result {
    victory,
    defeat,
    to_menu,
    quit,
    loaded
};

class Game_core {
private:
    ICommand_source& input;
    IGame_view& view;
    ILogger& logger;
    ISave_system& save_system;
    std::string strategy_id;

    Random_generator random_generator;
    Slow_status slow_status;
    Overload_status overload_status;
    Burning_status burning_status;
    Shield_status shield_status;
    Attack_boost_status attack_boost_status;
    Item_factory item_factory;
    Item_pickup_status item_pickup_status;
    Status_catalog status_catalog;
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
    Game_rules rules;
    Cell_effect_applier cell_effect_applier;
    Battle_context battle_context;
    Robot_mover mover;
    Ability_executor ability_executor;
    Player_controller player_controller;
    Enemy_controller enemy_controller;
    Ability_selection_controller selection_controller;
    int level_index;
    bool turn_started;

    Game_snapshot capture() const;
    bool restore(const Game_snapshot& snapshot, std::string& error);
    void save_game();
    bool load_during_game();
    void apply_turn_start_effects(Robot& player);
    void grant_rewards();
    std::optional<Level_result> check_outcome();
    void end_of_turn_restore();

public:
    Game_core(ICommand_source& input, IGame_view& view, ILogger& logger, ISave_system& save_system, std::string strategy_id);

    void start_new_game(Difficulty difficulty);
    void choose_initial_ability();
    bool start_level(const Level_data& data, int index, std::string& error);
    Level_result play_level();
    bool load_game(std::string& error);

    int get_level_index() const;
    const Game_rules& get_rules() const;
    Random_generator& get_random_generator();
    const Status_catalog& get_status_catalog() const;
};
