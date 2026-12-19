#pragma once
#include "IAbility.h"
#include <vector>

class Ability_book {
private:
    std::vector<IAbility*> abilities;

public:
    Ability_book() = default;
    ~Ability_book();
    Ability_book(const Ability_book&) = delete;
    Ability_book& operator=(const Ability_book&) = delete;

    bool learn(const IAbility& prototype);
    IAbility* find(const IAbility& prototype) const;
    const std::vector<IAbility*>& get_all() const;
};
