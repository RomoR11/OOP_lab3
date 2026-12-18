#pragma once
#include "IStatus.h"
#include "Status_event.h"
#include "Status_kind.h"
#include "Status_registry.h"
#include <vector>

class Robot;

struct Status_entry {
    Status_kind kind;
    int amount;
    const IStatus* action;
};

class Status_set {
private:
    const Status_registry& registry;
    std::vector<Status_entry> entries;
    int loop_depth;

    void remove_expired();

public:
    explicit Status_set(const Status_registry& registry);
    Status_set(const Status_set&) = delete;
    Status_set& operator=(const Status_set&) = delete;

    void apply(Status_kind kind, int amount, Robot& robot);
    void dispatch(Status_event& event);
};
