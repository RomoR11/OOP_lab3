#pragma once
#include "Ability_result.h"
#include "Battle_context.h"
#include "Coordinates.h"
#include "IAbility.h"
#include "Robot.h"
#include <optional>

class Ability_executor {
private:
    Battle_context& context;

public:
    explicit Ability_executor(Battle_context& context);

    Ability_result execute(Robot& user, const IAbility& ability, const std::optional<Coordinates>& target);
};
