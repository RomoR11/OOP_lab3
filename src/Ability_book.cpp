#include "Ability_book.h"
#include <typeinfo>

Ability_book::~Ability_book() {
    for (IAbility* ability : abilities) {
        delete ability;
    }
}

bool Ability_book::learn(const IAbility& prototype) {
    if (find(prototype) != nullptr) {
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

IAbility* Ability_book::find(const IAbility& prototype) const {
    for (IAbility* ability : abilities) {
        if (typeid(*ability) == typeid(prototype)) {
            return ability;
        }
    }
    return nullptr;
}

const std::vector<IAbility*>& Ability_book::get_all() const {
    return abilities;
}
