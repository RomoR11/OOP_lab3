#include "Health_item.h"
#include "Robot.h"

IItem* Health_item::clone() const {
    return new Health_item(*this);
}

Item_kind Health_item::get_kind() const {
    return Item_kind::health;
}

void Health_item::use(Robot& robot) {
    robot.heal(heal_amount);
}
