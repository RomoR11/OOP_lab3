#pragma once
#include "IItem.h"
#include "IStatus.h"

class Attack_boost_item : public IItem {
private:
    static constexpr int boost_turns = 3;

    const IStatus& attack_boost_status;

public:
    explicit Attack_boost_item(const IStatus& attack_boost_status);

    IItem* clone() const override;
    std::string get_name() const override;
    void use(Robot& robot) override;
};
