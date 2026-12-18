#include "Game_renderer.h"
#include <iostream>

namespace {

int ansi_code(Color color) {
    switch (color) {
        case Color::red: return 31;
        case Color::green: return 32;
        case Color::yellow: return 33;
        case Color::blue: return 34;
        case Color::magenta: return 35;
        case Color::cyan: return 36;
        case Color::white: return 37;
        case Color::gray: return 90;
        case Color::bright_red: return 91;
        case Color::bright_green: return 92;
        case Color::bright_yellow: return 93;
        case Color::bright_cyan: return 96;
        case Color::default_color: return 0;
    }
    return 0;
}

std::string paint(Color color, const std::string& text) {
    if (color == Color::default_color) {
        return text;
    }
    return "\033[" + std::to_string(ansi_code(color)) + "m" + text + "\033[0m";
}

std::string ability_name(Ability_kind kind) {
    switch (kind) {
        case Ability_kind::area_strike: return "Area strike";
        case Ability_kind::ranged_strike: return "Ranged strike";
        case Ability_kind::heal: return "Heal";
        case Ability_kind::teleport: return "Teleport";
    }
    return "Unknown ability";
}

std::string ability_upgrade_hint(Ability_kind kind) {
    switch (kind) {
        case Ability_kind::area_strike: return "bigger radius";
        case Ability_kind::ranged_strike: return "more damage";
        case Ability_kind::heal: return "more healing";
        case Ability_kind::teleport: return "lower energy cost";
    }
    return "";
}

std::string item_name(Item_kind kind) {
    switch (kind) {
        case Item_kind::health: return "Health potion";
        case Item_kind::energy: return "Energy cell";
        case Item_kind::attack_boost: return "Attack boost";
    }
    return "Unknown item";
}

}

Game_renderer::Game_renderer()
    : modes{&plain_mode, &classic_mode, &contrast_mode, &colorblind_mode}, current_mode(0) {}

void Game_renderer::switch_mode() {
    current_mode = (current_mode + 1) % mode_count;
    std::cout << "Display mode: " << modes[current_mode]->get_name() << "\n";
}

void Game_renderer::render(const Game_field& field, const Robot_roster& roster) const {
    const IDisplay_mode& mode = *modes[current_mode];

    std::cout << "\n--- Game Field ---\n";
    std::cout << "  ";
    for (int x = 0; x < field.get_width(); ++x) {
        std::cout << x % 10 << " ";
    }
    std::cout << "\n";

    for (int y = 0; y < field.get_height(); ++y) {
        std::cout << y % 10 << " ";
        for (int x = 0; x < field.get_width(); ++x) {
            Coordinates current_pos{x, y};
            const Robot* robot_here = roster.find_at(current_pos);

            if (robot_here != nullptr) {
                Robot_role role = robot_here->get_role();
                std::cout << paint(mode.get_robot_color(role), role == Robot_role::player ? "P" : "E") << " ";
            } else {
                int passability = field.get_passability_level(current_pos);
                bool apply_status = field.is_apply_status(current_pos);
                const char* symbol = passability == 0 ? "#" : (passability == 1 ? "." : "~");
                std::cout << paint(mode.get_cell_color(passability, apply_status), symbol) << " ";
            }
        }
        std::cout << "\n";
    }

    const Robot* player = roster.find_player();
    if (player != nullptr) {
        std::cout << "Player Stats: HP " << player->get_current_health() << "/" << player->get_max_health()
                  << " | Energy " << player->get_current_energy() << "/" << player->get_max_energy()
                  << " | Speed " << player->get_speed() << "/" << player->get_max_speed()
                  << " | Rank " << player->get_rank() << " | XP " << player->get_current_xp() << "/" << player->get_xp_to_next_rank() << "\n";

        std::cout << "Abilities: ";
        const std::vector<IAbility*>& abilities = player->get_ability_book().get_all();
        if (abilities.empty()) {
            std::cout << "none";
        }
        for (std::size_t i = 0; i < abilities.size(); ++i) {
            std::cout << (i > 0 ? ", " : "") << ability_name(abilities[i]->get_kind())
                      << " (" << abilities[i]->get_energy_cost() << ")";
        }
        std::cout << "\n";

        const Inventory& inventory = player->get_inventory();
        std::cout << "Items (" << inventory.get_count() << "/" << inventory.get_capacity() << "): ";
        if (inventory.get_count() == 0) {
            std::cout << "none";
        }
        for (int i = 0; i < inventory.get_count(); ++i) {
            std::cout << (i > 0 ? ", " : "") << item_name(inventory.get_all()[i]->get_kind());
        }
        std::cout << "\n";
    }

    for (const Robot* r : roster.get_all()) {
        if (r->get_role() == Robot_role::enemy && r->is_alive()) {
            std::cout << "Enemy Stats: HP " << r->get_current_health() << "/" << r->get_max_health()
                      << " | Energy " << r->get_current_energy() << "/" << r->get_max_energy()
                      << " | Speed " << r->get_speed() << "/" << r->get_max_speed() << "\n";
        }
    }

    std::cout << "----------------\n";
}

