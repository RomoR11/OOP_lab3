#pragma once
#include "Coordinates.h"
#include "IAbility.h"
#include "Random_generator.h"
#include "Robot.h"
#include <vector>

class Robot_factory {
private:
    std::vector<const IAbility*> enemy_abilities;
    Random_generator& random_generator;

public:
    Robot_factory(std::vector<const IAbility*> enemy_abilities, Random_generator& random_generator);

    Robot* create_player(const Coordinates& position) const;
    Robot* create_enemy(const Coordinates& position, int rank = 1, int strength_percent = 100) const;
    Robot* create_blank(Robot_role role, const Coordinates& position) const;
};
