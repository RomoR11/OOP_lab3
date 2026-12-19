#pragma once
#include "IItem.h"
#include "IStatus.h"
#include "Random_generator.h"
#include <string>
#include <vector>

class Item_factory {
private:
    std::vector<IItem*> prototypes;

    void register_prototype(IItem* prototype);
    void clear();

public:
    explicit Item_factory(const IStatus& attack_boost_status);
    ~Item_factory();
    Item_factory(const Item_factory&) = delete;
    Item_factory& operator=(const Item_factory&) = delete;

    IItem* create_random(Random_generator& random_generator) const;
    IItem* create_by_name(const std::string& name) const;
};
