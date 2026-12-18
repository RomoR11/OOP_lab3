#pragma once
#include "Cell_effect_applier.h"
#include "Coordinates.h"
#include "Game_field.h"
#include "Robot.h"
#include "Robot_roster.h"
#include <vector>

class Battle_context {
private:
    const Game_field& field;
    Robot_roster& roster;
    Cell_effect_applier& cell_effect_applier;

public:
    Battle_context(const Game_field& field, Robot_roster& roster, Cell_effect_applier& cell_effect_applier);

    bool is_cell_free(const Coordinates& coords) const;
    Robot* get_robot_at(const Coordinates& coords) const;
    std::vector<Robot*> get_robots_in_radius(const Coordinates& center, int radius) const;
    std::vector<Coordinates> get_free_cells_in_radius(const Coordinates& center, int radius) const;
    void enter_cell(Robot& robot);
};
