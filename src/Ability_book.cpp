#include "Ability_book.h"

Ability_book::~Ability_book() {
    for (IAbility* ability : abilities) {
        delete ability;
    }
}

bool Ability_book::learn(const IAbility& prototype) {
    if (find(prototype.get_kind()) != nullptr) {
        return false;
    }
    IAbility* copy = prototype.clone();
    try {
        abilities.push_back(copy);
    } catch (...) {
        delete copy;
        throw;
    }
    return true;
}

IAbility* Ability_book::find(Ability_kind kind) const {
    for (IAbility* ability : abilities) {
        if (ability->get_kind() == kind) {
            return ability;
        }
    }
    return nullptr;
}

const std::vector<IAbility*>& Ability_book::get_all() const {
    return abilities;
}
