#pragma once
#include "Ability_executor.h"
#include "Battle_context.h"
#include "Coordinates.h"
#include "Heal_on_damage_policy.h"
#include "IEnemy_ability_policy.h"
#include "Random_generator.h"
#include "Robot.h"
#include "Robot_mover.h"
#include "Robot_roster.h"
#include "Teleport_closer_policy.h"
#include <vector>

class Enemy_controller {
private:
    Robot_roster& roster;
    Robot_mover& mover;
    Ability_executor& ability_executor;
    Battle_context& context;
    Random_generator& random_generator;

    Heal_on_damage_policy heal_policy;
    Teleport_closer_policy teleport_policy;
    const IEnemy_ability_policy* policies[2];

    std::vector<Coordinates> build_candidates(const Coordinates& from, const Coordinates& player_pos);
    bool is_occupied_by_enemy(const Coordinates& cell) const;
    void use_abilities(Robot& enemy, const Robot& player);
    void act_on_board(Robot& enemy, const Robot& player);

public:
    Enemy_controller(Robot_roster& roster, Robot_mover& mover, Ability_executor& ability_executor,
                     Battle_context& context, Random_generator& random_generator);
    void execute_turn();
};
