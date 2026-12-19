#include "Status_catalog.h"

void Status_catalog::add(const std::string& name, const IStatus& status, int default_amount, bool on_cells) {
    entries.push_back(Status_info{name, &status, default_amount, on_cells});
}

const Status_info* Status_catalog::find(const std::string& name) const {
    for (const Status_info& entry : entries) {
        if (entry.name == name) {
            return &entry;
        }
    }
    return nullptr;
}

const Status_info* Status_catalog::find(const IStatus* status) const {
    for (const Status_info& entry : entries) {
        if (entry.status == status) {
            return &entry;
        }
    }
    return nullptr;
}

const std::vector<Status_info>& Status_catalog::get_all() const {
    return entries;
}
