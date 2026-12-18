#pragma once
#include "IItem.h"
#include "Item_kind.h"
#include "Random_generator.h"
#include <vector>

class Item_factory {
private:
    std::vector<IItem*> prototypes;

    void register_prototype(IItem* prototype);
    void clear();

public:
    Item_factory();
    ~Item_factory();
    Item_factory(const Item_factory&) = delete;
    Item_factory& operator=(const Item_factory&) = delete;

    IItem* create(Item_kind kind) const;
    IItem* create_random(Random_generator& random_generator) const;
};
