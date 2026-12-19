#pragma once
#include "Log_levels.h"

struct Single_log_file {
    static const char* path_for(Log_level) {
        return "game.log";
    }
};

struct Separate_log_files {
    static const char* path_for(Log_level level) {
        if (level == Log_level::program_info || level == Log_level::game_info) {
            return "info.log";
        }
        return "errors.log";
    }
};
