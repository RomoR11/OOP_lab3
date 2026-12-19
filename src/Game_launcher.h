#pragma once
#include "Application.h"
#include "Command_input.h"
#include "File_logger.h"
#include "File_visualization.h"
#include "Game.h"
#include "IGame_view.h"
#include "Log_policies.h"
#include "Save_system.h"
#include "Styled_renderer.h"
#include <utility>

class Game_launcher {
private:
    using Program_logger = File_logger<Separate_log_files>;
    using Program_renderer = Styled_renderer<File_visualization>;

    static constexpr const char* controls_path = "controls_config.txt";
    static constexpr const char* levels_path = "levels.txt";
    static constexpr const char* visualization_path = "visual_config.txt";
    static constexpr const char* save_path = "savegame.txt";
    static constexpr int random_level_count = 5;

    template <class Level_strategy>
    int run_game(Level_strategy strategy, Command_input& input, IGame_view& renderer, ILogger& logger, Save_system& saves) const {
        Game<Level_strategy> game(std::move(strategy), input, renderer, logger, saves);
        Application<Level_strategy> application(game, input, renderer, logger);
        return application.run();
    }

public:
    int run() const;
};
