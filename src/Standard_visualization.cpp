#include "Standard_visualization.h"

namespace {

Display_mode_style plain_style(const std::string& name) {
    Display_mode_style style;
    style.name = name;
    style.entities[static_cast<std::size_t>(Entity_kind::wall)] = Symbol_style{'#', Color::default_color};
    style.entities[static_cast<std::size_t>(Entity_kind::floor)] = Symbol_style{'.', Color::default_color};
    style.entities[static_cast<std::size_t>(Entity_kind::rough)] = Symbol_style{'~', Color::default_color};
    style.entities[static_cast<std::size_t>(Entity_kind::player)] = Symbol_style{'P', Color::default_color};
    style.entities[static_cast<std::size_t>(Entity_kind::enemy)] = Symbol_style{'E', Color::default_color};
    style.status_cell_color = Color::default_color;
    return style;
}

}

std::vector<Display_mode_style> Standard_visualization::make_modes() {
    std::vector<Display_mode_style> result;

    result.push_back(plain_style("Standard"));

    Display_mode_style enemies = plain_style("Enemy highlight");
    enemies.entities[static_cast<std::size_t>(Entity_kind::enemy)].color = Color::bright_red;
    result.push_back(enemies);

    Display_mode_style impassable = plain_style("Impassable cell highlight");
    impassable.entities[static_cast<std::size_t>(Entity_kind::wall)].color = Color::bright_yellow;
    result.push_back(impassable);

    Display_mode_style statuses = plain_style("Status cell highlight");
    statuses.status_cell_color = Color::magenta;
    result.push_back(statuses);

    return result;
}

Standard_visualization::Standard_visualization() {
    modes = make_modes();
}
