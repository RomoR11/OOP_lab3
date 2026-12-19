#pragma once
#include "Color.h"
#include <cstddef>
#include <string>

enum class Entity_kind {
    wall,
    floor,
    rough,
    player,
    enemy
};

constexpr std::size_t entity_kind_count = 5;

struct Symbol_style {
    char symbol;
    Color color;
};

struct Display_mode_style {
    std::string name;
    Symbol_style entities[entity_kind_count];
    Color status_cell_color;
};

class IVisualization {
public:
    virtual ~IVisualization() {}

    virtual std::size_t mode_count() const = 0;
    virtual const Display_mode_style& get_mode(std::size_t index) const = 0;
};
