#pragma once
#include <random>

class Random_generator {
private:
    std::mt19937 engine;

public:
    Random_generator();

    int get_int(int min_value, int max_value);
    std::mt19937& get_engine();
};
