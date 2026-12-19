#include "Game.h"

namespace {
constexpr int slow_amount = 1;
constexpr int overload_amount = 1;
constexpr int burning_amount = 3;
constexpr int shield_amount = 10;
constexpr int pickup_amount = 1;
}

Game::Game()
    : item_factory(attack_boost_status),
      item_pickup_status(item_factory, random_generator),
      cell_status_generator(random_generator, build_cell_status_pool()),
      field(10, 10, cell_status_generator),
      area_strike_ability(overload_status),
      ranged_strike_ability(burning_status),
      heal_ability(shield_status),
      player_abilities{&area_strike_ability, &ranged_strike_ability, &heal_ability, &teleport_ability},
      enemy_abilities{&heal_ability, &teleport_ability},
      heal_policy(heal_ability),
      teleport_policy(teleport_ability),
      robot_factory(enemy_abilities, random_generator),
      cell_effect_applier(field, random_generator),
      battle_context(field, roster, cell_effect_applier),
      mover(field, battle_context),
      ability_executor(battle_context),
      player_controller(field, roster, mover, ability_executor, command_input, renderer),
      enemy_controller(roster, mover, ability_executor, battle_context, random_generator,
                       std::vector<const IEnemy_ability_policy*>{&heal_policy, &teleport_policy}),
      selection_controller(player_abilities, command_input, renderer),
      is_game_over(false) {

    roster.add(robot_factory.create_player(Coordinates{1, 1}));
    roster.add(robot_factory.create_enemy(Coordinates{8, 8}));
    roster.add(robot_factory.create_enemy(Coordinates{8, 1}));
    roster.add(robot_factory.create_enemy(Coordinates{1, 8}));
}

std::vector<Cell_status> Game::build_cell_status_pool() const {
    return {
        Cell_status{&slow_status, slow_amount},
        Cell_status{&overload_status, overload_amount},
        Cell_status{&burning_status, burning_amount},
        Cell_status{&shield_status, shield_amount},
        Cell_status{&item_pickup_status, pickup_amount}
    };
}

void Game::end_of_turn_restore() {
    for (Robot* robot : roster.get_all()) {
        if (robot->is_alive()) {
            robot->end_turn();
        }
    }
}

void Game::grant_rewards() {
    Robot* player = roster.find_player();
    if (player == nullptr) {
        return;
    }
    while (!is_game_over && player->get_pending_rewards() > 0) {
        selection_controller.run_reward_menu(*player);
    }
}

Game_outcome Game::get_outcome() const {
    if (roster.find_player() == nullptr) {
        return Game_outcome::defeat;
    }
    if (roster.count_alive(Robot_role::enemy) == 0) {
        return Game_outcome::victory;
    }
    return Game_outcome::in_progress;
}

void Game::update_outcome() {
    Game_outcome outcome = get_outcome();
    if (outcome != Game_outcome::in_progress) {
        renderer.show_outcome(outcome);
        is_game_over = true;
    }
}

void Game::run() {
    renderer.show_game_start();

    Robot* player = roster.find_player();
    if (player != nullptr) {
        selection_controller.choose_initial_ability(*player);
    }

    while (!is_game_over) {
        renderer.render(field, roster);

        bool turn_active = true;
        while (turn_active && !is_game_over) {
            Command command = command_input.get_command();
            bool action_done = player_controller.execute_turn(command, is_game_over);

            grant_rewards();
            update_outcome();
            if (is_game_over) break;

            if (action_done) {
                turn_active = false;
            } else {
                renderer.render(field, roster);
            }
        }

        if (is_game_over) break;
        enemy_controller.execute_turn();
        end_of_turn_restore();
        update_outcome();
        roster.remove_dead();
    }
}
