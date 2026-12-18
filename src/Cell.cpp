#include "Cell.h"
#include <algorithm>

Cell::Cell(int passability_level) : passability_level(passability_level) {}

int Cell::get_passability_level() const {
    return passability_level;
}

bool Cell::is_passable() const {
    return passability_level > 0;
}

bool Cell::add_status_kind(Status_kind kind) {
    if (!is_passable() || status_kinds.size() >= max_statuses) {
        return false;
    }
    if (std::find(status_kinds.begin(), status_kinds.end(), kind) != status_kinds.end()) {
        return false;
    }
    status_kinds.push_back(kind);
    return true;
}

bool Cell::remove_random_status_kind(Random_generator& random_generator) {
    if (status_kinds.empty()) {
        return false;
    }
    int index = random_generator.get_int(0, static_cast<int>(status_kinds.size()) - 1);
    status_kinds.erase(status_kinds.begin() + index);
    return true;
}

const std::vector<Status_kind>& Cell::get_status_kinds() const {
    return status_kinds;
}
