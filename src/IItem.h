#pragma once
#include <string>

class Robot;

class IItem {
public:
    virtual ~IItem() {}

    virtual IItem* clone() const = 0;
    virtual std::string get_name() const = 0;
    virtual void use(Robot& robot) = 0;
};
