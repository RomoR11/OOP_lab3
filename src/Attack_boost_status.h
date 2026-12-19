#pragma once
#include "IStatus.h"

class Attack_boost_status : public IStatus {
private:
    static constexpr int bonus = 10;

public:
    void act(Status_event& event, int& amount) const override;
};
