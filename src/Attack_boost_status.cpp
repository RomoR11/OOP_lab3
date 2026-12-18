#include "Attack_boost_status.h"

void Attack_boost_status::act(Status_event& event, int& amount) const {
    if (amount <= 0) {
        return;
    }
    if (event.type == Status_event_type::attack_query) {
        event.value += bonus;
    } else if (event.type == Status_event_type::turn_end) {
        --amount;
    }
}
