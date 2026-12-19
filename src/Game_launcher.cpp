#include "Game_launcher.h"
#include "Controls_loader.h"
#include "Fixed_levels.h"
#include "Infinite_levels.h"
#include "Log_levels.h"
#include "Menu_prompter.h"
#include "Random_levels.h"
#include <stdexcept>
#include <string>

int Game_launcher::run() const {
    Controls_result controls = Controls_loader::load(controls_path);
    Program_renderer renderer(visualization_path);
    Command_input input(controls.bindings);
    if (!controls.warning.empty()) {
        renderer.show_text(controls.warning);
    }
    const std::string visualization_warning = renderer.get_visualization().get_warning();
    if (!visualization_warning.empty()) {
        renderer.show_text(visualization_warning);
    }

    std::optional<unsigned> mask = Menu_prompter::ask_log_levels(renderer, input);
    if (!mask.has_value()) {
        return 0;
    }
    Program_logger logger(*mask);
    logger.log(Log_level::program_info, "The program was started");
    if (!controls.warning.empty()) {
        logger.log(Log_level::program_error, controls.warning);
    }
    if (!visualization_warning.empty()) {
        logger.log(Log_level::program_error, visualization_warning);
    }

    Save_system saves(save_path);
    while (true) {
        std::optional<int> mode = Menu_prompter::ask(
            renderer, input, "Choose the game mode",
            {"Fixed levels from a file", "Random levels (" + std::to_string(random_level_count) + " levels)", "Infinite mode", "Exit"});
        if (!mode.has_value() || *mode == 4) {
            return 0;
        }
        if (*mode == 1) {
            try {
                return run_game(Fixed_levels(levels_path), input, renderer, logger, saves);
            } catch (const std::runtime_error& problem) {
                renderer.show_text(std::string("Cannot load the levels: ") + problem.what());
                logger.log(Log_level::program_error, std::string("Cannot load the levels: ") + problem.what());
            }
        } else if (*mode == 2) {
            return run_game(Random_levels<random_level_count>(), input, renderer, logger, saves);
        } else {
            return run_game(Infinite_levels(), input, renderer, logger, saves);
        }
    }
}