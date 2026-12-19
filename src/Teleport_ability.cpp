#include "Teleport_ability.h"
#include "Battle_context.h"
#include "Robot.h"

Teleport_ability::Teleport_ability() : upgrades(0) {}

IAbility* Teleport_ability::clone() const {
    return new Teleport_ability(*this);
}

std::string Teleport_ability::get_name() const {
    return "Teleport";
}

std::string Teleport_ability::get_upgrade_hint() const {
    return "lower energy cost";
}

int Teleport_ability::get_energy_cost() const {
    return base_energy_cost - upgrades * cost_reduction_per_upgrade;
}

bool Teleport_ability::requires_target() const {
    return true;
}

bool Teleport_ability::can_upgrade() const {
    return upgrades < max_upgrades;
}

void Teleport_ability::upgrade() {
    if (can_upgrade()) {
        ++upgrades;
    }
}

Ability_result Teleport_ability::apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) {
    if (!target.has_value()) {
        return Ability_result::invalid_target;
    }
    int distance = user.get_position().chebyshev_distance(*target);
    if (distance == 0 || distance > radius) {
        return Ability_result::invalid_target;
    }
    if (!context.is_cell_free(*target)) {
        return Ability_result::invalid_target;
    }

    user.teleport_to(*target);
    context.enter_cell(user);
    return Ability_result::success;
}

int Teleport_ability::get_level() const {
    return upgrades;
}

bool Teleport_ability::set_level(int level) {
    if (level < 0 || level > max_upgrades) {
        return false;
    }
    upgrades = level;
    return true;
}
