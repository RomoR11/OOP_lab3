#include "Status_registry.h"
#include "Attack_boost_status.h"
#include "Burning_status.h"
#include "Item_pickup_status.h"
#include "Overload_status.h"
#include "Shield_status.h"
#include "Slow_status.h"
#include <stdexcept>

namespace {
constexpr int slow_amount = 1;
constexpr int overload_amount = 1;
constexpr int burning_amount = 3;
constexpr int shield_amount = 10;
constexpr int pickup_amount = 1;
}

Status_registry::Status_registry(const Item_factory& item_factory, Random_generator& random_generator) {
    try {
        register_status(Status_kind::slow, new Slow_status(), slow_amount);
        register_status(Status_kind::overload, new Overload_status(), overload_amount);
        register_status(Status_kind::burning, new Burning_status(), burning_amount);
        register_status(Status_kind::shield, new Shield_status(), shield_amount);
        register_status(Status_kind::item_pickup, new Item_pickup_status(item_factory, random_generator), pickup_amount);
        register_status(Status_kind::attack_boost, new Attack_boost_status(), Attack_boost_status::default_turns);
    } catch (...) {
        clear();
        throw;
    }
}

Status_registry::~Status_registry() {
    clear();
}

void Status_registry::register_status(Status_kind kind, IStatus* action, int default_amount) {
    try {
        entries.push_back(Entry{kind, action, default_amount});
    } catch (...) {
        delete action;
        throw;
    }
}

void Status_registry::clear() {
    for (Entry& entry : entries) {
        delete entry.action;
    }
    entries.clear();
}

Status_blueprint Status_registry::get(Status_kind kind) const {
    for (const Entry& entry : entries) {
        if (entry.kind == kind) {
            return Status_blueprint{entry.action, entry.default_amount};
        }
    }
    throw std::out_of_range("No status registered for this kind");
}
