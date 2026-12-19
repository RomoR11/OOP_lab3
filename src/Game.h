#pragma once
#include "Game_core.h"
#include "Game_rules.h"
#include "ICommand_source.h"
#include "IGame_view.h"
#include "ILogger.h"
#include "ISave_system.h"
#include <string>
#include <utility>

enum class Game_result {
    victory,
    defeat,
    to_menu,
    quit
};

template <class Level_strategy>
class Game {
private:
    Level_strategy strategy;
    IGame_view& view;
    ILogger& logger;
    Game_core core;

    bool start_level(int index) {
        std::string error;
        if (!strategy.has_level(index)) {
            error = "there is no such level";
        } else {
            Level_data data = strategy.make_level(index, core.get_random_generator(), core.get_status_catalog());
            if (core.start_level(data, index, error)) {
                return true;
            }
        }
        view.show_text("Cannot start level " + std::to_string(index + 1) + ": " + error);
        logger.log(Log_level::program_error, "Cannot start level " + std::to_string(index + 1) + ": " + error);
        return false;
    }

    Game_result run_levels() {
        while (true) {
            Level_result result = core.play_level();
            switch (result) {
                case Level_result::loaded:
                    continue;
                case Level_result::quit:
                    return Game_result::quit;
                case Level_result::to_menu:
                    return Game_result::to_menu;
                case Level_result::defeat:
                    return Game_result::defeat;
                case Level_result::victory: {
                    int next = core.get_level_index() + 1;
                    if (!strategy.has_level(next)) {
                        view.show_outcome(Game_outcome::victory);
                        logger.log(Log_level::game_info, "All levels were completed, the game is won");
                        return Game_result::victory;
                    }
                    view.show_text("Level " + std::to_string(next) + " complete! Starting level " + std::to_string(next + 1) + "...");
                    if (!start_level(next)) {
                        return Game_result::to_menu;
                    }
                    break;
                }
            }
        }
    }

public:
    Game(Level_strategy strategy, ICommand_source& input, IGame_view& view, ILogger& logger, ISave_system& save_system)
        : strategy(std::move(strategy)), view(view), logger(logger),
          core(input, view, logger, save_system, this->strategy.id()) {}

    Game_result play_new(Difficulty difficulty) {
        core.start_new_game(difficulty);
        view.show_text("Starting game...");
        for (const std::string& modifier : describe_modifiers(core.get_rules())) {
            view.show_text("Modifier: " + modifier);
        }
        core.choose_initial_ability();
        if (!start_level(0)) {
            return Game_result::to_menu;
        }
        return run_levels();
    }

    bool load(std::string& error) {
        return core.load_game(error);
    }

    Game_result resume() {
        return run_levels();
    }
};
