#include "Burning_status.h"
#include "Robot.h"

void Burning_status::act(Status_event& event, int& amount) const {
    if (event.type != Status_event_type::turn_end || amount <= 0) {
        return;
    }
    --amount;
    event.robot.take_damage(damage_per_turn);
}
