#pragma once
#include "Game_field.h"
#include "Random_generator.h"
#include "Robot.h"
#include "Status_registry.h"

class Cell_effect_applier {
private:
    Game_field& field;
    const Status_registry& status_registry;
    Random_generator& random_generator;

public:
    Cell_effect_applier(Game_field& field, const Status_registry& status_registry, Random_generator& random_generator);

    void apply(Robot& robot);
};
