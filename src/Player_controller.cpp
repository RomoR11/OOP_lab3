#include "Player_controller.h"
#include "Log_text.h"
#include <optional>
#include <vector>

Player_controller::Player_controller(const Game_field& field, Robot_roster& roster, Robot_mover& mover,
                                     Ability_executor& ability_executor, ICommand_source& command_input,
                                     IGame_view& view, ILogger& logger)
    : field(field), roster(roster), mover(mover), ability_executor(ability_executor),
      command_input(command_input), view(view), logger(logger) {}

bool Player_controller::use_ability(Robot& player) {
    const std::vector<IAbility*>& abilities = player.get_ability_book().get_all();
    if (abilities.empty()) {
        view.show_no_abilities();
        return false;
    }

    std::vector<const IAbility*> listed(abilities.begin(), abilities.end());
    view.show_ability_menu("Your abilities:", listed);
    std::optional<int> choice = command_input.next_choice(static_cast<int>(abilities.size()));
    if (!choice.has_value()) {
        view.show_invalid_input();
        return false;
    }

    IAbility* ability = abilities[*choice - 1];
    std::optional<Coordinates> target;
    if (ability->requires_target()) {
        target = command_input.next_target();
        if (!target.has_value()) {
            view.show_invalid_input();
            return false;
        }
    }

    Ability_result result = ability_executor.execute(player, *ability, target);
    view.show_ability_result(*ability, result);

    std::string target_text = target.has_value() ? " on " + position_text(*target) : "";
    if (result == Ability_result::success) {
        logger.log(Log_level::game_info, "Player used " + ability->get_name() + target_text);
    } else {
        logger.log(Log_level::game_error, "Player failed to use " + ability->get_name() + target_text + ": " + ability_result_text(result));
    }
    return false;
}

bool Player_controller::use_item(Robot& player) {
    Inventory& inventory = player.get_inventory();
    if (inventory.get_count() == 0) {
        view.show_no_items();
        return false;
    }

    view.show_item_menu(inventory);
    std::optional<int> choice = command_input.next_choice(inventory.get_count());
    if (!choice.has_value()) {
        view.show_invalid_input();
        return false;
    }

    std::string name = inventory.get_all()[*choice - 1]->get_name();
    inventory.use(*choice - 1, player);
    view.show_item_used(name);
    logger.log(Log_level::game_info, "Player used the item " + name);
    return false;
}

bool Player_controller::move_player(Robot& player, Command command) {
    if (player.get_speed() <= 0) {
        view.show_no_speed();
        logger.log(Log_level::game_info, "Player has no speed left, the turn ends");
        return true;
    }

    Coordinates from = player.get_position();
    Coordinates new_pos = from;
    if (command == Command::move_up) new_pos.y -= 1;
    else if (command == Command::move_down) new_pos.y += 1;
    else if (command == Command::move_left) new_pos.x -= 1;
    else if (command == Command::move_right) new_pos.x += 1;

    Robot* target = roster.find_at(new_pos);
    Move_result result = mover.try_move(player, new_pos);

    switch (result) {
        case Move_result::wall:
            view.show_wall_blocked();
            if (field.is_valid_coordinates(new_pos)) {
                logger.log(Log_level::game_error, "Player tried to move into the impassable cell " + position_text(new_pos));
            } else {
                logger.log(Log_level::game_error, "Player tried to leave the field at " + position_text(new_pos));
            }
            return false;
        case Move_result::not_enough_energy:
            view.show_not_enough_energy(Robot_mover::interaction_energy_cost);
            logger.log(Log_level::game_error, "Player cannot attack at " + position_text(new_pos) + ": not enough energy");
            return false;
        case Move_result::movement_blocked:
            view.show_movement_blocked();
            logger.log(Log_level::game_error, "Player cannot move: movement is blocked by a status, the turn ends");
            return true;
        case Move_result::not_enough_speed:
            view.show_not_enough_speed(field.get_passability_level(new_pos), player.get_speed());
            logger.log(Log_level::game_error, "Player cannot move to " + position_text(new_pos) + ": not enough speed");
            return false;
        case Move_result::interacted:
            view.show_attack(Robot_mover::interaction_energy_cost);
            logger.log(Log_level::game_info, "Player attacked the robot at " + position_text(new_pos));
            if (target != nullptr && !target->is_alive()) {
                view.show_enemy_destroyed(Robot::kill_xp_reward);
                logger.log(Log_level::game_info, "The robot at " + position_text(new_pos) + " was destroyed");
            }
            return player.get_speed() <= 0;
        case Move_result::moved:
            logger.log(Log_level::game_info, "Player moved from " + position_text(from) + " to " + position_text(new_pos));
            return player.get_speed() <= 0;
    }
    return false;
}

bool Player_controller::execute_turn(Command command) {
    Robot* player = roster.find_player();
    if (player == nullptr) {
        return true;
    }

    switch (command) {
        case Command::switch_mode:
            view.switch_mode();
            return false;
        case Command::end_turn:
            logger.log(Log_level::game_info, "Player ended the turn");
            return true;
        case Command::use_ability:
            return use_ability(*player);
        case Command::use_item:
            return use_item(*player);
        case Command::move_up:
        case Command::move_down:
        case Command::move_left:
        case Command::move_right:
            return move_player(*player, command);
        case Command::save:
        case Command::load:
        case Command::menu:
        case Command::quit:
        case Command::invalid:
            break;
    }
    view.show_invalid_input();
    return false;
}
