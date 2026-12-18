#pragma once
#include "Ability_kind.h"
#include "Battle_context.h"
#include "Coordinates.h"
#include "Robot.h"
#include <optional>

class IEnemy_ability_policy {
public:
    virtual ~IEnemy_ability_policy() {}

    virtual Ability_kind get_kind() const = 0;
    virtual bool wants_to_use(const Robot& user, const Robot& player, const Battle_context& context) const = 0;
    virtual std::optional<Coordinates> choose_target(const Robot& user, const Robot& player, const Battle_context& context) const = 0;
};
