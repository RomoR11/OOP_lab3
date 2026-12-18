#pragma once
#include "IItem.h"

class Attack_boost_item : public IItem {
public:
    IItem* clone() const override;
    Item_kind get_kind() const override;
    void use(Robot& robot) override;
};
