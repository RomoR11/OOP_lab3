#pragma once
#include "IItem.h"
#include <vector>

class Robot;

class Inventory {
private:
    int capacity;
    std::vector<IItem*> items;

public:
    explicit Inventory(int capacity);
    ~Inventory();
    Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;

    bool add(IItem* item);
    bool use(int index, Robot& robot);
    int get_capacity() const;
    int get_count() const;
    const std::vector<IItem*>& get_all() const;
};
