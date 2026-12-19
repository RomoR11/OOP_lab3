#include "Health_item.h"
#include "Robot.h"

IItem* Health_item::clone() const {
    return new Health_item(*this);
}

std::string Health_item::get_name() const {
    return "Health potion";
}

void Health_item::use(Robot& robot) {
    robot.heal(heal_amount);
}
