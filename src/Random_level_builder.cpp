#include "Random_level_builder.h"
#include <algorithm>
#include <queue>

namespace {

constexpr int attempts = 100;
constexpr int min_enemy_distance = 5;

struct Settings {
    int size;
    int wall_percent;
    int rough_percent;
    int enemy_count;
    int enemy_rank;
    int zero_percent;
    int one_percent;
};

Settings settings_for(int index) {
    Settings settings;
    settings.size = 10 + std::min(index, 4);
    settings.wall_percent = std::min(8 + index, 16);
    settings.rough_percent = 8;
    settings.enemy_count = std::min(3 + index / 2, 8);
    settings.enemy_rank = std::min(1 + 2 * index, 20);
    settings.zero_percent = std::max(25, 70 - 9 * index);
    settings.one_percent = (100 - settings.zero_percent) * 3 / 4;
    return settings;
}

bool all_enemies_reachable(const Level_data& level) {
    std::vector<bool> visited(level.passability.size(), false);
    std::queue<Coordinates> queue;
    queue.push(level.player_start);
    visited[level.player_start.y * level.width + level.player_start.x] = true;

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    while (!queue.empty()) {
        Coordinates current = queue.front();
        queue.pop();
        for (int i = 0; i < 4; ++i) {
            Coordinates next{current.x + dx[i], current.y + dy[i]};
            if (next.x < 0 || next.x >= level.width || next.y < 0 || next.y >= level.height) {
                continue;
            }
            int cell = next.y * level.width + next.x;
            if (level.passability[cell] == 0 || visited[cell]) {
                continue;
            }
            visited[cell] = true;
            queue.push(next);
        }
    }

    for (const Level_enemy& enemy : level.enemies) {
        if (!visited[enemy.position.y * level.width + enemy.position.x]) {
            return false;
        }
    }
    return true;
}

bool try_build(int index, bool open_field, Random_generator& random_generator,
               const Status_catalog& catalog, Level_data& level) {
    Settings settings = settings_for(index);
    level = Level_data();
    level.width = settings.size;
    level.height = settings.size;
    level.passability.assign(static_cast<std::size_t>(level.width) * level.height, 1);

    for (int y = 0; y < level.height; ++y) {
        for (int x = 0; x < level.width; ++x) {
            int& cell = level.passability[y * level.width + x];
            if (x == 0 || y == 0 || x == level.width - 1 || y == level.height - 1) {
                cell = 0;
                continue;
            }
            int roll = random_generator.get_int(1, 100);
            if (!open_field && roll <= settings.wall_percent) {
                cell = 0;
            } else if (roll <= settings.wall_percent + settings.rough_percent) {
                cell = 2;
            }
        }
    }

    level.player_start = Coordinates{1, 1};
    level.passability[1 * level.width + 1] = 1;

    std::vector<Coordinates> candidates;
    for (int y = 1; y < level.height - 1; ++y) {
        for (int x = 1; x < level.width - 1; ++x) {
            Coordinates position{x, y};
            if (level.passability[y * level.width + x] > 0
                && position.manhattan_distance(level.player_start) >= min_enemy_distance) {
                candidates.push_back(position);
            }
        }
    }
    if (candidates.empty()) {
        return false;
    }
    std::shuffle(candidates.begin(), candidates.end(), random_generator.get_engine());
    int enemy_count = std::min(settings.enemy_count, static_cast<int>(candidates.size()));
    for (int i = 0; i < enemy_count; ++i) {
        level.enemies.push_back(Level_enemy{candidates[i], settings.enemy_rank});
    }

    std::vector<const Status_info*> usable;
    for (const Status_info& info : catalog.get_all()) {
        if (info.on_cells) {
            usable.push_back(&info);
        }
    }
    for (int y = 0; y < level.height; ++y) {
        for (int x = 0; x < level.width; ++x) {
            if (level.passability[y * level.width + x] == 0 || usable.empty()) {
                continue;
            }
            int roll = random_generator.get_int(1, 100);
            std::size_t count = 2;
            if (roll <= settings.zero_percent) {
                count = 0;
            } else if (roll <= settings.zero_percent + settings.one_percent) {
                count = 1;
            }
            std::vector<const Status_info*> pool = usable;
            std::shuffle(pool.begin(), pool.end(), random_generator.get_engine());
            for (std::size_t i = 0; i < std::min(count, pool.size()); ++i) {
                level.statuses.push_back(Level_cell_status{Coordinates{x, y}, pool[i]->name, pool[i]->default_amount});
            }
        }
    }

    return all_enemies_reachable(level);
}

}

Level_data build_random_level(int index, Random_generator& random_generator, const Status_catalog& catalog) {
    Level_data level;
    for (int attempt = 0; attempt < attempts; ++attempt) {
        if (try_build(index, false, random_generator, catalog, level)) {
            return level;
        }
    }
    try_build(index, true, random_generator, catalog, level);
    return level;
}
