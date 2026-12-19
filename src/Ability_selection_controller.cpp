#include "Ability_selection_controller.h"
#include "Reward_option.h"
#include <optional>

Ability_selection_controller::Ability_selection_controller(const std::vector<const IAbility*>& abilities, ICommand_source& command_input,
                                                           IGame_view& renderer, const Game_rules& rules)
    : abilities(abilities), command_input(command_input), renderer(renderer), rules(rules) {}

int Ability_selection_controller::read_choice(int option_count) {
    while (true) {
        std::optional<int> choice = command_input.next_choice(option_count);
        if (choice.has_value()) {
            return *choice;
        }
        if (command_input.is_closed()) {
            return 1;
        }
        renderer.show_invalid_input();
    }
}

void Ability_selection_controller::choose_initial_ability(Robot& player) {
    renderer.show_ability_menu("Choose your starting ability:", abilities);

    int choice = read_choice(static_cast<int>(abilities.size()));
    const IAbility* selected = abilities[choice - 1];
    player.get_ability_book().learn(*selected);
    renderer.show_reward_applied(Reward_option{Reward_type::learn, selected});
}

void Ability_selection_controller::run_reward_menu(Robot& player) {
    Ability_book& book = player.get_ability_book();

    std::vector<Reward_option> options;
    for (const IAbility* prototype : abilities) {
        if (book.find(*prototype) == nullptr) {
            options.push_back(Reward_option{Reward_type::learn, prototype});
        }
    }
    for (const IAbility* owned : book.get_all()) {
        if (!rules.no_ability_upgrades && owned->can_upgrade()) {
            options.push_back(Reward_option{Reward_type::upgrade, owned});
        }
    }

    if (options.empty()) {
        player.spend_pending_reward();
        renderer.show_no_rewards();
        return;
    }

    renderer.show_reward_menu(options);
    const Reward_option& selected = options[read_choice(static_cast<int>(options.size())) - 1];

    if (selected.type == Reward_type::learn) {
        book.learn(*selected.ability);
    } else {
        book.find(*selected.ability)->upgrade();
    }
    player.spend_pending_reward();
    renderer.show_reward_applied(selected);
}
