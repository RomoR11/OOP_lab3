#pragma once
#include "IAbility.h"
#include "IStatus.h"

class Ranged_strike_ability : public IAbility {
private:
    static constexpr int range = 3;
    static constexpr int energy_cost = 20;
    static constexpr int base_damage = 20;
    static constexpr int damage_per_upgrade = 10;
    static constexpr int max_upgrades = 3;
    static constexpr int burning_turns = 3;

    const IStatus& burning_status;
    int upgrades;

public:
    explicit Ranged_strike_ability(const IStatus& burning_status);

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
