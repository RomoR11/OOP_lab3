#include "Heal_on_damage_policy.h"

Ability_kind Heal_on_damage_policy::get_kind() const {
    return Ability_kind::heal;
}

bool Heal_on_damage_policy::wants_to_use(const Robot& user, const Robot&, const Battle_context&) const {
    return user.get_current_health() < user.get_max_health();
}

std::optional<Coordinates> Heal_on_damage_policy::choose_target(const Robot&, const Robot&, const Battle_context&) const {
    return std::nullopt;
}
