#include "Item_factory.h"
#include "Attack_boost_item.h"
#include "Energy_item.h"
#include "Health_item.h"

Item_factory::Item_factory(const IStatus& attack_boost_status) {
    try {
        register_prototype(new Health_item());
        register_prototype(new Energy_item());
        register_prototype(new Attack_boost_item(attack_boost_status));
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

IItem* Item_factory::create_random(Random_generator& random_generator) const {
    int index = random_generator.get_int(0, static_cast<int>(prototypes.size()) - 1);
    return prototypes[index]->clone();
}

IItem* Item_factory::create_by_name(const std::string& name) const {
    for (const IItem* prototype : prototypes) {
        if (prototype->get_name() == name) {
            return prototype->clone();
        }
    }
    return nullptr;
}
