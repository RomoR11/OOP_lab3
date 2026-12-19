#include "Ranged_strike_ability.h"
#include "Battle_context.h"
#include "Robot.h"

Ranged_strike_ability::Ranged_strike_ability(const IStatus& burning_status)
    : burning_status(burning_status), upgrades(0) {}

IAbility* Ranged_strike_ability::clone() const {
    return new Ranged_strike_ability(*this);
}

std::string Ranged_strike_ability::get_name() const {
    return "Ranged strike";
}

std::string Ranged_strike_ability::get_upgrade_hint() const {
    return "more damage";
}

int Ranged_strike_ability::get_energy_cost() const {
    return energy_cost;
}

bool Ranged_strike_ability::requires_target() const {
    return true;
}

bool Ranged_strike_ability::can_upgrade() const {
    return upgrades < max_upgrades;
}

void Ranged_strike_ability::upgrade() {
    if (can_upgrade()) {
        ++upgrades;
    }
}

Ability_result Ranged_strike_ability::apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) {
    if (!target.has_value()) {
        return Ability_result::invalid_target;
    }
    if (user.get_position().chebyshev_distance(*target) > range) {
        return Ability_result::invalid_target;
    }

    Robot* victim = context.get_robot_at(*target);
    if (victim == nullptr || victim == &user) {
        return Ability_result::invalid_target;
    }

    user.deal_damage_to(*victim, base_damage + upgrades * damage_per_upgrade);
    if (victim->is_alive()) {
        victim->add_status(burning_status, burning_turns);
    }
    return Ability_result::success;
}

int Ranged_strike_ability::get_level() const {
    return upgrades;
}

bool Ranged_strike_ability::set_level(int level) {
    if (level < 0 || level > max_upgrades) {
        return false;
    }
    upgrades = level;
    return true;
}
