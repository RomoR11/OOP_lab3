#include "Item_factory.h"
#include "Attack_boost_item.h"
#include "Energy_item.h"
#include "Health_item.h"
#include <stdexcept>

Item_factory::Item_factory() {
    try {
        register_prototype(new Health_item());
        register_prototype(new Energy_item());
        register_prototype(new Attack_boost_item());
    } catch (...) {
        clear();
        throw;
    }
}

Item_factory::~Item_factory() {
    clear();
}

void Item_factory::register_prototype(IItem* prototype) {
    try {
        prototypes.push_back(prototype);
    } catch (...) {
        delete prototype;
        throw;
    }
}

void Item_factory::clear() {
    for (IItem* prototype : prototypes) {
        delete prototype;
    }
    prototypes.clear();
}

IItem* Item_factory::create(Item_kind kind) const {
    for (const IItem* prototype : prototypes) {
        if (prototype->get_kind() == kind) {
            return prototype->clone();
        }
    }
    throw std::out_of_range("No prototype registered for this item kind");
}

IItem* Item_factory::create_random(Random_generator& random_generator) const {
    int index = random_generator.get_int(0, static_cast<int>(prototypes.size()) - 1);
    return prototypes[index]->clone();
}
