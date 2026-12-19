#pragma once
#include "IStatus.h"
#include <string>
#include <vector>

struct Status_info {
    std::string name;
    const IStatus* status;
    int default_amount;
    bool on_cells;
};

class Status_catalog {
private:
    std::vector<Status_info> entries;

public:
    void add(const std::string& name, const IStatus& status, int default_amount, bool on_cells);

    const Status_info* find(const std::string& name) const;
    const Status_info* find(const IStatus* status) const;
    const std::vector<Status_info>& get_all() const;
};
