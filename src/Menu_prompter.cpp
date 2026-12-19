#include "Menu_prompter.h"
#include "Log_levels.h"

std::optional<int> Menu_prompter::ask(IGame_view& view, ICommand_source& input, const std::string& title, const std::vector<std::string>& options) {
    while (true) {
        view.show_menu(title, options);
        std::optional<int> choice = input.next_choice(static_cast<int>(options.size()));
        if (choice.has_value()) {
            return choice;
        }
        if (input.is_closed()) {
            return std::nullopt;
        }
        view.show_invalid_input();
    }
}

std::optional<unsigned> Menu_prompter::ask_log_levels(IGame_view& view, ICommand_source& input) {
    const Log_level levels[] = {Log_level::program_info, Log_level::game_info, Log_level::program_error, Log_level::game_error};
    const char* titles[] = {"Log program information?", "Log game events?", "Log program errors?", "Log game errors?"};
    unsigned mask = log_none;
    for (int i = 0; i < 4; ++i) {
        std::optional<int> answer = ask(view, input, titles[i], {"Yes", "No"});
        if (!answer.has_value()) {
            return std::nullopt;
        }
        if (*answer == 1) {
            mask |= log_bit(levels[i]);
        }
    }
    return mask;
}