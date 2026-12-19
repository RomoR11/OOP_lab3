#include "Save_system.h"
#include <filesystem>
#include <fstream>
#include <sstream>

namespace {

constexpr int format_version = 1;
constexpr std::size_t max_robots = 200;
constexpr std::size_t max_list = 100;
constexpr std::size_t max_cell_statuses = 5000;

const char* role_name(Robot_role role) {
    return role == Robot_role::player ? "player" : "enemy";
}

class Parse_error {
public:
    std::string message;
    explicit Parse_error(std::string message) : message(std::move(message)) {}
};

class Reader {
private:
    std::ifstream file;
    int line_number;

public:
    explicit Reader(const std::string& path) : file(path), line_number(0) {}

    bool is_open() const {
        return static_cast<bool>(file);
    }

    [[noreturn]] void fail(const std::string& message) const {
        throw Parse_error("line " + std::to_string(line_number) + ": " + message);
    }

    bool has_more() {
        std::string line;
        while (std::getline(file, line)) {
            ++line_number;
            if (line.find_first_not_of(" \t\r") != std::string::npos) {
                return true;
            }
        }
        return false;
    }

    void next(std::string& keyword, std::string& rest) {
        std::string line;
        while (std::getline(file, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            std::size_t begin = line.find_first_not_of(" \t");
            if (begin == std::string::npos) {
                continue;
            }
            std::size_t end = line.find_first_of(" \t", begin);
            if (end == std::string::npos) {
                keyword = line.substr(begin);
                rest.clear();
            } else {
                keyword = line.substr(begin, end - begin);
                std::size_t rest_begin = line.find_first_not_of(" \t", end);
                rest = rest_begin == std::string::npos ? "" : line.substr(rest_begin);
                std::size_t rest_end = rest.find_last_not_of(" \t");
                if (rest_end != std::string::npos) {
                    rest.erase(rest_end + 1);
                }
            }
            return;
        }
        fail("unexpected end of file");
    }

    std::vector<int> numbers(const std::string& rest, std::size_t count) const {
        std::istringstream stream(rest);
        std::vector<int> values;
        long long value = 0;
        while (stream >> value) {
            if (value < -1000000 || value > 1000000) {
                fail("number is out of range");
            }
            values.push_back(static_cast<int>(value));
        }
        if (!stream.eof() || values.size() != count) {
            fail("expected " + std::to_string(count) + " numbers");
        }
        return values;
    }

    void name_and_number(const std::string& rest, std::string& name, int& number) const {
        std::size_t split = rest.find_last_of(" \t");
        if (split == std::string::npos) {
            fail("expected a name and a number");
        }
        name = rest.substr(0, split);
        std::size_t name_end = name.find_last_not_of(" \t");
        if (name_end == std::string::npos) {
            fail("expected a name and a number");
        }
        name.erase(name_end + 1);
        std::vector<int> value = numbers(rest.substr(split + 1), 1);
        number = value[0];
    }
};

Robot_role parse_role(const Reader& reader, const std::string& text) {
    if (text == "player") return Robot_role::player;
    if (text == "enemy") return Robot_role::enemy;
    reader.fail("unknown robot role '" + text + "'");
}

Snapshot_robot read_robot(Reader& reader, const std::string& role_text) {
    Snapshot_robot robot;
    robot.role = parse_role(reader, role_text);
    bool state_defined = false;
    std::string keyword, rest;
    while (true) {
        reader.next(keyword, rest);
        if (keyword == "end_robot") {
            break;
        }
        if (keyword == "state") {
            if (state_defined) {
                reader.fail("state is defined twice");
            }
            std::vector<int> v = reader.numbers(rest, 14);
            robot.state = Robot_state{v[0], v[1], v[2], v[3], v[4], v[5], v[6], v[7], v[8], v[9], v[10], v[11], Coordinates{v[12], v[13]}};
            state_defined = true;
        } else if (keyword == "status") {
            Snapshot_status status;
            reader.name_and_number(rest, status.name, status.amount);
            if (robot.statuses.size() >= max_list) reader.fail("too many statuses");
            robot.statuses.push_back(status);
        } else if (keyword == "item") {
            if (rest.empty()) reader.fail("item name is missing");
            if (robot.items.size() >= max_list) reader.fail("too many items");
            robot.items.push_back(rest);
        } else if (keyword == "ability") {
            Snapshot_ability ability;
            reader.name_and_number(rest, ability.name, ability.level);
            if (robot.abilities.size() >= max_list) reader.fail("too many abilities");
            robot.abilities.push_back(ability);
        } else {
            reader.fail("unknown keyword '" + keyword + "'");
        }
    }
    if (!state_defined) {
        reader.fail("robot state is missing");
    }
    return robot;
}

}

Save_system::Save_system(std::string path) : path(std::move(path)) {}

bool Save_system::save(const Game_snapshot& snapshot, std::string& error) {
    std::string temporary = path + ".tmp";
    {
        std::ofstream out(temporary, std::ios::trunc);
        if (!out) {
            error = "cannot create the save file " + temporary;
            return false;
        }
        out << "robots_save " << format_version << "\n";
        out << "strategy " << snapshot.strategy_id << "\n";
        out << "level " << snapshot.level_index << "\n";
        out << "difficulty " << static_cast<int>(snapshot.rules.difficulty) << "\n";
        out << "strength " << snapshot.rules.enemy_strength_percent << "\n";
        out << "rules " << snapshot.rules.one_ability_per_turn << " " << snapshot.rules.random_status_each_turn
            << " " << snapshot.rules.keep_statuses_between_levels << " " << snapshot.rules.no_ability_upgrades << "\n";
        out << "field " << snapshot.width << " " << snapshot.height << "\n";
        for (int y = 0; y < snapshot.height; ++y) {
            out << "row ";
            for (int x = 0; x < snapshot.width; ++x) {
                out << snapshot.passability[static_cast<std::size_t>(y) * snapshot.width + x];
            }
            out << "\n";
        }
        for (const Snapshot_cell_status& status : snapshot.cell_statuses) {
            out << "cell_status " << status.position.x << " " << status.position.y << " " << status.name << " " << status.amount << "\n";
        }
        for (const Snapshot_robot& robot : snapshot.robots) {
            const Robot_state& s = robot.state;
            out << "robot " << role_name(robot.role) << "\n";
            out << "state " << s.current_health << " " << s.max_health << " " << s.attack_power << " " << s.current_energy
                << " " << s.max_energy << " " << s.current_xp << " " << s.xp_to_next_rank << " " << s.rank << " " << s.speed
                << " " << s.max_speed << " " << s.pending_rewards << " " << s.abilities_used << " " << s.position.x << " " << s.position.y << "\n";
            for (const Snapshot_status& status : robot.statuses) {
                out << "status " << status.name << " " << status.amount << "\n";
            }
            for (const std::string& item : robot.items) {
                out << "item " << item << "\n";
            }
            for (const Snapshot_ability& ability : robot.abilities) {
                out << "ability " << ability.name << " " << ability.level << "\n";
            }
            out << "end_robot\n";
        }
        out << "end\n";
        out.flush();
        if (!out) {
            error = "cannot write the save file " + temporary;
            return false;
        }
    }

    std::error_code code;
    std::filesystem::rename(temporary, path, code);
    if (code) {
        error = "cannot replace the save file " + path + ": " + code.message();
        std::filesystem::remove(temporary, code);
        return false;
    }
    return true;
}

bool Save_system::load(Game_snapshot& snapshot, std::string& error) {
    Reader reader(path);
    if (!reader.is_open()) {
        error = "save file " + path + " was not found";
        return false;
    }

    try {
        Game_snapshot result;
        std::string keyword, rest;

        reader.next(keyword, rest);
        if (keyword != "robots_save" || reader.numbers(rest, 1)[0] != format_version) {
            reader.fail("this is not a save file of the supported version");
        }
        reader.next(keyword, rest);
        if (keyword != "strategy" || rest.empty()) reader.fail("expected 'strategy'");
        result.strategy_id = rest;
        reader.next(keyword, rest);
        if (keyword != "level") reader.fail("expected 'level'");
        result.level_index = reader.numbers(rest, 1)[0];
        reader.next(keyword, rest);
        if (keyword != "difficulty") reader.fail("expected 'difficulty'");
        int difficulty = reader.numbers(rest, 1)[0];
        if (difficulty < 0 || difficulty > 2) reader.fail("unknown difficulty");
        result.rules.difficulty = static_cast<Difficulty>(difficulty);
        reader.next(keyword, rest);
        if (keyword != "strength") reader.fail("expected 'strength'");
        result.rules.enemy_strength_percent = reader.numbers(rest, 1)[0];
        reader.next(keyword, rest);
        if (keyword != "rules") reader.fail("expected 'rules'");
        std::vector<int> flags = reader.numbers(rest, 4);
        for (int flag : flags) {
            if (flag != 0 && flag != 1) reader.fail("rule flags must be 0 or 1");
        }
        result.rules.one_ability_per_turn = flags[0] == 1;
        result.rules.random_status_each_turn = flags[1] == 1;
        result.rules.keep_statuses_between_levels = flags[2] == 1;
        result.rules.no_ability_upgrades = flags[3] == 1;

        reader.next(keyword, rest);
        if (keyword != "field") reader.fail("expected 'field'");
        std::vector<int> size = reader.numbers(rest, 2);
        if (size[0] < 1 || size[0] > 1000 || size[1] < 1 || size[1] > 1000) reader.fail("field size is out of range");
        result.width = size[0];
        result.height = size[1];
        for (int y = 0; y < result.height; ++y) {
            reader.next(keyword, rest);
            if (keyword != "row" || static_cast<int>(rest.size()) != result.width) {
                reader.fail("expected 'row' with exactly " + std::to_string(result.width) + " digits");
            }
            for (char symbol : rest) {
                if (symbol < '0' || symbol > '2') reader.fail("row contains an unknown cell type");
                result.passability.push_back(symbol - '0');
            }
        }

        while (true) {
            reader.next(keyword, rest);
            if (keyword == "end") {
                break;
            }
            if (keyword == "cell_status") {
                std::istringstream stream(rest);
                Snapshot_cell_status status{{0, 0}, "", 0};
                std::string extra;
                if (!(stream >> status.position.x >> status.position.y >> status.name >> status.amount) || (stream >> extra)) {
                    reader.fail("expected \"cell_status x y name amount\"");
                }
                if (result.cell_statuses.size() >= max_cell_statuses) reader.fail("too many cell statuses");
                result.cell_statuses.push_back(status);
            } else if (keyword == "robot") {
                if (result.robots.size() >= max_robots) reader.fail("too many robots");
                result.robots.push_back(read_robot(reader, rest));
            } else {
                reader.fail("unknown keyword '" + keyword + "'");
            }
        }
        if (reader.has_more()) {
            reader.fail("unexpected data after 'end'");
        }
        snapshot = std::move(result);
        return true;
    } catch (const Parse_error& problem) {
        error = "save file " + path + " is damaged (" + problem.message + ")";
        return false;
    }
}
