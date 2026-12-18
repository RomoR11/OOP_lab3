#include "Game.h"

Game::Game()
    : cell_status_generator(random_generator),
      field(10, 10, cell_status_generator),
      status_registry(item_factory, random_generator),
      robot_factory(ability_factory, status_registry, random_generator),
      cell_effect_applier(field, status_registry, random_generator),
      battle_context(field, roster, cell_effect_applier),
      mover(field, battle_context),
      ability_executor(battle_context),
      player_controller(field, roster, mover, ability_executor, command_input, renderer),
      enemy_controller(roster, mover, ability_executor, battle_context, random_generator),
      selection_controller(ability_factory, command_input, renderer),
      is_game_over(false) {

    roster.add(robot_factory.create_player(Coordinates{1, 1}));
    roster.add(robot_factory.create_enemy(Coordinates{8, 8}));
    roster.add(robot_factory.create_enemy(Coordinates{8, 1}));
    roster.add(robot_factory.create_enemy(Coordinates{1, 8}));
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
