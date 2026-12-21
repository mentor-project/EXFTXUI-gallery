#include "DropdownPage.hpp"

#include "exftxui/Component/Collapsible.hpp"
#include "exftxui/Component/Dropdown.hpp"
#include "exftxui/Event/Collapsible.hpp"
#include "exftxui/Event/Dropdown.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

DropdownPage::DropdownPage()
{
    syncFocus();
}

void DropdownPage::syncFocus()
{
    collapsible.setFocused(focus == 1);
}

bool DropdownPage::handleEvent(const Event &event)
{
    if (event.is_mouse())
    {
        if (handleDropdownEvent(dropdown, event))
        {
            focus = 0;
            syncFocus();
            return true;
        }
        if (!isLeftMousePress(event))
            return false;
        if (dropdown.isOpen())
        {
            dropdown.close();
            return true;
        }
        if (handleCollapsibleEvent(collapsible, event))
        {
            focus = 1;
            syncFocus();
            return true;
        }
        return false;
    }

    if (dropdown.isOpen())
        return handleDropdownEvent(dropdown, event);
    if (event == Event::ArrowUp || event == Event::Character('k'))
    {
        focus = (focus + 1) % 2; // two focusable widgets
        syncFocus();
        return true;
    }
    if (event == Event::ArrowDown || event == Event::Character('j'))
    {
        focus = (focus + 1) % 2;
        syncFocus();
        return true;
    }
    if (focus == 0)
        return handleDropdownEvent(dropdown, event);
    return handleCollapsibleEvent(collapsible, event);
}

Element DropdownPage::render() const
{
    Element dropdown_view = renderDropdown(dropdown);
    if (focus != 0 && !dropdown.isOpen())
        dropdown_view = dropdown_view | dim;

    Element collapsible_view = renderCollapsible(collapsible, vbox({
                                                                  text("  Content is only rendered while expanded."),
                                                                  text("  Pass any ftxui::Element as the content."),
                                                              }));
    if (focus != 1)
        collapsible_view = collapsible_view | dim;

    return vbox({
        text("DropdownState / renderDropdown() / handleDropdownEvent() & CollapsibleState") | dim | center,
        separator(),
        hbox({
            vbox({
                text("Dropdown") | bold,
                dropdown_view,
                text("selected: " + std::string{dropdown.getSelection().getSelectedLabel()}) | dim,
            }) |
                flex,
            separator(),
            vbox({
                text("Collapsible") | bold,
                collapsible_view,
            }) |
                flex,
        }) |
            flex,
        separator(),
        hbox({
            text("focus: ") | dim,
            text(focus == 0 ? "Dropdown" : "Collapsible") | bold,
            text("  |  dropdown open=") | dim,
            text(dropdown.isOpen() ? "yes" : "no") | bold,
            text("  |  expanded=") | dim,
            text(collapsible.isExpanded() ? "yes" : "no") | bold,
        }) | hcenter,
    });
}

} // namespace gallery
