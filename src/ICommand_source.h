#pragma once
#include "Command.h"
#include "Coordinates.h"
#include <optional>

class ICommand_source {
public:
    virtual ~ICommand_source() {}

    virtual Command next_command() = 0;
    virtual std::optional<int> next_choice(int max_choice) = 0;
    virtual std::optional<Coordinates> next_target() = 0;
    virtual bool is_closed() const = 0;
};
