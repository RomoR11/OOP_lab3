#include "Game_field.h"

Game_field::Game_field(int width, int height, Cell_status_generator& status_generator)
    : width(width), height(height) {

    if (width < 5 || width > 50 || height < 5 || height > 50) {
        throw std::invalid_argument("Field size must be between 5 and 50");
    }

    grid.assign(height, std::vector<Cell>(width));
    place_cells();
    place_statuses(status_generator);
}

bool Game_field::is_interior(const Coordinates& coords) const {
    return coords.x > 0 && coords.x < width - 1 && coords.y > 0 && coords.y < height - 1;
}

void Game_field::place_interior_cell(const Coordinates& coords, int passability_level) {
    if (is_interior(coords)) {
        grid[coords.y][coords.x] = Cell(passability_level);
    }
}

void Game_field::place_cells() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool is_border = x == 0 || x == width - 1 || y == 0 || y == height - 1;
            grid[y][x] = Cell(is_border ? 0 : 1);
        }
    }

    const Coordinates walls[] = {{3, 3}, {4, 3}, {6, 6}, {7, 6}};
    const Coordinates rough_cells[] = {{2, 1}, {2, 5}, {4, 7}, {7, 4}};

    for (const Coordinates& coords : walls) {
        place_interior_cell(coords, 0);
    }
    for (const Coordinates& coords : rough_cells) {
        place_interior_cell(coords, 2);
    }
}

void Game_field::place_statuses(Cell_status_generator& status_generator) {
    for (std::vector<Cell>& row : grid) {
        for (Cell& cell : row) {
            if (!cell.is_passable()) {
                continue;
            }
            for (const Cell_status& status : status_generator.generate()) {
                cell.add_status(status);
            }
        }
    }
}

int Game_field::get_width() const { return width; }
int Game_field::get_height() const { return height; }

bool Game_field::is_valid_coordinates(const Coordinates& coords) const {
    return coords.x >= 0 && coords.x < width && coords.y >= 0 && coords.y < height;
}

bool Game_field::is_passable(const Coordinates& coords) const {
    if (!is_valid_coordinates(coords)) {
        return false;
    }
    return grid[coords.y][coords.x].is_passable();
}

bool Game_field::is_apply_status(const Coordinates& coords) const {
    if (!is_valid_coordinates(coords)) {
        return false;
    }
    return !grid[coords.y][coords.x].get_statuses().empty();
}

int Game_field::get_passability_level(const Coordinates& coords) const {
    if (!is_valid_coordinates(coords)) {
        return 0;
    }
    return grid[coords.y][coords.x].get_passability_level();
}

Cell* Game_field::find_cell(const Coordinates& coords) {
    if (!is_valid_coordinates(coords)) {
        return nullptr;
    }
    return &grid[coords.y][coords.x];
}

const Cell* Game_field::find_cell(const Coordinates& coords) const {
    if (!is_valid_coordinates(coords)) {
        return nullptr;
    }
    return &grid[coords.y][coords.x];
}
