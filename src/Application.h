#pragma once
#include "Game.h"
#include "ICommand_source.h"
#include "IGame_view.h"
#include "ILogger.h"
#include <optional>
#include <string>

template <class Level_strategy>
class Application {
private:
    Game<Level_strategy>& game;
    ICommand_source& input;
    IGame_view& view;
    ILogger& logger;

    bool choose_difficulty(Difficulty& difficulty) {
        while (true) {
            view.show_menu("Choose the difficulty", {"Easy", "Normal", "Hard"});
            std::optional<int> choice = input.next_choice(3);
            if (choice.has_value()) {
                difficulty = static_cast<Difficulty>(*choice - 1);
                return true;
            }
            if (input.is_closed()) {
                return false;
            }
            view.show_invalid_input();
        }
    }

public:
    Application(Game<Level_strategy>& game, ICommand_source& input, IGame_view& view, ILogger& logger)
        : game(game), input(input), view(view), logger(logger) {}

    int run() {
        while (true) {
            view.show_menu("Main menu", {"New game", "Load game", "Exit"});
            std::optional<int> choice = input.next_choice(3);
            if (!choice.has_value()) {
                if (input.is_closed()) {
                    return 0;
                }
                view.show_invalid_input();
                continue;
            }
            if (*choice == 3) {
                logger.log(Log_level::program_info, "The program was closed from the menu");
                return 0;
            }

            Game_result result = Game_result::to_menu;
            if (*choice == 1) {
                Difficulty difficulty = Difficulty::normal;
                if (!choose_difficulty(difficulty)) {
                    return 0;
                }
                result = game.play_new(difficulty);
            } else {
                std::string error;
                if (!game.load(error)) {
                    view.show_text("Cannot load the game: " + error);
                    continue;
                }
                result = game.resume();
            }
            if (result == Game_result::quit) {
                return 0;
            }
        }
    }
};
