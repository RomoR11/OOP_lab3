#include "Robot_factory.h"

namespace {
constexpr int player_inventory_capacity = 5;
constexpr int enemy_inventory_capacity = 0;
}

Robot_factory::Robot_factory(const Ability_factory& ability_factory, const Status_registry& status_registry, Random_generator& random_generator)
    : ability_factory(ability_factory), status_registry(status_registry), random_generator(random_generator) {}

Robot* Robot_factory::create_player(const Coordinates& position) const {
    return new Robot(100, 25, 50, 100, 3, player_inventory_capacity, position, Robot_role::player, status_registry);
}

Robot* Robot_factory::create_enemy(const Coordinates& position) const {
    Robot* enemy = new Robot(50, 10, 30, 80, 2, enemy_inventory_capacity, position, Robot_role::enemy, status_registry);
    Ability_kind kind = random_generator.get_int(0, 1) == 0 ? Ability_kind::heal : Ability_kind::teleport;
    try {
        enemy->get_ability_book().learn(ability_factory.get_prototype(kind));
    } catch (...) {
        delete enemy;
        throw;
    }
    return enemy;
}
