#pragma once
#include "Ability_result.h"
#include "Game_field.h"
#include "Game_outcome.h"
#include "IAbility.h"
#include "Inventory.h"
#include "Reward_option.h"
#include "Robot_roster.h"
#include <string>
#include <vector>

class IGame_view {
public:
    virtual ~IGame_view() {}

    virtual void render(const Game_field& field, const Robot_roster& roster) const = 0;
    virtual void switch_mode() = 0;

    virtual void show_text(const std::string& text) const = 0;
    virtual void show_menu(const std::string& title, const std::vector<std::string>& options) const = 0;
    virtual void show_invalid_input() const = 0;
    virtual void show_no_speed() const = 0;
    virtual void show_wall_blocked() const = 0;
    virtual void show_not_enough_energy(int required) const = 0;
    virtual void show_not_enough_speed(int required, int available) const = 0;
    virtual void show_movement_blocked() const = 0;
    virtual void show_attack(int energy_spent) const = 0;
    virtual void show_enemy_destroyed(int xp_gained) const = 0;
    virtual void show_outcome(Game_outcome outcome) const = 0;

    virtual void show_ability_menu(const std::string& title, const std::vector<const IAbility*>& abilities) const = 0;
    virtual void show_item_menu(const Inventory& inventory) const = 0;
    virtual void show_reward_menu(const std::vector<Reward_option>& options) const = 0;
    virtual void show_reward_applied(const Reward_option& option) const = 0;
    virtual void show_no_rewards() const = 0;
    virtual void show_no_abilities() const = 0;
    virtual void show_no_items() const = 0;
    virtual void show_ability_result(const IAbility& ability, Ability_result result) const = 0;
    virtual void show_item_used(const std::string& name) const = 0;
};
