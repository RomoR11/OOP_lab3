#include "Ability_selection_controller.h"
#include "Reward_option.h"
#include <optional>
#include <vector>

Ability_selection_controller::Ability_selection_controller(const Ability_factory& ability_factory, Command_input& command_input, Game_renderer& renderer)
    : ability_factory(ability_factory), command_input(command_input), renderer(renderer) {}

int Ability_selection_controller::read_choice(int option_count) {
    while (true) {
        std::optional<int> choice = command_input.read_menu_choice(option_count);
        if (choice.has_value()) {
            return *choice;
        }
        if (command_input.is_input_closed()) {
            return 1;
        }
        renderer.show_invalid_input();
    }
}

void Ability_selection_controller::choose_initial_ability(Robot& player) {
    const std::vector<IAbility*>& prototypes = ability_factory.get_all();
    renderer.show_ability_menu("Choose your starting ability:", prototypes);

    int choice = read_choice(static_cast<int>(prototypes.size()));
    Ability_kind kind = prototypes[choice - 1]->get_kind();
    player.get_ability_book().learn(ability_factory.get_prototype(kind));
    renderer.show_reward_applied(Reward_option{Reward_type::learn, kind});
}

void Ability_selection_controller::run_reward_menu(Robot& player) {
    Ability_book& book = player.get_ability_book();

    std::vector<Reward_option> options;
    for (const IAbility* prototype : ability_factory.get_all()) {
        if (book.find(prototype->get_kind()) == nullptr) {
            options.push_back(Reward_option{Reward_type::learn, prototype->get_kind()});
        }
    }
    for (const IAbility* owned : book.get_all()) {
        if (owned->can_upgrade()) {
            options.push_back(Reward_option{Reward_type::upgrade, owned->get_kind()});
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
        book.learn(ability_factory.get_prototype(selected.kind));
    } else {
        book.find(selected.kind)->upgrade();
    }
    player.spend_pending_reward();
    renderer.show_reward_applied(selected);
}
