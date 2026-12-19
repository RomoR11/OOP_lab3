#pragma once
#include "IAbility.h"

class Teleport_ability : public IAbility {
public:
    static constexpr int radius = 5;

private:
    static constexpr int base_energy_cost = 20;
    static constexpr int cost_reduction_per_upgrade = 5;
    static constexpr int max_upgrades = 3;

    int upgrades;

public:
    Teleport_ability();

    IAbility* clone() const override;
    std::string get_name() const override;
    std::string get_upgrade_hint() const override;
    int get_energy_cost() const override;
    bool requires_target() const override;
    bool can_upgrade() const override;
    void upgrade() override;
    int get_level() const override;
    bool set_level(int level) override;
    Ability_result apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) override;
};
