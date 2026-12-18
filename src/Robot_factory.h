#pragma once
#include "Ability_factory.h"
#include "Coordinates.h"
#include "Random_generator.h"
#include "Robot.h"
#include "Status_registry.h"

class Robot_factory {
private:
    const Ability_factory& ability_factory;
    const Status_registry& status_registry;
    Random_generator& random_generator;

public:
    Robot_factory(const Ability_factory& ability_factory, const Status_registry& status_registry, Random_generator& random_generator);

    Robot* create_player(const Coordinates& position) const;
    Robot* create_enemy(const Coordinates& position) const;
};
