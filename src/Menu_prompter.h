#pragma once
#include "ICommand_source.h"
#include "IGame_view.h"
#include <optional>
#include <string>
#include <vector>

class Menu_prompter {
public:
    static std::optional<int> ask(IGame_view& view, ICommand_source& input, const std::string& title, const std::vector<std::string>& options);
    static std::optional<unsigned> ask_log_levels(IGame_view& view, ICommand_source& input);
};