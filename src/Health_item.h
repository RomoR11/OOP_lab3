#pragma once
#include "IItem.h"

class Health_item : public IItem {
private:
    static constexpr int heal_amount = 30;

public:
    IItem* clone() const override;
    std::string get_name() const override;
    void use(Robot& robot) override;
};
