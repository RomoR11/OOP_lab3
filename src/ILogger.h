#pragma once
#include "Coordinates.h"
#include "Log_levels.h"
#include <string>

class ILogger {
public:
    virtual ~ILogger() {}

    virtual void log(Log_level level, const std::string& message) = 0;
};

inline std::string position_text(const Coordinates& position) {
    return "(" + std::to_string(position.x) + ", " + std::to_string(position.y) + ")";
}
