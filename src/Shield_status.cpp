#include "Shield_status.h"
#include <algorithm>

void Shield_status::act(Status_event& event, int& amount) const {
    if (event.type != Status_event_type::damage || event.value <= 0 || amount <= 0) {
        return;
    }
    int absorbed = std::min(event.value, amount);
    amount -= absorbed;
    event.value -= absorbed;
}
