#include "Energy_item.h"
#include "Robot.h"

IItem* Energy_item::clone() const {
    return new Energy_item(*this);
}

std::string Energy_item::get_name() const {
    return "Energy cell";
}

void Energy_item::use(Robot& robot) {
    robot.restore_energy(energy_amount);
}
