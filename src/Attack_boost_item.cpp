#include "Attack_boost_item.h"
#include "Robot.h"

Attack_boost_item::Attack_boost_item(const IStatus& attack_boost_status)
    : attack_boost_status(attack_boost_status) {}

IItem* Attack_boost_item::clone() const {
    return new Attack_boost_item(*this);
}

std::string Attack_boost_item::get_name() const {
    return "Attack boost";
}

void Attack_boost_item::use(Robot& robot) {
    robot.add_status(attack_boost_status, boost_turns);
}
