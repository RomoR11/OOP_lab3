#include "Robot_roster.h"
#include <cstddef>
#include <utility>
#include <stdexcept>

Robot_roster::~Robot_roster() {
    for (Robot* robot : robots) {
        delete robot;
    }
}

void Robot_roster::add(Robot* robot) {
    if (robot == nullptr) {
        throw std::invalid_argument("Cannot add a null robot");
    }
    try {
        robots.push_back(robot);
    } catch (...) {
        delete robot;
        throw;
    }
}

Robot* Robot_roster::find_player() const {
    for (Robot* robot : robots) {
        if (robot->get_role() == Robot_role::player && robot->is_alive()) {
            return robot;
        }
    }
    return nullptr;
}

Robot* Robot_roster::find_at(const Coordinates& coords) const {
    for (Robot* robot : robots) {
        if (robot->is_alive() && robot->get_position() == coords) {
            return robot;
        }
    }
    return nullptr;
}

std::vector<Robot*> Robot_roster::find_in_radius(const Coordinates& center, int radius) const {
    std::vector<Robot*> result;
    for (Robot* robot : robots) {
        if (robot->is_alive() && center.chebyshev_distance(robot->get_position()) <= radius) {
            result.push_back(robot);
        }
    }
    return result;
}

int Robot_roster::count_alive(Robot_role role) const {
    int count = 0;
    for (const Robot* robot : robots) {
        if (robot->is_alive() && robot->get_role() == role) {
            ++count;
        }
    }
    return count;
}

void Robot_roster::remove_dead() {
    std::size_t kept = 0;
    for (std::size_t i = 0; i < robots.size(); ++i) {
        Robot* robot = robots[i];
        if (!robot->is_alive() && robot->get_role() == Robot_role::enemy) {
            delete robot;
        } else {
            robots[kept++] = robot;
        }
    }
    robots.erase(robots.begin() + static_cast<std::ptrdiff_t>(kept), robots.end());
}

void Robot_roster::remove_enemies() {
    std::size_t kept = 0;
    for (std::size_t i = 0; i < robots.size(); ++i) {
        Robot* robot = robots[i];
        if (robot->get_role() == Robot_role::enemy) {
            delete robot;
        } else {
            robots[kept++] = robot;
        }
    }
    robots.erase(robots.begin() + static_cast<std::ptrdiff_t>(kept), robots.end());
}

void Robot_roster::replace_all(std::vector<Robot*> new_robots) {
    std::swap(robots, new_robots);
    for (Robot* robot : new_robots) {
        delete robot;
    }
}

const std::vector<Robot*>& Robot_roster::get_all() const {
    return robots;
}
