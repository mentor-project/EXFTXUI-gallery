#include "OptionListPage.hpp"

#include "exftxui/Component/OptionList.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include "exftxui/Event/OptionList.hpp"
#include <algorithm>
#include <cstdint>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

namespace
{

std::string maskToString(std::uint32_t mask, int count)
{
    std::string bits;
    bits.reserve(static_cast<std::size_t>(count));
    for (int i = count - 1; i >= 0; --i)
        bits += ((mask >> i) & 1u) != 0 ? '1' : '0';
    return "0b" + bits;
}

} // namespace

OptionListPage::OptionListPage()
{
    choice_state.setMode(OptionMode::choice);
    choice_state.setEntries(choice_labels);

    single_state.setMode(OptionMode::single);
    single_state.setEntries(single_labels);
    single_state.setCursor(1);
    single_state.toggleCursor();
    single_state.setCursor(0);

    multiple_state.setMode(OptionMode::multiple);
    multiple_state.setEntries(multiple_labels);
    multiple_state.setCursor(0);
    multiple_state.toggleCursor();
    multiple_state.setCursor(3);
    multiple_state.toggleCursor();
    multiple_state.setCursor(0);
}

OptionListState &OptionListPage::activeState()
{
    switch (active_list)
    {
    case 0:
        return choice_state;
    case 1:
        return single_state;
    default:
        return multiple_state;
    }
}

bool OptionListPage::handleEvent(const Event &event)
{
    if (event == Event::ArrowLeft || event == Event::Character('h'))
    {
        active_list = (active_list + 2) % 3;
        return true;
    }
    if (event == Event::ArrowRight || event == Event::Character('l'))
    {
        active_list = (active_list + 1) % 3;
        return true;
    }

    auto handleState = [&](OptionListState &state) -> bool
    {
        if (!handleOptionListEvent(state, event))
            return false;
        int activated = -1;
        if (state.consumeActivated(activated) && state.getMode() == OptionMode::choice)
            picked = state.getEntry(activated).label;
        return true;
    };

    if (event.is_mouse())
    {
        const Mouse &mouse        = getMouse(event);
        OptionListState *states[] = {&choice_state, &single_state, &multiple_state};
        for (int i = 0; i < 3; ++i)
        {
            if (states[i]->hitTestRow(mouse.x, mouse.y) >= 0)
            {
                active_list = i;
                return handleState(*states[i]);
            }
        }
        return false;
    }

    return handleState(activeState());
}

Element OptionListPage::render(int terminal_width) const
{
    // yframe (not frame): scroll vertically to the focused row without
    // shifting long wrapped labels horizontally.
    auto view = [&](const OptionListState &state, int index)
    {
        Element list = renderOptionList(state) | vscroll_indicator | yframe | size(HEIGHT, EQUAL, 7);
        if (index != active_list)
            list = list | dim;
        return list;
    };
    auto status = [&](const std::string &line, int index)
    {
        Element element = text(line);
        return index == active_list ? element | bold : element | dim;
    };

    const int content_width = std::max(54, terminal_width - 2);
    const int panel_width   = std::max(18, content_width / 3);
    const int last_width    = std::max(18, content_width - 2 * panel_width);

    return vbox({
        text("OptionListState + renderOptionList() + handleOptionListEvent()") | dim | center,
        hbox({
            window(text("choice"), view(choice_state, 0)) | size(WIDTH, EQUAL, panel_width),
            window(text("single (radio)"), view(single_state, 1)) | size(WIDTH, EQUAL, panel_width),
            window(text("multiple (checkbox)"), view(multiple_state, 2)) | size(WIDTH, EQUAL, last_width),
        }),
        separator(),
        status("choice    cursor=" + std::to_string(choice_state.getCursor()) +
                   "  picked=\"" + picked + "\"",
               0),
        status("single    cursor=" + std::to_string(single_state.getCursor()) +
                   "  checkedMask=" + maskToString(single_state.checkedMask(), single_state.size()),
               1),
        status("multiple  cursor=" + std::to_string(multiple_state.getCursor()) +
                   "  checkedMask=" + maskToString(multiple_state.checkedMask(), multiple_state.size()),
               2),
    });
}

} // namespace gallery
