#pragma once
#include <algorithm>
#include <cstdlib>

struct Coordinates {
    int x;
    int y;

    bool operator==(const Coordinates& other) const {
        return x == other.x && y == other.y;
    }

    int chebyshev_distance(const Coordinates& other) const {
        return std::max(std::abs(x - other.x), std::abs(y - other.y));
    }

    int manhattan_distance(const Coordinates& other) const {
        return std::abs(x - other.x) + std::abs(y - other.y);
    }
};
