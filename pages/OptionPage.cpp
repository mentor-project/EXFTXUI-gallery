#include "OptionPage.hpp"

#include "exftxui/Element/Option.hpp"
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

Element renderOptionPage()
{
    const char *state_names[] = {
        "unchecked, unfocused",
        "checked, unfocused",
        "unchecked, focused",
        "checked, focused",
    };
    const bool checked_states[] = {false, true, false, true};
    const bool focused_states[] = {false, false, true, true};

    Elements table_rows;
    table_rows.push_back(hbox({
        text("state") | bold | size(WIDTH, EQUAL, 21),
        text("choice") | bold | center | size(WIDTH, EQUAL, 18),
        text("single") | bold | center | size(WIDTH, EQUAL, 18),
        text("multiple") | bold | center | size(WIDTH, EQUAL, 18),
    }));
    table_rows.push_back(separator());
    for (int i = 0; i < 4; ++i)
    {
        table_rows.push_back(hbox({
            text(state_names[i]) | dim | size(WIDTH, EQUAL, 21),
            renderStateLessOption(OptionMode::choice, "Option label", checked_states[i], focused_states[i]) |
                size(WIDTH, EQUAL, 18),
            renderStateLessOption(OptionMode::single, "Option label", checked_states[i], focused_states[i]) |
                size(WIDTH, EQUAL, 18),
            renderStateLessOption(OptionMode::multiple, "Option label", checked_states[i], focused_states[i]) |
                size(WIDTH, EQUAL, 18),
        }));
    }

    const std::string long_label = "A long option label that wraps inside a narrow option row.";

    const auto prefix = [](OptionMode mode, bool checked, bool focused)
    {
        return std::string(getStateLessOptionPrefix(mode, checked, focused));
    };

    Element document = vbox({
        text("renderStateLessOption(mode, label, checked, focused)") | dim | center,
        vbox(std::move(table_rows)) | hcenter,
        window(text("long label inside narrow rows"),
               hbox({
                   renderStateLessOption(OptionMode::choice, long_label, false, true) | size(WIDTH, EQUAL, 37),
                   renderStateLessOption(OptionMode::multiple, long_label, true, false) | size(WIDTH, EQUAL, 37),
               })),
        window(text("getStateLessOptionPrefix(mode, checked, focused)"),
               vbox({
                   text("choice    focused=false -> \"" + prefix(OptionMode::choice, false, false) +
                        "\"   focused=true -> \"" + prefix(OptionMode::choice, false, true) + "\"") |
                       dim,
                   text("single    checked=false -> \"" + prefix(OptionMode::single, false, false) +
                        "\"   checked=true -> \"" + prefix(OptionMode::single, true, false) + "\"") |
                       dim,
                   text("multiple  checked=false -> \"" + prefix(OptionMode::multiple, false, false) +
                        "\"   checked=true -> \"" + prefix(OptionMode::multiple, true, false) + "\"") |
                       dim,
               })),
    });
    return document;
}

} // namespace gallery
