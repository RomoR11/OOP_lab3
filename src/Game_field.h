#pragma once
#include <vector>
#include <stdexcept>
#include "Coordinates.h"
#include "Cell.h"
#include "Cell_status_generator.h"

class Game_field {
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> grid;

    bool is_interior(const Coordinates& coords) const;
    void place_interior_cell(const Coordinates& coords, int passability_level);
    void place_cells();
    void place_statuses(Cell_status_generator& status_generator);

public:
    Game_field(int width, int height, Cell_status_generator& status_generator);

    int get_width() const;
    int get_height() const;

    bool is_valid_coordinates(const Coordinates& coords) const;
    bool is_passable(const Coordinates& coords) const;
    bool is_apply_status(const Coordinates& coords) const;
    int get_passability_level(const Coordinates& coords) const;
    Cell* find_cell(const Coordinates& coords);
    const Cell* find_cell(const Coordinates& coords) const;
};