void Game_renderer::show_game_start() const {
    std::cout << "Starting Game...\n";
}

void Game_renderer::show_invalid_input() const {
    std::cout << "Invalid input. Please try again.\n";
}

void Game_renderer::show_no_speed() const {
    std::cout << "No speed left! Turn ends.\n";
}

void Game_renderer::show_wall_blocked() const {
    std::cout << "Cannot move there: the cell is impassable (wall). Choose another direction.\n";
}

void Game_renderer::show_not_enough_energy(int required) const {
    std::cout << "Not enough energy to attack! Need " << required << " energy. Choose another action.\n";
}

void Game_renderer::show_not_enough_speed(int required, int available) const {
    std::cout << "Not enough speed to move there! Need " << required
              << " speed, have " << available << ". Choose another direction.\n";
}

void Game_renderer::show_movement_blocked() const {
    std::cout << "Movement is blocked by a status effect! Turn ends.\n";
}

void Game_renderer::show_attack(int energy_spent) const {
    std::cout << "Attack! Energy spent: " << energy_spent << ".\n";
}

void Game_renderer::show_enemy_destroyed(int xp_gained) const {
    std::cout << "Enemy destroyed! You gained " << xp_gained << " XP.\n";
}

void Game_renderer::show_outcome(Game_outcome outcome) const {
    if (outcome == Game_outcome::defeat) {
        std::cout << "Game Over! You were defeated.\n";
    } else if (outcome == Game_outcome::victory) {
        std::cout << "Victory! All enemies destroyed.\n";
    }
}

void Game_renderer::show_ability_menu(const std::string& title, const std::vector<IAbility*>& abilities) const {
    std::cout << title << "\n";
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        std::cout << "  " << i + 1 << ") " << ability_name(abilities[i]->get_kind())
                  << " | cost " << abilities[i]->get_energy_cost()
                  << (abilities[i]->requires_target() ? " | needs target" : "") << "\n";
    }
}

void Game_renderer::show_item_menu(const Inventory& inventory) const {
    std::cout << "Your items:\n";
    for (int i = 0; i < inventory.get_count(); ++i) {
        std::cout << "  " << i + 1 << ") " << item_name(inventory.get_all()[i]->get_kind()) << "\n";
    }
}

void Game_renderer::show_reward_menu(const std::vector<Reward_option>& options) const {
    std::cout << "Rank up! Choose a reward:\n";
    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << "  " << i + 1 << ") ";
        if (options[i].type == Reward_type::learn) {
            std::cout << "Learn " << ability_name(options[i].kind);
        } else {
            std::cout << "Upgrade " << ability_name(options[i].kind) << " (" << ability_upgrade_hint(options[i].kind) << ")";
        }
        std::cout << "\n";
    }
}

void Game_renderer::show_reward_applied(const Reward_option& option) const {
    if (option.type == Reward_type::learn) {
        std::cout << "You learned " << ability_name(option.kind) << ".\n";
    } else {
        std::cout << ability_name(option.kind) << " upgraded.\n";
    }
}

void Game_renderer::show_no_rewards() const {
    std::cout << "Rank up! Nothing left to learn or upgrade.\n";
}

void Game_renderer::show_no_abilities() const {
    std::cout << "You have no abilities yet.\n";
}

void Game_renderer::show_no_items() const {
    std::cout << "Your inventory is empty.\n";
}

void Game_renderer::show_ability_result(const IAbility& ability, Ability_result result) const {
    std::string name = ability_name(ability.get_kind());
    switch (result) {
        case Ability_result::success:
            std::cout << name << " used. Energy spent: " << ability.get_energy_cost() << ".\n";
            return;
        case Ability_result::not_learned:
            std::cout << "You have not learned " << name << ".\n";
            return;
        case Ability_result::not_enough_energy:
            std::cout << "Not enough energy for " << name << "! Need " << ability.get_energy_cost() << ".\n";
            return;
        case Ability_result::overloaded:
            std::cout << "Overload! " << name << " failed to activate.\n";
            return;
        case Ability_result::invalid_target:
            std::cout << "Invalid target for " << name << ".\n";
            return;
    }
}

void Game_renderer::show_item_used(Item_kind kind) const {
    std::cout << "Item used: " << item_name(kind) << ".\n";
}
