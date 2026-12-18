#include "Teleport_closer_policy.h"
#include "Teleport_ability.h"

Ability_kind Teleport_closer_policy::get_kind() const {
    return Ability_kind::teleport;
}

bool Teleport_closer_policy::wants_to_use(const Robot& user, const Robot& player, const Battle_context& context) const {
    return choose_target(user, player, context).has_value();
}

std::optional<Coordinates> Teleport_closer_policy::choose_target(const Robot& user, const Robot& player, const Battle_context& context) const {
    Coordinates origin = user.get_position();
    Coordinates goal = player.get_position();
    int best_distance = origin.manhattan_distance(goal);
    std::optional<Coordinates> best;
    for (const Coordinates& cell : context.get_free_cells_in_radius(origin, Teleport_ability::radius)) {
        int distance = cell.manhattan_distance(goal);
        if (distance < best_distance) {
            best_distance = distance;
            best = cell;
        }
    }
    return best;
}
