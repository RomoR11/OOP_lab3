#include "Inventory.h"
#include <stdexcept>

Inventory::Inventory(int capacity) : capacity(capacity < 0 ? 0 : capacity) {}

Inventory::~Inventory() {
    for (IItem* item : items) {
        delete item;
    }
}

bool Inventory::add(IItem* item) {
    if (item == nullptr) {
        throw std::invalid_argument("Cannot add a null item");
    }
    if (get_count() >= capacity) {
        delete item;
        return false;
    }
    try {
        items.push_back(item);
    } catch (...) {
        delete item;
        throw;
    }
    return true;
}

bool Inventory::use(int index, Robot& robot) {
    if (index < 0 || index >= get_count()) {
        return false;
    }
    IItem* item = items[index];
    items.erase(items.begin() + index);
    try {
        item->use(robot);
    } catch (...) {
        delete item;
        throw;
    }
    delete item;
    return true;
}

int Inventory::get_capacity() const {
    return capacity;
}

int Inventory::get_count() const {
    return static_cast<int>(items.size());
}

const std::vector<IItem*>& Inventory::get_all() const {
    return items;
}
