#pragma once
#include "IStatus.h"

class Burning_status : public IStatus {
private:
    static constexpr int damage_per_turn = 5;

public:
    void act(Status_event& event, int& amount) const override;
};
