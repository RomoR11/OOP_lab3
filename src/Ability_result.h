#pragma once

enum class Ability_result {
    success,
    not_learned,
    not_enough_energy,
    overloaded,
    invalid_target,
    turn_limit
};
