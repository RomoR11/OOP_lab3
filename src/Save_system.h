#pragma once
#include "ISave_system.h"
#include <string>

class Save_system : public ISave_system {
private:
    std::string path;

public:
    explicit Save_system(std::string path);

    bool save(const Game_snapshot& snapshot, std::string& error) override;
    bool load(Game_snapshot& snapshot, std::string& error) override;
};
