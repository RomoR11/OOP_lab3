#pragma once
#include "IStatus.h"

class Overload_status : public IStatus {
public:
    void act(Status_event& event, int& amount) const override;
};
