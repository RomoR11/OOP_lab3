#pragma once
#include "IStatus.h"

class Attack_boost_status : public IStatus {
private:
    static constexpr int bonus = 10;

public:
    static constexpr int default_turns = 3;

    void act(Status_event& event, int& amount) const override;
};
