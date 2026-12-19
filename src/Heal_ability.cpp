#include "Heal_ability.h"
#include "Robot.h"

Heal_ability::Heal_ability(const IStatus& shield_status)
    : shield_status(shield_status), upgrades(0) {}

IAbility* Heal_ability::clone() const {
    return new Heal_ability(*this);
}

std::string Heal_ability::get_name() const {
    return "Heal";
}

std::string Heal_ability::get_upgrade_hint() const {
    return "more healing";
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
        user.add_status(shield_status, excess);
    }
    return Ability_result::success;
}

int Heal_ability::get_level() const {
    return upgrades;
}

bool Heal_ability::set_level(int level) {
    if (level < 0 || level > max_upgrades) {
        return false;
    }
    upgrades = level;
    return true;
}
