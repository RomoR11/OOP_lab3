#pragma once
#include "Ability_result.h"
#include "Game_field.h"
#include "Game_outcome.h"
#include "IGame_view.h"
#include "IAbility.h"
#include "IVisualization.h"
#include "Inventory.h"
#include "Reward_option.h"
#include "Robot.h"
#include "Robot_roster.h"
#include <cstddef>
#include <string>
#include <vector>

class Game_renderer : public IGame_view {
protected:
    void draw_field(const Game_field& field, const Robot_roster& roster, const Display_mode_style& style) const;

public:
    void show_text(const std::string& text) const override;
    void show_menu(const std::string& title, const std::vector<std::string>& options) const override;
    void show_invalid_input() const override;
    void show_no_speed() const override;
    void show_wall_blocked() const override;
    void show_not_enough_energy(int required) const override;
    void show_not_enough_speed(int required, int available) const override;
    void show_movement_blocked() const override;
    void show_attack(int energy_spent) const override;
    void show_enemy_destroyed(int xp_gained) const override;
    void show_outcome(Game_outcome outcome) const override;

    void show_ability_menu(const std::string& title, const std::vector<const IAbility*>& abilities) const override;
    void show_item_menu(const Inventory& inventory) const override;
    void show_reward_menu(const std::vector<Reward_option>& options) const override;
    void show_reward_applied(const Reward_option& option) const override;
    void show_no_rewards() const override;
    void show_no_abilities() const override;
    void show_no_items() const override;
    void show_ability_result(const IAbility& ability, Ability_result result) const override;
    void show_item_used(const std::string& name) const override;
};
