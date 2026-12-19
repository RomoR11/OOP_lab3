#include "Ability_executor.h"

Ability_executor::Ability_executor(Battle_context& context) : context(context) {}

Ability_result Ability_executor::execute(Robot& user, const IAbility& requested, const std::optional<Coordinates>& target) {
    IAbility* ability = user.get_ability_book().find(requested);
    if (ability == nullptr) {
        return Ability_result::not_learned;
    }

    int cost = ability->get_energy_cost();
    if (user.get_current_energy() < cost) {
        return Ability_result::not_enough_energy;
    }

    if (user.consume_ability_block()) {
        return Ability_result::overloaded;
    }

    Ability_result result = ability->apply(user, context, target);
    if (result == Ability_result::success) {
        user.spend_energy(cost);
    }
    return result;
}
