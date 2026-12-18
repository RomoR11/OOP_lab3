#pragma once
#include "Ability_kind.h"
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
    IAbility* find(Ability_kind kind) const;
    const std::vector<IAbility*>& get_all() const;
};
