#pragma once
#include "Visualization_base.h"
#include <string>

class File_visualization : public Visualization_base {
private:
    std::string warning;

public:
    explicit File_visualization(const std::string& path);

    const std::string& get_warning() const;
    bool uses_defaults() const;
};
