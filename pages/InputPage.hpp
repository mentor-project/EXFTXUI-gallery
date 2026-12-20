#pragma once

#include "exftxui/State/Input.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

namespace gallery
{

class InputPage
{
public:
    InputPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render() const;

private:
    exftxui::InputState input;
    exftxui::InputState sample_focused;
    exftxui::InputState sample_placeholder;
    exftxui::InputState sample_unfocused;
};

} // namespace gallery
