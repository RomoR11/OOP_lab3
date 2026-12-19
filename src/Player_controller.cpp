#include "Player_controller.h"
#include <optional>
#include <vector>

Player_controller::Player_controller(const Game_field& field, Robot_roster& roster, Robot_mover& mover,
                                     Ability_executor& ability_executor, Command_input& command_input, Game_renderer& renderer)
    : field(field), roster(roster), mover(mover), ability_executor(ability_executor),
      command_input(command_input), renderer(renderer) {}

bool Player_controller::use_ability(Robot& player) {
    const std::vector<IAbility*>& abilities = player.get_ability_book().get_all();
    if (abilities.empty()) {
        renderer.show_no_abilities();
        return false;
    }

    std::vector<const IAbility*> listed(abilities.begin(), abilities.end());
    renderer.show_ability_menu("Your abilities:", listed);
    std::optional<int> choice = command_input.read_menu_choice(static_cast<int>(abilities.size()));
    if (!choice.has_value()) {
        renderer.show_invalid_input();
        return false;
    }

    IAbility* ability = abilities[*choice - 1];
    std::optional<Coordinates> target;
    if (ability->requires_target()) {
        target = command_input.read_target();
        if (!target.has_value()) {
            renderer.show_invalid_input();
            return false;
        }
    }

    Ability_result result = ability_executor.execute(player, *ability, target);
    renderer.show_ability_result(*ability, result);
    return false;
}

bool Player_controller::use_item(Robot& player) {
    Inventory& inventory = player.get_inventory();
    if (inventory.get_count() == 0) {
        renderer.show_no_items();
        return false;
    }

    renderer.show_item_menu(inventory);
    std::optional<int> choice = command_input.read_menu_choice(inventory.get_count());
    if (!choice.has_value()) {
        renderer.show_invalid_input();
        return false;
    }

    std::string name = inventory.get_all()[*choice - 1]->get_name();
    inventory.use(*choice - 1, player);
    renderer.show_item_used(name);
    return false;
}

bool Player_controller::execute_turn(Command command, bool& is_game_over) {
    Robot* player = roster.find_player();
    if (player == nullptr) {
        is_game_over = true;
        return true;
    }

    if (command == Command::quit) {
        is_game_over = true;
        return true;
    }

    if (command == Command::invalid) {
        renderer.show_invalid_input();
        return false;
    }

    if (command == Command::switch_mode) {
        renderer.switch_mode();
        return false;
    }

    if (command == Command::end_turn) {
        return true;
    }

    if (command == Command::use_ability) {
        return use_ability(*player);
    }

    if (command == Command::use_item) {
        return use_item(*player);
    }

    if (player->get_speed() <= 0) {
        renderer.show_no_speed();
        return true;
    }

    Coordinates new_pos = player->get_position();
    if (command == Command::move_up) new_pos.y -= 1;
    else if (command == Command::move_down) new_pos.y += 1;
    else if (command == Command::move_left) new_pos.x -= 1;
    else if (command == Command::move_right) new_pos.x += 1;

    Robot* target = roster.find_at(new_pos);
    Move_result result = mover.try_move(*player, new_pos);

    switch (result) {
        case Move_result::wall:
            renderer.show_wall_blocked();
            return false;
        case Move_result::not_enough_energy:
            renderer.show_not_enough_energy(Robot_mover::interaction_energy_cost);
            return false;
        case Move_result::movement_blocked:
            renderer.show_movement_blocked();
            return true;
        case Move_result::not_enough_speed:
            renderer.show_not_enough_speed(field.get_passability_level(new_pos), player->get_speed());
            return false;
        case Move_result::interacted:
            renderer.show_attack(Robot_mover::interaction_energy_cost);
            if (target != nullptr && !target->is_alive()) {
                renderer.show_enemy_destroyed(Robot::kill_xp_reward);
            }
            return player->get_speed() <= 0;
        case Move_result::moved:
            return player->get_speed() <= 0;
    }
    return false;
}
