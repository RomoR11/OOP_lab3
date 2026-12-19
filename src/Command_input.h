#pragma once
#include "Command.h"
#include "Coordinates.h"
#include "ICommand_source.h"
#include "Key_bindings.h"
#include <optional>
#include <string>

class Command_input : public ICommand_source {
private:
    Key_bindings bindings;
    bool input_closed;

    bool read_line(std::string& line);
    std::string build_prompt() const;

public:
    explicit Command_input(Key_bindings bindings);

    Command next_command() override;
    std::optional<Coordinates> next_target() override;
    std::optional<int> next_choice(int max_choice) override;
    bool is_closed() const override;
};
