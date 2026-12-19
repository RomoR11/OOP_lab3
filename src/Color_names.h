#pragma once
#include "Color.h"
#include <optional>
#include <string>

std::optional<Color> parse_color(const std::string& name);
std::string color_name(Color color);
