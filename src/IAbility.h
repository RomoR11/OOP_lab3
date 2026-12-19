#pragma once
#include "Ability_result.h"
#include "Coordinates.h"
#include <optional>
#include <string>

class Robot;
class Battle_context;

class IAbility {
public:
    virtual ~IAbility() {}

    virtual IAbility* clone() const = 0;
    virtual std::string get_name() const = 0;
    virtual std::string get_upgrade_hint() const = 0;
    virtual int get_energy_cost() const = 0;
    virtual bool requires_target() const = 0;
    virtual bool can_upgrade() const = 0;
    virtual void upgrade() = 0;
    virtual int get_level() const = 0;
    virtual bool set_level(int level) = 0;
    virtual Ability_result apply(Robot& user, Battle_context& context, const std::optional<Coordinates>& target) = 0;
};
