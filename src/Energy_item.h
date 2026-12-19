#pragma once
#include "IItem.h"

class Energy_item : public IItem {
private:
    static constexpr int energy_amount = 30;

public:
    IItem* clone() const override;
    std::string get_name() const override;
    void use(Robot& robot) override;
};
