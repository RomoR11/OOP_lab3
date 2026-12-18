#pragma once
#include "Ability_kind.h"
#include "Ability_result.h"
#include "Classic_mode.h"
#include "Colorblind_mode.h"
#include "Contrast_mode.h"
#include "Game_field.h"
#include "Game_outcome.h"
#include "IAbility.h"
#include "IDisplay_mode.h"
#include "Inventory.h"
#include "Item_kind.h"
#include "Plain_mode.h"
#include "Reward_option.h"
#include "Robot.h"
#include "Robot_roster.h"
#include <cstddef>
#include <string>
#include <vector>

class Game_renderer {
private:
    static constexpr std::size_t mode_count = 4;

    Plain_mode plain_mode;
    Classic_mode classic_mode;
    Contrast_mode contrast_mode;
    Colorblind_mode colorblind_mode;
    IDisplay_mode* modes[mode_count];
    std::size_t current_mode;

public:
    Game_renderer();
    Game_renderer(const Game_renderer&) = delete;
    Game_renderer& operator=(const Game_renderer&) = delete;

    void render(const Game_field& field, const Robot_roster& roster) const;
    void switch_mode();

    void show_game_start() const;
    void show_invalid_input() const;
    void show_no_speed() const;
    void show_wall_blocked() const;
    void show_not_enough_energy(int required) const;
    void show_not_enough_speed(int required, int available) const;
    void show_movement_blocked() const;
    void show_attack(int energy_spent) const;
    void show_enemy_destroyed(int xp_gained) const;
    void show_outcome(Game_outcome outcome) const;

    void show_ability_menu(const std::string& title, const std::vector<IAbility*>& abilities) const;
    void show_item_menu(const Inventory& inventory) const;
    void show_reward_menu(const std::vector<Reward_option>& options) const;
    void show_reward_applied(const Reward_option& option) const;
    void show_no_rewards() const;
    void show_no_abilities() const;
    void show_no_items() const;
    void show_ability_result(const IAbility& ability, Ability_result result) const;
    void show_item_used(Item_kind kind) const;
};
