#include "Cell_status_generator.h"
#include <algorithm>

Cell_status_generator::Cell_status_generator(Random_generator& random_generator)
    : random_generator(random_generator),
      available_kinds{Status_kind::slow, Status_kind::overload, Status_kind::burning,
                      Status_kind::shield, Status_kind::item_pickup} {}

std::vector<Status_kind> Cell_status_generator::generate() {
    int roll = random_generator.get_int(1, 100);

    std::size_t count = 2;
    if (roll <= zero_statuses_percent) {
        count = 0;
    } else if (roll <= zero_statuses_percent + one_status_percent) {
        count = 1;
    }

    std::vector<Status_kind> pool = available_kinds;
    std::shuffle(pool.begin(), pool.end(), random_generator.get_engine());
    pool.resize(std::min(count, pool.size()));
    return pool;
}

