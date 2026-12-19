#pragma once
#include "Key_bindings.h"
#include <string>

struct Controls_result {
    Key_bindings bindings;
    bool is_default;
    std::string warning;
};

class Controls_loader {
public:
    static Controls_result load(const std::string& path);
};
