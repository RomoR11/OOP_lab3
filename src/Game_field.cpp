#include "Game_field.h"

Game_field::Game_field() : width(0), height(0) {
    std::vector<int> passability(min_size * min_size, 1);
    for (int y = 0; y < min_size; ++y) {
        for (int x = 0; x < min_size; ++x) {
            if (x == 0 || y == 0 || x == min_size - 1 || y == min_size - 1) {
                passability[y * min_size + x] = 0;
            }
        }
    }
    load(min_size, min_size, passability);
}

void Game_field::load(int new_width, int new_height, const std::vector<int>& passability) {
    if (new_width < min_size || new_width > max_size || new_height < min_size || new_height > max_size) {
        throw std::invalid_argument("Field size must be between 5 and 50");
    }
    if (passability.size() != static_cast<std::size_t>(new_width) * static_cast<std::size_t>(new_height)) {
        throw std::invalid_argument("Passability data does not match the field size");
    }
    for (int level : passability) {
        if (level < 0 || level > 2) {
            throw std::invalid_argument("Passability level must be 0, 1 or 2");
        }
    }

    std::vector<std::vector<Cell>> new_grid(new_height, std::vector<Cell>(new_width));
    for (int y = 0; y < new_height; ++y) {
        for (int x = 0; x < new_width; ++x) {
            new_grid[y][x] = Cell(passability[y * new_width + x]);
        }
    }

    grid = std::move(new_grid);
    width = new_width;
    height = new_height;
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
