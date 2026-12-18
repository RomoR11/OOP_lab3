#pragma once
#include "Ability_kind.h"
#include "Ability_result.h"
#include "Coordinates.h"
#include <optional>

class Robot;
class Battle_context;

class IAbility {
public:
    virtual ~IAbility() {}

    virtual IAbility* clone() const = 0;
    virtual Ability_kind get_kind() const = 0;
    virtual int get_energy_cost() const = 0;
    virtual bool requires_target() const = 0;
    virtual bool can_upgrade() const = 0;
    virtual void upgrade() = 0;
    virtual Ability_result apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) = 0;
};
