#include "Robot.h"
#include <algorithm>

Robot::Robot(int max_health, int attack_power, int max_energy, int xp_to_next_rank, int speed, int inventory_capacity, Coordinates start_pos, Robot_role role)
    : current_health(max_health), max_health(max_health), attack_power(attack_power),
      current_energy(max_energy), max_energy(max_energy), current_xp(0),
      xp_to_next_rank(xp_to_next_rank), rank(1), speed(speed), max_speed(speed),
      position(start_pos), role(role), inventory(inventory_capacity), pending_rewards(0), abilities_used(0) {}

void Robot::clamp_health() {
    if (current_health < 0) current_health = 0;
    if (current_health > max_health) current_health = max_health;
}

void Robot::clamp_energy() {
    if (current_energy < 0) current_energy = 0;
    if (current_energy > max_energy) current_energy = max_energy;
}

void Robot::clamp_speed() {
    if (speed < 0) speed = 0;
    if (speed > max_speed) speed = max_speed;
}

int Robot::get_current_health() const { return current_health; }
int Robot::get_max_health() const { return max_health; }
int Robot::get_current_energy() const { return current_energy; }
int Robot::get_max_energy() const { return max_energy; }
int Robot::get_current_xp() const { return current_xp; }
int Robot::get_xp_to_next_rank() const { return xp_to_next_rank; }
int Robot::get_rank() const { return rank; }
int Robot::get_speed() const { return speed; }
int Robot::get_max_speed() const { return max_speed; }
Coordinates Robot::get_position() const { return position; }
Robot_role Robot::get_role() const { return role; }
bool Robot::is_alive() const { return current_health > 0; }
int Robot::get_pending_rewards() const { return pending_rewards; }
int Robot::get_base_attack() const { return attack_power; }
int Robot::get_abilities_used() const { return abilities_used; }

Robot_state Robot::get_state() const {
    return Robot_state{current_health, max_health, attack_power, current_energy, max_energy, current_xp,
                       xp_to_next_rank, rank, speed, max_speed, pending_rewards, abilities_used, position};
}

void Robot::set_state(const Robot_state& state) {
    current_health = state.current_health;
    max_health = state.max_health;
    attack_power = state.attack_power;
    current_energy = state.current_energy;
    max_energy = state.max_energy;
    current_xp = state.current_xp;
    xp_to_next_rank = state.xp_to_next_rank;
    rank = state.rank;
    speed = state.speed;
    max_speed = state.max_speed;
    pending_rewards = state.pending_rewards;
    abilities_used = state.abilities_used;
    position = state.position;
}

Status_set& Robot::get_status_set() { return statuses; }
const Status_set& Robot::get_status_set() const { return statuses; }

Inventory& Robot::get_inventory() { return inventory; }
const Inventory& Robot::get_inventory() const { return inventory; }
Ability_book& Robot::get_ability_book() { return ability_book; }
const Ability_book& Robot::get_ability_book() const { return ability_book; }

void Robot::take_damage(int amount) {
    if (amount < 0) return;
    Status_event event{Status_event_type::damage, *this, amount, false};
    statuses.dispatch(event);
    current_health -= event.value;
    clamp_health();
}

int Robot::heal(int amount) {
    if (amount < 0) return 0;
    int excess = std::max(0, current_health + amount - max_health);
    current_health += amount;
    clamp_health();
    return excess;
}

void Robot::spend_energy(int amount) {
    if (amount < 0) return;
    current_energy -= amount;
    clamp_energy();
}

void Robot::restore_energy(int amount) {
    if (amount < 0) return;
    current_energy += amount;
    clamp_energy();
}

void Robot::restore_speed() {
    speed = max_speed;
}

void Robot::gain_xp(int amount) {
    if (amount < 0) return;
    current_xp += amount;

    while (current_xp >= xp_to_next_rank) {
        current_xp -= xp_to_next_rank;
        rank_up();
        if (role == Robot_role::player) {
            ++pending_rewards;
        }
    }
}

void Robot::rank_up() {
    rank++;
    max_health += 10;
    current_health = max_health;
    max_energy += 10;
    attack_power += 5;
    max_speed += 1;
    xp_to_next_rank = static_cast<int>(xp_to_next_rank * 1.5);
    speed = max_speed;
}

void Robot::promote_to_rank(int target_rank) {
    while (rank < target_rank) {
        rank_up();
    }
}

void Robot::note_ability_used() {
    ++abilities_used;
}

void Robot::prepare_for_next_level(const Coordinates& start, bool clear_statuses) {
    position = start;
    current_energy = max_energy;
    speed = max_speed;
    abilities_used = 0;
    if (clear_statuses) {
        statuses.clear();
    }
}

void Robot::spend_pending_reward() {
    if (pending_rewards > 0) {
        --pending_rewards;
    }
}

void Robot::move_to(const Coordinates& new_pos, int passability_level) {
    position = new_pos;
    speed -= passability_level;
    clamp_speed();
}

void Robot::teleport_to(const Coordinates& new_pos) {
    position = new_pos;
}

void Robot::end_turn() {
    Status_event event{Status_event_type::turn_end, *this, 0, false};
    statuses.dispatch(event);
    restore_speed();
    restore_energy(energy_regen_per_turn);
    abilities_used = 0;
}

void Robot::deal_damage_to(Robot& target) {
    deal_damage_to(target, get_attack_power());
}

void Robot::deal_damage_to(Robot& target, int amount) {
    bool was_alive = target.is_alive();
    target.take_damage(amount);
    if (was_alive && !target.is_alive()) {
        gain_xp(kill_xp_reward);
        heal(kill_heal_reward);
    }
}

void Robot::interact_with(Robot& other) {
    if (role != other.role) {
        deal_damage_to(other);
    } else {
        other.heal(get_attack_power() / 2);
    }
    speed = 0;
}

void Robot::add_status(const IStatus& status, int amount) {
    statuses.apply(status, amount, *this);
}

bool Robot::consume_ability_block() {
    Status_event event{Status_event_type::ability, *this, 0, false};
    statuses.dispatch(event);
    return event.blocked;
}

int Robot::get_attack_power() {
    Status_event event{Status_event_type::attack_query, *this, attack_power, false};
    statuses.dispatch(event);
    return event.value;
}

bool Robot::is_movement_blocked() {
    Status_event event{Status_event_type::move, *this, 0, false};
    statuses.dispatch(event);
    return event.blocked;
}
