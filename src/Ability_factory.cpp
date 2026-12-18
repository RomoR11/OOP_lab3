#include "Ability_factory.h"
#include "Area_strike_ability.h"
#include "Heal_ability.h"
#include "Ranged_strike_ability.h"
#include "Teleport_ability.h"
#include <stdexcept>

Ability_factory::Ability_factory() {
    try {
        register_prototype(new Area_strike_ability());
        register_prototype(new Ranged_strike_ability());
        register_prototype(new Heal_ability());
        register_prototype(new Teleport_ability());
    } catch (...) {
        clear();
        throw;
    }
}

Ability_factory::~Ability_factory() {
    clear();
}

void Ability_factory::register_prototype(IAbility* prototype) {
    try {
        prototypes.push_back(prototype);
    } catch (...) {
        delete prototype;
        throw;
    }
}

void Ability_factory::clear() {
    for (IAbility* prototype : prototypes) {
        delete prototype;
    }
    prototypes.clear();
}

const IAbility& Ability_factory::get_prototype(Ability_kind kind) const {
    for (const IAbility* prototype : prototypes) {
        if (prototype->get_kind() == kind) {
            return *prototype;
        }
    }
    throw std::out_of_range("No prototype registered for this ability kind");
}

const std::vector<IAbility*>& Ability_factory::get_all() const {
    return prototypes;
}
