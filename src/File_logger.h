#pragma once
#include "ILogger.h"
#include "Log_levels.h"
#include "Log_policies.h"
#include <ctime>
#include <fstream>

template <class File_policy>
class File_logger : public ILogger {
private:
    unsigned enabled_levels;

public:
    explicit File_logger(unsigned enabled_levels) : enabled_levels(enabled_levels) {}

    void log(Log_level level, const std::string& message) override {
        if ((enabled_levels & log_bit(level)) == 0) {
            return;
        }
        std::ofstream file(File_policy::path_for(level), std::ios::app);
        if (!file) {
            return;
        }
        char stamp[32];
        std::time_t now = std::time(nullptr);
        std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        file << '[' << stamp << "] [" << log_level_name(level) << "] " << message << '\n';
    }
};
