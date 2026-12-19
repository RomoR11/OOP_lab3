#pragma once
#include "Battle_context.h"
#include "Coordinates.h"
#include "IAbility.h"
#include "Robot.h"
#include <optional>

class IEnemy_ability_policy {
public:
    virtual ~IEnemy_ability_policy() {}

    virtual const IAbility& get_ability() const = 0;
    virtual bool wants_to_use(const Robot& user, const Robot& player, const Battle_context& context) const = 0;
    virtual std::optional<Coordinates> choose_target(const Robot& user, const Robot& player, const Battle_context& context) const = 0;
};
