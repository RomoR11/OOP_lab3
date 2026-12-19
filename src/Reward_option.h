#pragma once
#include "IAbility.h"

enum class Reward_type {
    learn,
    upgrade
};

struct Reward_option {
    Reward_type type;
    const IAbility* ability;
};
