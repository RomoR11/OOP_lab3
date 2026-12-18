#include "Attack_boost_item.h"
#include "Attack_boost_status.h"
#include "Robot.h"

IItem* Attack_boost_item::clone() const {
    return new Attack_boost_item(*this);
}

Item_kind Attack_boost_item::get_kind() const {
    return Item_kind::attack_boost;
}

void Attack_boost_item::use(Robot& robot) {
    robot.add_status(Status_kind::attack_boost, Attack_boost_status::default_turns);
}
