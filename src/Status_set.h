#pragma once
#include "IStatus.h"
#include "Status_event.h"
#include <vector>

class Robot;

struct Status_entry {
    const IStatus* status;
    int amount;
};

class Status_set {
private:
    std::vector<Status_entry> entries;
    int loop_depth;

    void remove_expired();

public:
    Status_set();
    Status_set(const Status_set&) = delete;
    Status_set& operator=(const Status_set&) = delete;

    void apply(const IStatus& status, int amount, Robot& robot);
    void restore(const IStatus& status, int amount);
    void dispatch(Status_event& event);
    void clear();
    const std::vector<Status_entry>& get_entries() const;
};
