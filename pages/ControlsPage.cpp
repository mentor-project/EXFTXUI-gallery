#include "ControlsPage.hpp"

#include "exftxui/exftxui.hpp"
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

ControlsPage::ControlsPage()
{
    syncFocus();
}

void ControlsPage::syncFocus()
{
    save.setFocused(focus == 0);
    remove.setFocused(focus == 1);
    wrap.setFocused(focus == 2);
    numbers.setFocused(focus == 3);
}

void ControlsPage::moveFocus(int delta)
{
    focus = (focus + delta + kFocusCount) % kFocusCount;
    syncFocus();
}

const char *ControlsPage::focusName() const
{
    switch (focus)
    {
    case 0:
        return "Save button";
    case 1:
        return "Delete button";
    case 2:
        return "Word wrap checkbox";
    case 3:
        return "Line numbers checkbox";
    default:
        return "Theme toggle";
    }
}

bool ControlsPage::handleEvent(const Event &event)
{
    if (event.is_mouse())
    {
        if (!isLeftMousePress(event))
            return false;
        if (handleButtonEvent(save, event))
        {
            focus = 0;
            syncFocus();
            if (save.consumePress())
                ++save_presses;
            return true;
        }
        if (handleButtonEvent(remove, event))
        {
            focus = 1;
            syncFocus();
            if (remove.consumePress())
                ++delete_presses;
            return true;
        }
        if (handleCheckboxEvent(wrap, event))
        {
            focus = 2;
            syncFocus();
            return true;
        }
        if (handleCheckboxEvent(numbers, event))
        {
            focus = 3;
            syncFocus();
            return true;
        }
        if (handleToggleEvent(theme, event))
        {
            focus = 4;
            syncFocus();
            return true;
        }
        return false;
    }

    if (event == Event::ArrowUp || event == Event::Character('k'))
    {
        moveFocus(-1);
        return true;
    }
    if (event == Event::ArrowDown || event == Event::Character('j'))
    {
        moveFocus(1);
        return true;
    }
    switch (focus)
    {
    case 0:
        if (handleButtonEvent(save, event))
        {
            if (save.consumePress())
                ++save_presses;
            return true;
        }
        return false;
    case 1:
        if (handleButtonEvent(remove, event))
        {
            if (remove.consumePress())
                ++delete_presses;
            return true;
        }
        return false;
    case 2:
        return handleCheckboxEvent(wrap, event);
    case 3:
        return handleCheckboxEvent(numbers, event);
    default:
        return handleToggleEvent(theme, event);
    }
}

Element ControlsPage::render() const
{
    Element theme_view = renderToggle(theme);
    if (focus != 4)
        theme_view = theme_view | dim;

    return vbox({
        text("ButtonState / CheckboxState / ToggleState stateless views") | dim | center,
        separator(),
        hbox({
            window(text("Buttons"),
                   vbox({
                       hbox({renderButton(save), text(" "), renderButton(remove), text(" "), renderButton(apply)}),
                       text("Save presses: " + std::to_string(save_presses)) | dim,
                       text("Delete presses: " + std::to_string(delete_presses)) | dim,
                   })) |
                flex,
            window(text("Checkboxes"),
                   vbox({
                       renderCheckbox(wrap),
                       renderCheckbox(numbers),
                   })) |
                flex,
            window(text("Toggle"),
                   vbox({
                       theme_view,
                       text("selected: " + std::string{theme.getSelectedLabel()}) | dim,
                   })) |
                flex,
        }),
        separator(),
        hbox({
            text("focus: ") | dim,
            text(focusName()) | bold,
            text("  |  wrap=") | dim,
            text(wrap.isChecked() ? "on" : "off") | bold,
            text("  numbers=") | dim,
            text(numbers.isChecked() ? "on" : "off") | bold,
        }) | hcenter,
    });
}

} // namespace gallery
