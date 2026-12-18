#pragma once
#include "Ability_book.h"
#include "Coordinates.h"
#include "Inventory.h"
#include "Status_kind.h"
#include "Status_registry.h"
#include "Status_set.h"

enum class Robot_role {
    player,
    enemy
};

class Robot {
private:
    static constexpr int energy_regen_per_turn = 10;

    int current_health;
    int max_health;
    int attack_power;
    int current_energy;
    int max_energy;
    int current_xp;
    int xp_to_next_rank;
    int rank;
    int speed;
    int max_speed;
    Coordinates position;
    Robot_role role;
    Status_set statuses;
    Inventory inventory;
    Ability_book ability_book;
    int pending_rewards;

    void clamp_health();
    void clamp_energy();
    void clamp_speed();

public:
    static constexpr int kill_xp_reward = 50;
    static constexpr int kill_heal_reward = 10;

    Robot(int max_health, int attack_power, int max_energy, int xp_to_next_rank, int speed, int inventory_capacity, Coordinates start_pos, Robot_role role, const Status_registry& status_registry);

    int get_current_health() const;
    int get_max_health() const;
    int get_attack_power();
    int get_current_energy() const;
    int get_max_energy() const;
    int get_current_xp() const;
    int get_xp_to_next_rank() const;
    int get_rank() const;
    int get_speed() const;
    int get_max_speed() const;
    Coordinates get_position() const;
    Robot_role get_role() const;
    bool is_alive() const;
    bool is_movement_blocked();
    int get_pending_rewards() const;

    Inventory& get_inventory();
    const Inventory& get_inventory() const;
    Ability_book& get_ability_book();
    const Ability_book& get_ability_book() const;

    void take_damage(int amount);
    int heal(int amount);
    void spend_energy(int amount);
    void restore_energy(int amount);
    void gain_xp(int amount);
    void spend_pending_reward();
    void restore_speed();
    void move_to(const Coordinates& new_pos, int passability_level);
    void teleport_to(const Coordinates& new_pos);
    void end_turn();

    void add_status(Status_kind kind, int amount);
    bool consume_ability_block();

    void deal_damage_to(Robot& target);
    void deal_damage_to(Robot& target, int amount);
    void interact_with(Robot& other);
};
