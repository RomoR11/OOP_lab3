#pragma once
#include "IStatus.h"
#include "Item_factory.h"
#include "Random_generator.h"
#include "Status_kind.h"
#include <vector>

struct Status_blueprint {
    const IStatus* action;
    int default_amount;
};

class Status_registry {
private:
    struct Entry {
        Status_kind kind;
        IStatus* action;
        int default_amount;
    };

    std::vector<Entry> entries;

    void register_status(Status_kind kind, IStatus* action, int default_amount);
    void clear();

public:
    Status_registry(const Item_factory& item_factory, Random_generator& random_generator);
    ~Status_registry();
    Status_registry(const Status_registry&) = delete;
    Status_registry& operator=(const Status_registry&) = delete;

    Status_blueprint get(Status_kind kind) const;
};
