#include "Heal_ability.h"
#include "Robot.h"

Heal_ability::Heal_ability() : upgrades(0) {}

IAbility* Heal_ability::clone() const {
    return new Heal_ability(*this);
}

Ability_kind Heal_ability::get_kind() const {
    return Ability_kind::heal;
}

int Heal_ability::get_energy_cost() const {
    return energy_cost;
}

bool Heal_ability::requires_target() const {
    return false;
}

bool Heal_ability::can_upgrade() const {
    return upgrades < max_upgrades;
}

void Heal_ability::upgrade() {
    if (can_upgrade()) {
        ++upgrades;
    }
}

Ability_result Heal_ability::apply(Robot& user, Battle_context&, const std::optional<Coordinates>&) {
    int excess = user.heal(base_heal + upgrades * heal_per_upgrade);
    if (excess > 0) {
        user.add_status(Status_kind::shield, excess);
    }
    return Ability_result::success;
}
