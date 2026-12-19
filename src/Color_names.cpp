#include "Color_names.h"

namespace {

struct Color_entry {
    const char* name;
    Color color;
};

const Color_entry color_table[] = {
    {"default", Color::default_color},
    {"red", Color::red},
    {"green", Color::green},
    {"yellow", Color::yellow},
    {"blue", Color::blue},
    {"magenta", Color::magenta},
    {"cyan", Color::cyan},
    {"white", Color::white},
    {"gray", Color::gray},
    {"bright_red", Color::bright_red},
    {"bright_green", Color::bright_green},
    {"bright_yellow", Color::bright_yellow},
    {"bright_cyan", Color::bright_cyan}
};

}

std::optional<Color> parse_color(const std::string& name) {
    for (const Color_entry& entry : color_table) {
        if (name == entry.name) {
            return entry.color;
        }
    }
    return std::nullopt;
}

std::string color_name(Color color) {
    for (const Color_entry& entry : color_table) {
        if (entry.color == color) {
            return entry.name;
        }
    }
    return "default";
}
