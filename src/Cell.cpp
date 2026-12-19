#include "Cell.h"

Cell::Cell(int passability_level) : passability_level(passability_level) {}

int Cell::get_passability_level() const {
    return passability_level;
}

bool Cell::is_passable() const {
    return passability_level > 0;
}

bool Cell::add_status(const Cell_status& status) {
    if (!is_passable() || statuses.size() >= max_statuses) {
        return false;
    }
    for (const Cell_status& existing : statuses) {
        if (existing.status == status.status) {
            return false;
        }
    }
    statuses.push_back(status);
    return true;
}

bool Cell::remove_random_status(Random_generator& random_generator) {
    if (statuses.empty()) {
        return false;
    }
    int index = random_generator.get_int(0, static_cast<int>(statuses.size()) - 1);
    statuses.erase(statuses.begin() + index);
    return true;
}

const std::vector<Cell_status>& Cell::get_statuses() const {
    return statuses;
}
