#pragma once
#include "Item_kind.h"

class Robot;

class IItem {
public:
    virtual ~IItem() {}

    virtual IItem* clone() const = 0;
    virtual Item_kind get_kind() const = 0;
    virtual void use(Robot& robot) = 0;
};
