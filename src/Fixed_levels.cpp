#include "Fixed_levels.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

class Level_file_reader {
private:
    std::ifstream file;
    std::string path;
    int line_number;

public:
    explicit Level_file_reader(const std::string& path) : file(path), path(path), line_number(0) {
        if (!file) {
            throw std::runtime_error("Levels file " + path + " was not found");
        }
    }

    bool next_line(std::string& line) {
        while (std::getline(file, line)) {
            ++line_number;
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.find_first_not_of(" \t") != std::string::npos) {
                return true;
            }
        }
        return false;
    }

    [[noreturn]] void fail(const std::string& message) const {
        throw std::runtime_error(path + ", line " + std::to_string(line_number) + ": " + message);
    }
};

int cell_value(char symbol, const Level_file_reader& reader) {
    switch (symbol) {
        case '#': return 0;
        case '.': return 1;
        case '~': return 2;
    }
    reader.fail(std::string("unknown cell symbol '") + symbol + "'");
}

Level_data read_level(Level_file_reader& reader) {
    Level_data level;
    std::string line;

    if (!reader.next_line(line)) {
        reader.fail("unexpected end of file, the field size is missing");
    }
    std::istringstream size_stream(line);
    std::string extra;
    if (!(size_stream >> level.width >> level.height) || (size_stream >> extra)) {
        reader.fail("expected the field size as \"width height\"");
    }
    if (level.width < 1 || level.width > 1000 || level.height < 1 || level.height > 1000) {
        reader.fail("field size is out of range");
    }

    for (int y = 0; y < level.height; ++y) {
        if (!reader.next_line(line)) {
            reader.fail("unexpected end of file inside the field");
        }
        std::size_t begin = line.find_first_not_of(" \t");
        std::size_t end = line.find_last_not_of(" \t");
        std::string row = line.substr(begin, end - begin + 1);
        if (static_cast<int>(row.size()) != level.width) {
            reader.fail("field row must contain exactly " + std::to_string(level.width) + " symbols");
        }
        for (char symbol : row) {
            level.passability.push_back(cell_value(symbol, reader));
        }
    }

    bool player_defined = false;
    while (true) {
        if (!reader.next_line(line)) {
            reader.fail("unexpected end of file, 'end' is missing");
        }
        std::istringstream stream(line);
        std::string keyword;
        stream >> keyword;
        if (keyword == "end") {
            break;
        }
        if (keyword == "player") {
            if (player_defined || !(stream >> level.player_start.x >> level.player_start.y) || (stream >> extra)) {
                reader.fail("expected a single line \"player x y\"");
            }
            player_defined = true;
        } else if (keyword == "enemy") {
            Level_enemy enemy{{0, 0}, 1};
            if (!(stream >> enemy.position.x >> enemy.position.y >> enemy.rank) || (stream >> extra)) {
                reader.fail("expected \"enemy x y rank\"");
            }
            level.enemies.push_back(enemy);
        } else if (keyword == "status") {
            Level_cell_status status{{0, 0}, "", 0};
            if (!(stream >> status.position.x >> status.position.y >> status.name >> status.amount) || (stream >> extra)) {
                reader.fail("expected \"status x y name amount\"");
            }
            level.statuses.push_back(status);
        } else {
            reader.fail("unknown keyword '" + keyword + "'");
        }
    }
    if (!player_defined) {
        reader.fail("the player start is missing");
    }
    return level;
}

}

Fixed_levels::Fixed_levels(const std::string& path) {
    Level_file_reader reader(path);
    std::string line;
    while (reader.next_line(line)) {
        std::istringstream stream(line);
        std::string keyword;
        stream >> keyword;
        if (keyword != "level") {
            reader.fail("expected 'level'");
        }
        levels.push_back(read_level(reader));
    }
    if (levels.empty()) {
        throw std::runtime_error("Levels file " + path + " contains no levels");
    }
}

bool Fixed_levels::has_level(int index) const {
    return index >= 0 && index < static_cast<int>(levels.size());
}

Level_data Fixed_levels::make_level(int index, Random_generator&, const Status_catalog&) const {
    return levels.at(static_cast<std::size_t>(index));
}

std::string Fixed_levels::id() const {
    return "fixed";
}
