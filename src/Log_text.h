#pragma once
#include "Ability_result.h"
#include <string>

inline std::string ability_result_text(Ability_result result) {
    switch (result) {
        case Ability_result::success: return "success";
        case Ability_result::not_learned: return "the ability is not learned";
        case Ability_result::not_enough_energy: return "not enough energy";
        case Ability_result::overloaded: return "the robot is overloaded";
        case Ability_result::invalid_target: return "invalid target";
        case Ability_result::turn_limit: return "only one ability per turn is allowed";
    }
    return "unknown";
}
