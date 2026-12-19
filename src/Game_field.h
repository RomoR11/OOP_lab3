#pragma once
#include "Cell.h"
#include "Coordinates.h"
#include <stdexcept>
#include <vector>

class Game_field {
private:
    int width;
    int height;
    std::vector<std::vector<Cell>> grid;

public:
    static constexpr int min_size = 5;
    static constexpr int max_size = 50;

    Game_field();

    void load(int new_width, int new_height, const std::vector<int>& passability);

    int get_width() const;
    int get_height() const;

    bool is_valid_coordinates(const Coordinates& coords) const;
    bool is_passable(const Coordinates& coords) const;
    bool is_apply_status(const Coordinates& coords) const;
    int get_passability_level(const Coordinates& coords) const;
    Cell* find_cell(const Coordinates& coords);
    const Cell* find_cell(const Coordinates& coords) const;
};
