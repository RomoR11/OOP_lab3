#pragma once
#include "Random_generator.h"
#include "Status_kind.h"
#include <vector>

class Cell_status_generator {
private:
    static constexpr int zero_statuses_percent = 70;
    static constexpr int one_status_percent = 22;

    Random_generator& random_generator;
    std::vector<Status_kind> available_kinds;

public:
    explicit Cell_status_generator(Random_generator& random_generator);

    std::vector<Status_kind> generate();
};
