#include "Controls_loader.h"
#include <cctype>
#include <fstream>
#include <map>
#include <set>

namespace {

std::string trim(const std::string& text) {
    std::size_t begin = text.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(begin, end - begin + 1);
}

Controls_result use_defaults(const std::string& path, const std::string& reason) {
    return Controls_result{Key_bindings::defaults(), true,
                           "Controls file " + path + " is not valid (" + reason + "). Default controls are used."};
}

}

Controls_result Controls_loader::load(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        return Controls_result{Key_bindings::defaults(), true,
                               "Controls file " + path + " was not found. Default controls are used."};
    }

    std::map<std::string, char> keys_by_name;
    std::set<char> used_keys;
    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        ++line_number;
        std::string text = trim(line);
        if (text.empty()) {
            continue;
        }

        std::size_t equals = text.find('=');
        if (equals == std::string::npos) {
            return use_defaults(path, "line " + std::to_string(line_number) + " has no '='");
        }
        std::string name = trim(text.substr(0, equals));
        std::string key_text = trim(text.substr(equals + 1));

        bool known = false;
        for (const Bindable_command& entry : Key_bindings::bindable_commands()) {
            if (name == entry.name) {
                known = true;
            }
        }
        if (!known) {
            return use_defaults(path, "unknown command '" + name + "'");
        }
        if (key_text.size() != 1 || std::isspace(static_cast<unsigned char>(key_text[0]))) {
            return use_defaults(path, "command '" + name + "' must have exactly one key");
        }
        if (keys_by_name.count(name) > 0) {
            return use_defaults(path, "command '" + name + "' has several keys");
        }

        char key = static_cast<char>(std::tolower(static_cast<unsigned char>(key_text[0])));
        if (used_keys.count(key) > 0) {
            return use_defaults(path, std::string("key '") + key + "' is used for several commands");
        }
        used_keys.insert(key);
        keys_by_name[name] = key;
    }

    Key_bindings bindings;
    for (const Bindable_command& entry : Key_bindings::bindable_commands()) {
        auto found = keys_by_name.find(entry.name);
        if (found == keys_by_name.end()) {
            return use_defaults(path, std::string("command '") + entry.name + "' has no key");
        }
        bindings.bind(found->second, entry.command);
    }
    return Controls_result{bindings, false, ""};
}
