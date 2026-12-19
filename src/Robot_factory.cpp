#include "Robot_factory.h"

namespace {
constexpr int player_inventory_capacity = 5;
constexpr int enemy_inventory_capacity = 0;
}

Robot_factory::Robot_factory(std::vector<const IAbility*> enemy_abilities, Random_generator& random_generator)
    : enemy_abilities(std::move(enemy_abilities)), random_generator(random_generator) {}

Robot* Robot_factory::create_player(const Coordinates& position) const {
    return new Robot(100, 25, 50, 100, 3, player_inventory_capacity, position, Robot_role::player);
}

Robot* Robot_factory::create_enemy(const Coordinates& position) const {
    Robot* enemy = new Robot(50, 10, 30, 80, 2, enemy_inventory_capacity, position, Robot_role::enemy);
    if (enemy_abilities.empty()) {
        return enemy;
    }
    int index = random_generator.get_int(0, static_cast<int>(enemy_abilities.size()) - 1);
    try {
        enemy->get_ability_book().learn(*enemy_abilities[index]);
    } catch (...) {
        delete enemy;
        throw;
    }
    return enemy;
}
