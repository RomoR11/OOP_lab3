#include "Random_generator.h"
#include <stdexcept>

Random_generator::Random_generator() : engine(std::random_device{}()) {}

int Random_generator::get_int(int min_value, int max_value) {
    if (min_value > max_value) {
        throw std::invalid_argument("Random range is empty");
    }
    std::uniform_int_distribution<int> distribution(min_value, max_value);
    return distribution(engine);
}

std::mt19937& Random_generator::get_engine() {
    return engine;
}
