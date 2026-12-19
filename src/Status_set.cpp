#include "Status_set.h"
#include <algorithm>
#include <cstddef>

Status_set::Status_set() : loop_depth(0) {}

void Status_set::remove_expired() {
    if (loop_depth > 0) {
        return;
    }
    entries.erase(
        std::remove_if(entries.begin(), entries.end(),
                       [](const Status_entry& entry) { return entry.amount <= 0; }),
        entries.end());
}

void Status_set::apply(const IStatus& status, int amount, Robot& robot) {
    Status_entry incoming{&status, amount};

    Status_event applied{Status_event_type::applied, robot, 0, false};
    status.act(applied, incoming.amount);
    if (incoming.amount <= 0) {
        return;
    }

    remove_expired();

    for (Status_entry& entry : entries) {
        if (entry.status == &status) {
            entry.amount += incoming.amount;
            Status_event merged{Status_event_type::merge, robot, incoming.amount, false};
            entry.status->act(merged, entry.amount);
            return;
        }
    }
    entries.push_back(incoming);
}

void Status_set::restore(const IStatus& status, int amount) {
    if (amount > 0) {
        entries.push_back(Status_entry{&status, amount});
    }
}

void Status_set::clear() {
    if (loop_depth == 0) {
        entries.clear();
    }
}

const std::vector<Status_entry>& Status_set::get_entries() const {
    return entries;
}

void Status_set::dispatch(Status_event& event) {
    ++loop_depth;
    for (std::size_t i = 0; i < entries.size(); ++i) {
        entries[i].status->act(event, entries[i].amount);
    }
    --loop_depth;
    remove_expired();
}
