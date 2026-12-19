#include "Slow_status.h"

void Slow_status::act(Status_event& event, int& amount) const {
    if (event.type == Status_event_type::move) {
        event.blocked = true;
    } else if (event.type == Status_event_type::turn_end) {
        --amount;
    }
}
