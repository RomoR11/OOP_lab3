#pragma once
#include "Robot.h"
#include "Coordinates.h"
#include <vector>

class Robot_roster {
private:
    std::vector<Robot*> robots;

public:
    Robot_roster() = default;
    ~Robot_roster();
    Robot_roster(const Robot_roster&) = delete;
    Robot_roster& operator=(const Robot_roster&) = delete;

    void add(Robot* robot);
    Robot* find_player() const;
    Robot* find_at(const Coordinates& coords) const;
    std::vector<Robot*> find_in_radius(const Coordinates& center, int radius) const;
    int count_alive(Robot_role role) const;
    void remove_dead();
    void remove_enemies();
    void replace_all(std::vector<Robot*> new_robots);
    const std::vector<Robot*>& get_all() const;
};
