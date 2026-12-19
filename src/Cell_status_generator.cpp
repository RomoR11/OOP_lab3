#include "Cell_status_generator.h"
#include <algorithm>

Cell_status_generator::Cell_status_generator(Random_generator& random_generator, std::vector<Cell_status> available_statuses)
    : random_generator(random_generator), available_statuses(std::move(available_statuses)) {}

std::vector<Cell_status> Cell_status_generator::generate() {
    int roll = random_generator.get_int(1, 100);

    std::size_t count = 2;
    if (roll <= zero_statuses_percent) {
        count = 0;
    } else if (roll <= zero_statuses_percent + one_status_percent) {
        count = 1;
    }

    std::vector<Cell_status> pool = available_statuses;
    std::shuffle(pool.begin(), pool.end(), random_generator.get_engine());
    pool.resize(std::min(count, pool.size()));
    return pool;
}
