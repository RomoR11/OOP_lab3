#pragma once
#include "IStatus.h"
#include "Item_factory.h"
#include "Random_generator.h"

class Item_pickup_status : public IStatus {
private:
    const Item_factory& item_factory;
    Random_generator& random_generator;

public:
    Item_pickup_status(const Item_factory& item_factory, Random_generator& random_generator);

    void act(Status_event& event, int& amount) const override;
};
