#include "Game_core.h"
#include <set>
#include <stdexcept>

namespace {

struct Robot_batch {
    std::vector<Robot*> robots;

    Robot_batch() = default;
    Robot_batch(const Robot_batch&) = delete;
    Robot_batch& operator=(const Robot_batch&) = delete;

    ~Robot_batch() {
        for (Robot* robot : robots) {
            delete robot;
        }
    }

    std::vector<Robot*> release() {
        std::vector<Robot*> result;
        result.swap(robots);
        return result;
    }
};

std::string validate_state(const Robot_state& state) {
    if (state.max_health < 1 || state.max_health > 100000 || state.current_health < 1 || state.current_health > state.max_health) {
        return "robot health is out of range";
    }
    if (state.attack_power < 0 || state.attack_power > 100000) {
        return "robot attack is out of range";
    }
    if (state.max_energy < 0 || state.max_energy > 100000 || state.current_energy < 0 || state.current_energy > state.max_energy) {
        return "robot energy is out of range";
    }
    if (state.current_xp < 0 || state.current_xp > 10000000 || state.xp_to_next_rank < 1 || state.xp_to_next_rank > 100000000) {
        return "robot experience is out of range";
    }
    if (state.rank < 1 || state.rank > 1000) {
        return "robot rank is out of range";
    }
    if (state.max_speed < 1 || state.max_speed > 1000 || state.speed < 0 || state.speed > state.max_speed) {
        return "robot speed is out of range";
    }
    if (state.pending_rewards < 0 || state.pending_rewards > 1000 || state.abilities_used < 0 || state.abilities_used > 1000) {
        return "robot counters are out of range";
    }
    return "";
}

}

Game_core::Game_core(ICommand_source& input, IGame_view& view, ILogger& logger, ISave_system& save_system, std::string strategy_id)
    : input(input), view(view), logger(logger), save_system(save_system), strategy_id(std::move(strategy_id)),
      item_factory(attack_boost_status),
      item_pickup_status(item_factory, random_generator),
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
      ability_executor(battle_context, rules),
      player_controller(field, roster, mover, ability_executor, input, view, logger),
      enemy_controller(roster, mover, ability_executor, battle_context, random_generator, logger,
                       std::vector<const IEnemy_ability_policy*>{&heal_policy, &teleport_policy}),
      selection_controller(player_abilities, input, view, rules),
      level_index(0),
      turn_started(false) {
    status_catalog.add("slow", slow_status, 1, true);
    status_catalog.add("overload", overload_status, 1, true);
    status_catalog.add("burning", burning_status, 3, true);
    status_catalog.add("shield", shield_status, 10, true);
    status_catalog.add("pickup", item_pickup_status, 1, true);
    status_catalog.add("boost", attack_boost_status, 3, false);
}

int Game_core::get_level_index() const {
    return level_index;
}

const Game_rules& Game_core::get_rules() const {
    return rules;
}

Random_generator& Game_core::get_random_generator() {
    return random_generator;
}

const Status_catalog& Game_core::get_status_catalog() const {
    return status_catalog;
}

void Game_core::start_new_game(Difficulty difficulty) {
    rules = make_rules(difficulty, random_generator);
    Robot* player = robot_factory.create_player(Coordinates{1, 1});
    roster.replace_all(std::vector<Robot*>{player});
    level_index = 0;
    turn_started = false;
    logger.log(Log_level::program_info, "A new game was started, difficulty " + std::to_string(static_cast<int>(difficulty)));
}

void Game_core::choose_initial_ability() {
    Robot* player = roster.find_player();
    if (player != nullptr) {
        selection_controller.choose_initial_ability(*player);
        for (const IAbility* ability : player->get_ability_book().get_all()) {
            logger.log(Log_level::game_info, "Player chose the starting ability " + ability->get_name());
        }
    }
}

bool Game_core::start_level(const Level_data& data, int index, std::string& error) {
    std::string problem = validate_level(data, status_catalog);
    if (!problem.empty()) {
        error = problem;
        return false;
    }
    Robot* player = roster.find_player();
    if (player == nullptr) {
        error = "there is no player";
        return false;
    }

    Game_field candidate;
    candidate.load(data.width, data.height, data.passability);
    for (const Level_cell_status& status : data.statuses) {
        const Status_info* info = status_catalog.find(status.name);
        candidate.find_cell(status.position)->add_status(Cell_status{info->status, status.amount});
    }

    Robot_batch batch;
    for (const Level_enemy& enemy : data.enemies) {
        batch.robots.push_back(robot_factory.create_enemy(enemy.position, enemy.rank, rules.enemy_strength_percent));
    }

    field = std::move(candidate);
    player->prepare_for_next_level(data.player_start, !rules.keep_statuses_between_levels);
    roster.remove_enemies();
    for (Robot* enemy : batch.release()) {
        roster.add(enemy);
    }
    level_index = index;
    turn_started = false;

    logger.log(Log_level::game_info, "Level " + std::to_string(index + 1) + " started: " + std::to_string(data.enemies.size()) + " enemies");
    return true;
}

