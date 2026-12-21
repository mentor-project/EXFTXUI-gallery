#pragma once

#include "exftxui/State/Collapsible.hpp"
#include "exftxui/State/Dropdown.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

namespace gallery
{

class DropdownPage
{
public:
    DropdownPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render() const;

private:
    void syncFocus();

    exftxui::DropdownState dropdown{{"Alpha", "Beta", "Gamma", "Delta"}};
    exftxui::CollapsibleState collapsible{"Advanced settings", false};
    int focus = 0;
};

} // namespace gallery
