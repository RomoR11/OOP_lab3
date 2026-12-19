#include "File_visualization.h"
#include "Color_names.h"
#include "Standard_visualization.h"
#include <fstream>
#include <set>
#include <sstream>

namespace {

constexpr std::size_t max_modes = 10;
constexpr std::size_t max_mode_name = 40;

struct Parse_problem {
    std::string message;
};

std::string trim(const std::string& text) {
    std::size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

bool entity_from_name(const std::string& name, Entity_kind& kind) {
    if (name == "wall") { kind = Entity_kind::wall; return true; }
    if (name == "floor") { kind = Entity_kind::floor; return true; }
    if (name == "rough") { kind = Entity_kind::rough; return true; }
    if (name == "player") { kind = Entity_kind::player; return true; }
    if (name == "enemy") { kind = Entity_kind::enemy; return true; }
    return false;
}

struct Mode_builder {
    Display_mode_style style;
    bool defined[entity_kind_count] = {false, false, false, false, false};
    bool status_defined = false;
};

void finish_mode(const Mode_builder& builder, std::vector<Display_mode_style>& result) {
    static const char* names[entity_kind_count] = {"wall", "floor", "rough", "player", "enemy"};
    for (std::size_t i = 0; i < entity_kind_count; ++i) {
        if (!builder.defined[i]) {
            throw Parse_problem{"mode '" + builder.style.name + "' does not define '" + names[i] + "'"};
        }
    }
    if (!builder.status_defined) {
        throw Parse_problem{"mode '" + builder.style.name + "' does not define 'status_cell'"};
    }
    std::set<char> symbols;
    for (const Symbol_style& entity : builder.style.entities) {
        if (!symbols.insert(entity.symbol).second) {
            throw Parse_problem{"mode '" + builder.style.name + "' uses the symbol '" + std::string(1, entity.symbol) + "' for several entities"};
        }
    }
    result.push_back(builder.style);
}

std::vector<Display_mode_style> parse(std::ifstream& file) {
    std::vector<Display_mode_style> result;
    std::set<std::string> mode_names;
    Mode_builder current;
    bool in_mode = false;

    std::string line;
    int line_number = 0;
    auto fail = [&](const std::string& message) {
        throw Parse_problem{"line " + std::to_string(line_number) + ": " + message};
    };

    while (std::getline(file, line)) {
        ++line_number;
        std::string text = trim(line);
        if (text.empty() || text[0] == ';') {
            continue;
        }

        std::istringstream stream(text);
        std::string keyword;
        stream >> keyword;

        if (keyword == "mode") {
            std::string name;
            std::getline(stream, name);
            name = trim(name);
            if (name.empty() || name.size() > max_mode_name) {
                fail("the mode needs a name of up to 40 characters");
            }
            if (in_mode) {
                finish_mode(current, result);
            }
            if (result.size() >= max_modes) {
                fail("too many modes");
            }
            if (!mode_names.insert(name).second) {
                fail("mode '" + name + "' is defined twice");
            }
            current = Mode_builder();
            current.style.name = name;
            current.style.status_cell_color = Color::default_color;
            in_mode = true;
            continue;
        }

        if (!in_mode) {
            fail("expected 'mode <name>' before '" + keyword + "'");
        }

        std::string extra;
        if (keyword == "status_cell") {
            std::string color_text;
            if (!(stream >> color_text) || (stream >> extra)) {
                fail("expected \"status_cell <color>\"");
            }
            std::optional<Color> color = parse_color(color_text);
            if (!color.has_value()) {
                fail("unknown color '" + color_text + "'");
            }
            if (current.status_defined) {
                fail("'status_cell' is defined twice");
            }
            current.style.status_cell_color = *color;
            current.status_defined = true;
            continue;
        }

        Entity_kind kind;
        if (!entity_from_name(keyword, kind)) {
            fail("unknown keyword '" + keyword + "'");
        }
        std::string symbol_text, color_text;
        if (!(stream >> symbol_text >> color_text) || (stream >> extra)) {
            fail("expected \"" + keyword + " <symbol> <color>\"");
        }
        if (symbol_text.size() != 1 || symbol_text[0] < 33 || symbol_text[0] > 126) {
            fail("the symbol must be one printable character");
        }
        std::optional<Color> color = parse_color(color_text);
        if (!color.has_value()) {
            fail("unknown color '" + color_text + "'");
        }
        std::size_t index = static_cast<std::size_t>(kind);
        if (current.defined[index]) {
            fail("'" + keyword + "' is defined twice in the mode");
        }
        current.style.entities[index] = Symbol_style{symbol_text[0], *color};
        current.defined[index] = true;
    }

    if (in_mode) {
        finish_mode(current, result);
    }
    if (result.empty()) {
        throw Parse_problem{"the file defines no modes"};
    }
    return result;
}

}

File_visualization::File_visualization(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        modes = Standard_visualization::make_modes();
        warning = "Visualization file " + path + " was not found. The standard visualization is used.";
        return;
    }
    try {
        modes = parse(file);
    } catch (const Parse_problem& problem) {
        modes = Standard_visualization::make_modes();
        warning = "Visualization file " + path + " is not valid (" + problem.message + "). The standard visualization is used.";
    }
}

const std::string& File_visualization::get_warning() const {
    return warning;
}

bool File_visualization::uses_defaults() const {
    return !warning.empty();
}
