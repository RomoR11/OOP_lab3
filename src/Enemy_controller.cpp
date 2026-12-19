#include "Enemy_controller.h"
#include <algorithm>
#include <cstdlib>

namespace {
int sign(int value) {
    return (value > 0) - (value < 0);
}
}

Enemy_controller::Enemy_controller(Robot_roster& roster, Robot_mover& mover, Ability_executor& ability_executor,
                                   Battle_context& context, Random_generator& random_generator,
                                   ILogger& logger, std::vector<const IEnemy_ability_policy*> policies)
    : roster(roster), mover(mover), ability_executor(ability_executor), context(context),
      random_generator(random_generator), logger(logger), policies(std::move(policies)) {}

std::vector<Coordinates> Enemy_controller::build_candidates(const Coordinates& from, const Coordinates& player_pos) {
    int dx = player_pos.x - from.x;
    int dy = player_pos.y - from.y;

    std::vector<Coordinates> candidates;
    if (dx != 0) {
        candidates.push_back({from.x + sign(dx), from.y});
    }
    if (dy != 0) {
        candidates.push_back({from.x, from.y + sign(dy)});
    }
    if (std::abs(dy) > std::abs(dx)) {
        std::reverse(candidates.begin(), candidates.end());
    }

    std::vector<Coordinates> sides = {
        {from.x + 1, from.y},
        {from.x - 1, from.y},
        {from.x, from.y + 1},
        {from.x, from.y - 1}
    };
    std::shuffle(sides.begin(), sides.end(), random_generator.get_engine());
    candidates.insert(candidates.end(), sides.begin(), sides.end());

    return candidates;
}

bool Enemy_controller::is_occupied_by_enemy(const Coordinates& cell) const {
    const Robot* occupant = roster.find_at(cell);
    return occupant != nullptr && occupant->get_role() == Robot_role::enemy;
}

void Enemy_controller::use_abilities(Robot& enemy, const Robot& player) {
    for (const IEnemy_ability_policy* policy : policies) {
        if (enemy.get_ability_book().find(policy->get_ability()) == nullptr) {
            continue;
        }
        while (policy->wants_to_use(enemy, player, context)) {
            std::optional<Coordinates> target = policy->choose_target(enemy, player, context);
            Coordinates where = enemy.get_position();
            if (ability_executor.execute(enemy, policy->get_ability(), target) != Ability_result::success) {
                break;
            }
            logger.log(Log_level::game_info, "Enemy at " + position_text(where) + " used " + policy->get_ability().get_name()
                                                 + (target.has_value() ? " on " + position_text(*target) : std::string()));
        }
    }
}

void Enemy_controller::act_on_board(Robot& enemy, const Robot& player) {
    std::vector<Coordinates> candidates = build_candidates(enemy.get_position(), player.get_position());
    for (const Coordinates& cell : candidates) {
        if (is_occupied_by_enemy(cell)) {
            continue;
        }
        Coordinates from = enemy.get_position();
        Move_result result = mover.try_move(enemy, cell);
        if (result == Move_result::moved) {
            logger.log(Log_level::game_info, "Enemy moved from " + position_text(from) + " to " + position_text(cell));
            break;
        }
        if (result == Move_result::interacted) {
            logger.log(Log_level::game_info, "Enemy at " + position_text(from) + " attacked the player");
            break;
        }
    }
}

void Enemy_controller::execute_turn() {
    Robot* player = roster.find_player();
    if (player == nullptr) {
        return;
    }

    for (Robot* enemy : roster.get_all()) {
        if (!player->is_alive()) {
            break;
        }
        if (enemy->get_role() != Robot_role::enemy || !enemy->is_alive()) {
            continue;
        }

        use_abilities(*enemy, *player);

        if (enemy->get_speed() <= 0) {
            continue;
        }
        act_on_board(*enemy, *player);
    }
}
