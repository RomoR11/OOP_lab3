#include "Heal_on_damage_policy.h"

Heal_on_damage_policy::Heal_on_damage_policy(const IAbility& ability) : ability(ability) {}

const IAbility& Heal_on_damage_policy::get_ability() const {
    return ability;
}

bool Heal_on_damage_policy::wants_to_use(const Robot& user, const Robot&, const Battle_context&) const {
    return user.get_current_health() < user.get_max_health();
}

std::optional<Coordinates> Heal_on_damage_policy::choose_target(const Robot&, const Robot&, const Battle_context&) const {
    return std::nullopt;
}
