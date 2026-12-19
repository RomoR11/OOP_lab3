#pragma once

enum class Log_level {
    program_info,
    game_info,
    program_error,
    game_error
};

constexpr unsigned log_bit(Log_level level) {
    return 1u << static_cast<unsigned>(level);
}

constexpr unsigned log_none = 0;
constexpr unsigned log_all = log_bit(Log_level::program_info) | log_bit(Log_level::game_info)
                           | log_bit(Log_level::program_error) | log_bit(Log_level::game_error);

inline const char* log_level_name(Log_level level) {
    switch (level) {
        case Log_level::program_info: return "PROGRAM INFO";
        case Log_level::game_info: return "GAME INFO";
        case Log_level::program_error: return "PROGRAM ERROR";
        case Log_level::game_error: return "GAME ERROR";
    }
    return "UNKNOWN";
}
