#pragma once
#include "Status_event.h"

class IStatus {
public:
    virtual ~IStatus() {}

    virtual void act(Status_event& event, int& amount) const = 0;
};
