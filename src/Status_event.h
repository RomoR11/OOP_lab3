#pragma once
#include "Status_kind.h"

class Robot;

enum class Status_event_type {
    applied,
    turn_end,
    damage,
    move,
    ability,
    attack_query,
    merge
};

struct Status_event {
    Status_event_type type;
    Robot& robot;
    int value;
    bool blocked;
};

