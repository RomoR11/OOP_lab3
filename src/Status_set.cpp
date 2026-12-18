#include "Status_set.h"
#include <algorithm>
#include <cstddef>

Status_set::Status_set(const Status_registry& registry) : registry(registry), loop_depth(0) {}

void Status_set::remove_expired() {
    if (loop_depth > 0) {
        return;
    }
    entries.erase(
        std::remove_if(entries.begin(), entries.end(),
                       [](const Status_entry& entry) { return entry.amount <= 0; }),
        entries.end());
}

void Status_set::apply(Status_kind kind, int amount, Robot& robot) {
    Status_blueprint blueprint = registry.get(kind);
    Status_entry incoming{kind, amount, blueprint.action};

    Status_event applied{Status_event_type::applied, robot, 0, false};
    incoming.action->act(applied, incoming.amount);
    if (incoming.amount <= 0) {
        return;
    }

    remove_expired();

    for (Status_entry& entry : entries) {
        if (entry.kind == kind) {
            entry.amount += incoming.amount;
            Status_event merged{Status_event_type::merge, robot, incoming.amount, false};
            entry.action->act(merged, entry.amount);
            return;
        }
    }
    entries.push_back(incoming);
}

void Status_set::dispatch(Status_event& event) {
    ++loop_depth;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        entries[i].action->act(event, entries[i].amount);
    }
    --loop_depth;
    remove_expired();
}
