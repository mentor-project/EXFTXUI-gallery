#pragma once

#include "exftxui/State/OptionList.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>
#include <vector>

namespace gallery
{

class OptionListPage
{
public:
    OptionListPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render(int terminal_width) const;

private:
    exftxui::OptionListState &activeState();

    const std::vector<std::string> choice_labels = {
        "Open file",
        "Save file",
        "Recent files",
        "A very long option label that demonstrates how wrappedtext() breaks lines inside an option row",
        "Preferences",
        "Command palette",
        "Another long entry that takes up more than one line when the panel is narrow",
        "Quit",
    };
    const std::vector<std::string> single_labels = {
        "Small",
        "Medium",
        "Large",
        "Extra large",
    };
    const std::vector<std::string> multiple_labels = {
        "Word wrap",
        "Line numbers",
        "Auto indent",
        "Show whitespace",
        "Highlight matches",
        "Dark theme",
        "Sync scroll",
    };

    exftxui::OptionListState choice_state{exftxui::OptionMode::choice};
    exftxui::OptionListState single_state{exftxui::OptionMode::single};
    exftxui::OptionListState multiple_state{exftxui::OptionMode::multiple};

    int active_list    = 0;
    std::string picked = "(none)";
};

} // namespace gallery
