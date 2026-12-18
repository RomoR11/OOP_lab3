#pragma once
#include "IAbility.h"

class Heal_ability : public IAbility {
private:
    static constexpr int energy_cost = 15;
    static constexpr int base_heal = 20;
    static constexpr int heal_per_upgrade = 10;
    static constexpr int max_upgrades = 3;

    int upgrades;

public:
    Heal_ability();

    IAbility* clone() const override;
    Ability_kind get_kind() const override;
    int get_energy_cost() const override;
    bool requires_target() const override;
    bool can_upgrade() const override;
    void upgrade() override;
    Ability_result apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) override;
};
