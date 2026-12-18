#include "Energy_item.h"
#include "Robot.h"

IItem* Energy_item::clone() const {
    return new Energy_item(*this);
}

Item_kind Energy_item::get_kind() const {
    return Item_kind::energy;
}

void Energy_item::use(Robot& robot) {
    robot.restore_energy(energy_amount);
}
