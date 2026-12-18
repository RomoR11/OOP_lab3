#include "Item_pickup_status.h"
#include "Robot.h"

Item_pickup_status::Item_pickup_status(const Item_factory& item_factory, Random_generator& random_generator)
    : item_factory(item_factory), random_generator(random_generator) {}

void Item_pickup_status::act(Status_event& event, int& amount) const {
    if (event.type != Status_event_type::applied) {
        return;
    }
    amount = 0;
    if (event.robot.get_role() != Robot_role::player) {
        return;
    }
    event.robot.get_inventory().add(item_factory.create_random(random_generator));
}
