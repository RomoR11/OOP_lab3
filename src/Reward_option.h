#pragma once
#include "Ability_kind.h"

enum class Reward_type {
    learn,
    upgrade
};

struct Reward_option {
    Reward_type type;
    Ability_kind kind;
};
