#pragma once
#include "ILogger.h"

class Null_logger : public ILogger {
public:
    void log(Log_level level, const std::string& message) override;
};
