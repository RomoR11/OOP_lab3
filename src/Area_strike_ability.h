#pragma once
#include "IAbility.h"
#include "IStatus.h"

class Area_strike_ability : public IAbility {
private:
    static constexpr int base_radius = 1;
    static constexpr int max_radius = 3;
    static constexpr int energy_cost = 25;
    static constexpr int damage = 10;
    static constexpr int overload_amount = 1;

    const IStatus& overload_status;
    int radius;

public:
    explicit Area_strike_ability(const IStatus& overload_status);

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