Game_snapshot Game_core::capture() const {
    Game_snapshot snapshot;
    snapshot.strategy_id = strategy_id;
    snapshot.level_index = level_index;
    snapshot.rules = rules;
    snapshot.width = field.get_width();
    snapshot.height = field.get_height();
    for (int y = 0; y < snapshot.height; ++y) {
        for (int x = 0; x < snapshot.width; ++x) {
            Coordinates position{x, y};
            snapshot.passability.push_back(field.get_passability_level(position));
            for (const Cell_status& status : field.find_cell(position)->get_statuses()) {
                const Status_info* info = status_catalog.find(status.status);
                if (info != nullptr) {
                    snapshot.cell_statuses.push_back(Snapshot_cell_status{position, info->name, status.amount});
                }
            }
        }
    }

    for (const Robot* robot : roster.get_all()) {
        if (!robot->is_alive()) {
            continue;
        }
        Snapshot_robot saved;
        saved.role = robot->get_role();
        saved.state = robot->get_state();
        for (const Status_entry& entry : robot->get_status_set().get_entries()) {
            const Status_info* info = status_catalog.find(entry.status);
            if (info != nullptr) {
                saved.statuses.push_back(Snapshot_status{info->name, entry.amount});
            }
        }
        for (const IItem* item : robot->get_inventory().get_all()) {
            saved.items.push_back(item->get_name());
        }
        for (const IAbility* ability : robot->get_ability_book().get_all()) {
            saved.abilities.push_back(Snapshot_ability{ability->get_name(), ability->get_level()});
        }
        snapshot.robots.push_back(saved);
    }
    return snapshot;
}

bool Game_core::restore(const Game_snapshot& snapshot, std::string& error) {
    if (snapshot.strategy_id != strategy_id) {
        error = "the save belongs to another game mode (" + snapshot.strategy_id + ")";
        return false;
    }
    if (snapshot.level_index < 0 || snapshot.level_index > 1000000) {
        error = "the level number is out of range";
        return false;
    }
    if (snapshot.rules.enemy_strength_percent < 25 || snapshot.rules.enemy_strength_percent > 500) {
        error = "the enemy strength is out of range";
        return false;
    }

    Game_field candidate;
    try {
        candidate.load(snapshot.width, snapshot.height, snapshot.passability);
    } catch (const std::invalid_argument& problem) {
        error = problem.what();
        return false;
    }
    for (const Snapshot_cell_status& status : snapshot.cell_statuses) {
        const Status_info* info = status_catalog.find(status.name);
        Cell* cell = candidate.find_cell(status.position);
        if (info == nullptr || cell == nullptr || status.amount < 1 || status.amount > 99
            || !cell->add_status(Cell_status{info->status, status.amount})) {
            error = "a cell status is invalid";
            return false;
        }
    }

    Robot_batch batch;
    std::set<std::pair<int, int>> occupied;
    int players = 0;
    for (const Snapshot_robot& saved : snapshot.robots) {
        std::string problem = validate_state(saved.state);
        if (!problem.empty()) {
            error = problem;
            return false;
        }
        if (!candidate.is_passable(saved.state.position)) {
            error = "a robot stands on an impassable cell or outside of the field";
            return false;
        }
        if (!occupied.insert({saved.state.position.x, saved.state.position.y}).second) {
            error = "several robots stand on the same cell";
            return false;
        }
        if (saved.role == Robot_role::player) {
            ++players;
        }

        Robot* robot = robot_factory.create_blank(saved.role, saved.state.position);
        batch.robots.push_back(robot);
        robot->set_state(saved.state);

        std::set<std::string> status_names;
        for (const Snapshot_status& status : saved.statuses) {
            const Status_info* info = status_catalog.find(status.name);
            if (info == nullptr || status.amount < 1 || status.amount > 99 || !status_names.insert(status.name).second) {
                error = "a robot status is invalid";
                return false;
            }
            robot->get_status_set().restore(*info->status, status.amount);
        }
        for (const std::string& name : saved.items) {
            IItem* item = item_factory.create_by_name(name);
            if (item == nullptr) {
                error = "unknown item '" + name + "'";
                return false;
            }
            if (!robot->get_inventory().add(item)) {
                error = "a robot carries too many items";
                return false;
            }
        }
        for (const Snapshot_ability& ability : saved.abilities) {
            const IAbility* prototype = nullptr;
            for (const IAbility* candidate_ability : player_abilities) {
                if (candidate_ability->get_name() == ability.name) {
                    prototype = candidate_ability;
                }
            }
            if (prototype == nullptr) {
                error = "unknown ability '" + ability.name + "'";
                return false;
            }
            if (!robot->get_ability_book().learn(*prototype) || !robot->get_ability_book().find(*prototype)->set_level(ability.level)) {
                error = "the ability '" + ability.name + "' is invalid";
                return false;
            }
        }
    }
    if (players != 1) {
        error = "the save must contain exactly one player";
        return false;
    }

    field = std::move(candidate);
    roster.replace_all(batch.release());
    rules = snapshot.rules;
    level_index = snapshot.level_index;
    turn_started = true;
    return true;
}

