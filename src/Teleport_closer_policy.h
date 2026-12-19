#pragma once
#include "IEnemy_ability_policy.h"

class Teleport_closer_policy : public IEnemy_ability_policy {
private:
    const IAbility& ability;

public:
    explicit Teleport_closer_policy(const IAbility& ability);

    const IAbility& get_ability() const override;
    bool wants_to_use(const Robot& user, const Robot& player, const Battle_context& context) const override;
    std::optional<Coordinates> choose_target(const Robot& user, const Robot& player, const Battle_context& context) const override;
};
