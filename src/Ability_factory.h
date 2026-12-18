#pragma once
#include "Ability_kind.h"
#include "IAbility.h"
#include <vector>

class Ability_factory {
private:
    std::vector<IAbility*> prototypes;

    void register_prototype(IAbility* prototype);
    void clear();

public:
    Ability_factory();
    ~Ability_factory();
    Ability_factory(const Ability_factory&) = delete;
    Ability_factory& operator=(const Ability_factory&) = delete;

    const IAbility& get_prototype(Ability_kind kind) const;
    const std::vector<IAbility*>& get_all() const;
};
