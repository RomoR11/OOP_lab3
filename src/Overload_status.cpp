#include "Overload_status.h"
#include <algorithm>

void Overload_status::act(Status_event& event, int& amount) const {
    if (event.type == Status_event_type::ability && amount > 0) {
        event.blocked = true;
        amount = 0;
    } else if (event.type == Status_event_type::merge) {
        amount = std::min(amount, 1);
    }
}
