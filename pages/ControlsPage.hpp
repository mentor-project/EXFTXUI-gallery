#pragma once

#include "exftxui/State/Button.hpp"
#include "exftxui/State/Checkbox.hpp"
#include "exftxui/State/Toggle.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

namespace gallery
{

class ControlsPage
{
public:
    ControlsPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render() const;

private:
    static constexpr int kFocusCount = 5;

    void syncFocus();
    void moveFocus(int delta);
    const char *focusName() const;

    exftxui::ButtonState save{"Save"};
    exftxui::ButtonState remove{"Delete"};
    exftxui::ButtonState apply{"Apply", true};
    exftxui::CheckboxState wrap{"Word wrap", true};
    exftxui::CheckboxState numbers{"Line numbers", false};
    exftxui::ToggleState theme{{"Light", "Dark", "Auto"}};
    int save_presses   = 0;
    int delete_presses = 0;
    int focus          = 0;
};

} // namespace gallery
