#pragma once
#include "Cell_status.h"
#include "Random_generator.h"
#include <vector>

class Cell_status_generator {
private:
    static constexpr int zero_statuses_percent = 70;
    static constexpr int one_status_percent = 22;

    Random_generator& random_generator;
    std::vector<Cell_status> available_statuses;

public:
    Cell_status_generator(Random_generator& random_generator, std::vector<Cell_status> available_statuses);

    std::vector<Cell_status> generate();
};
