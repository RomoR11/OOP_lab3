#pragma once
#include "Game_snapshot.h"
#include <string>

class ISave_system {
public:
    virtual ~ISave_system() {}

    virtual bool save(const Game_snapshot& snapshot, std::string& error) = 0;
    virtual bool load(Game_snapshot& snapshot, std::string& error) = 0;
};
