#pragma once
#include "Game_renderer.h"
#include "IVisualization.h"
#include <cstddef>
#include <string>
#include <type_traits>
#include <utility>

template <class Visualization>
class Styled_renderer : public Game_renderer {
    static_assert(std::is_base_of<IVisualization, Visualization>::value, "Visualization must implement IVisualization");

private:
    Visualization visualization;
    std::size_t current_mode;

public:
    template <class... Arguments>
    explicit Styled_renderer(Arguments&&... arguments)
        : visualization(std::forward<Arguments>(arguments)...), current_mode(0) {}

    const Visualization& get_visualization() const {
        return visualization;
    }

    void render(const Game_field& field, const Robot_roster& roster) const override {
        draw_field(field, roster, visualization.get_mode(current_mode));
    }

    void switch_mode() override {
        current_mode = (current_mode + 1) % visualization.mode_count();
        show_text("Display mode: " + visualization.get_mode(current_mode).name);
    }
};
