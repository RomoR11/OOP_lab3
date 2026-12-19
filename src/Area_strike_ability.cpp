#include "Area_strike_ability.h"
#include "Battle_context.h"
#include "Robot.h"
#include <vector>

Area_strike_ability::Area_strike_ability(const IStatus& overload_status)
    : overload_status(overload_status), radius(base_radius) {}

IAbility* Area_strike_ability::clone() const {
    return new Area_strike_ability(*this);
}

std::string Area_strike_ability::get_name() const {
    return "Area strike";
}

std::string Area_strike_ability::get_upgrade_hint() const {
    return "bigger radius";
}

int Area_strike_ability::get_energy_cost() const {
    return energy_cost;
}

bool Area_strike_ability::requires_target() const {
    return false;
}

bool Area_strike_ability::can_upgrade() const {
    return radius < max_radius;
}

void Area_strike_ability::upgrade() {
    if (can_upgrade()) {
        ++radius;
    }
}

Ability_result Area_strike_ability::apply(Robot& user, Battle_context& context, const std::optional<Coordinates>&) {
    std::vector<Robot*> victims;
    for (Robot* robot : context.get_robots_in_radius(user.get_position(), radius)) {
        if (robot != &user) {
            victims.push_back(robot);
        }
    }
    if (victims.empty()) {
        return Ability_result::invalid_target;
    }

    for (Robot* victim : victims) {
        user.deal_damage_to(*victim, damage);
        if (victim->is_alive()) {
            victim->add_status(overload_status, overload_amount);
        }
    }
    return Ability_result::success;
}

int Area_strike_ability::get_level() const {
    return radius - base_radius;
}

bool Area_strike_ability::set_level(int level) {
    if (level < 0 || level > max_radius - base_radius) {
        return false;
    }
    radius = base_radius + level;
    return true;
}