bool Game_core::load_game(std::string& error) {
    logger.log(Log_level::program_info, "Attempt to load the game");
    Game_snapshot snapshot;
    if (!save_system.load(snapshot, error) || !restore(snapshot, error)) {
        logger.log(Log_level::program_error, "Loading failed: " + error);
        return false;
    }
    logger.log(Log_level::program_info, "The game was loaded, level " + std::to_string(level_index + 1));
    return true;
}

bool Game_core::load_during_game() {
    std::string error;
    if (!load_game(error)) {
        view.show_text("Cannot load the game: " + error + ". The current game is unchanged.");
        return false;
    }
    view.show_text("Game loaded.");
    return true;
}

void Game_core::save_game() {
    std::string error;
    if (save_system.save(capture(), error)) {
        view.show_text("Game saved.");
        logger.log(Log_level::program_info, "The game was saved");
    } else {
        view.show_text("Cannot save the game: " + error);
        logger.log(Log_level::program_error, "Saving failed: " + error);
    }
}

void Game_core::apply_turn_start_effects(Robot& player) {
    if (!rules.random_status_each_turn) {
        return;
    }
    std::vector<const Status_info*> usable;
    for (const Status_info& info : status_catalog.get_all()) {
        if (info.on_cells) {
            usable.push_back(&info);
        }
    }
    if (usable.empty()) {
        return;
    }
    const Status_info* chosen = usable[random_generator.get_int(0, static_cast<int>(usable.size()) - 1)];
    player.add_status(*chosen->status, chosen->default_amount);
    view.show_text("A random status was applied to you: " + chosen->name);
    logger.log(Log_level::game_info, "A random status was applied to the player: " + chosen->name);
}

void Game_core::grant_rewards() {
    Robot* player = roster.find_player();
    if (player == nullptr) {
        return;
    }
    while (player->get_pending_rewards() > 0) {
        selection_controller.run_reward_menu(*player);
    }
}

std::optional<Level_result> Game_core::check_outcome() {
    if (roster.find_player() == nullptr) {
        view.show_outcome(Game_outcome::defeat);
        logger.log(Log_level::game_info, "The player was defeated on level " + std::to_string(level_index + 1));
        return Level_result::defeat;
    }
    if (roster.count_alive(Robot_role::enemy) == 0) {
        logger.log(Log_level::game_info, "Level " + std::to_string(level_index + 1) + " was completed");
        return Level_result::victory;
    }
    return std::nullopt;
}

void Game_core::end_of_turn_restore() {
    for (Robot* robot : roster.get_all()) {
        if (robot->is_alive()) {
            robot->end_turn();
        }
    }
}

Level_result Game_core::play_level() {
    while (true) {
        Robot* player = roster.find_player();
        if (player == nullptr) {
            return *check_outcome();
        }

        if (!turn_started) {
            apply_turn_start_effects(*player);
            turn_started = true;
        }
        view.render(field, roster);

        bool turn_active = true;
        while (turn_active) {
            Command command = input.next_command();
            if (command == Command::quit) {
                logger.log(Log_level::program_info, "The program was closed during the game");
                return Level_result::quit;
            }
            if (command == Command::menu) {
                logger.log(Log_level::program_info, "The player left to the main menu");
                return Level_result::to_menu;
            }
            if (command == Command::save) {
                save_game();
                continue;
            }
            if (command == Command::load) {
                if (load_during_game()) {
                    return Level_result::loaded;
                }
                continue;
            }

            player = roster.find_player();
            int rank_before = player->get_rank();
            bool turn_ended = player_controller.execute_turn(command);
            if (player->get_rank() > rank_before) {
                logger.log(Log_level::game_info, "Player reached rank " + std::to_string(player->get_rank()));
            }
            grant_rewards();

            std::optional<Level_result> outcome = check_outcome();
            if (outcome.has_value()) {
                return *outcome;
            }
            if (turn_ended) {
                turn_active = false;
            } else {
                view.render(field, roster);
            }
        }

        enemy_controller.execute_turn();
        end_of_turn_restore();

        std::optional<Level_result> outcome = check_outcome();
        if (outcome.has_value()) {
            return *outcome;
        }
        roster.remove_dead();
        turn_started = false;
    }
}
