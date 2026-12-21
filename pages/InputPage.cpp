#include "InputPage.hpp"

#include "exftxui/Component/Input.hpp"
#include "exftxui/Element/WrappedText.hpp"
#include "exftxui/Event/Input.hpp"
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

InputPage::InputPage()
{
    input.setPlaceholder("Type here...");
    input.focus();

    sample_focused.setContent("中文 mixed text");
    sample_focused.setPlaceholder("placeholder");
    sample_focused.setFocused(true);
    sample_focused.setCursor(7);

    sample_placeholder.setPlaceholder("Placeholder...");
    sample_placeholder.setFocused(true);

    sample_unfocused.setContent("Unfocused input");
    sample_unfocused.setPlaceholder("placeholder");
    sample_unfocused.setFocused(false);
}

bool InputPage::handleEvent(const Event &event)
{
    return handleInputEvent(input, event);
}

Element InputPage::render() const
{
    const std::string_view content = input.getContent().empty() ? "(empty)" : input.getContent();
    return vbox({
        text("InputState + renderInput() + handleInputEvent()") | dim | center,
        separator(),
        text("Interactive input (click to place cursor)") | bold,
        renderInput(input) | border,
        wrappedtext("content: \"" + std::string{content} + "\"  bytes=" + std::to_string(input.size()) +
                    "  cursor=" + std::to_string(input.getCursor())) |
            dim,
        separator(),
        text("State previews") | bold,
        hbox({
            window(text("focused + cursor"), renderInput(sample_focused)) | size(WIDTH, EQUAL, 24),
            window(text("empty + placeholder"), renderInput(sample_placeholder)) | size(WIDTH, EQUAL, 24),
            window(text("unfocused"), renderInput(sample_unfocused)) | size(WIDTH, EQUAL, 24),
        }),
        filler(),
    });
}

} // namespace gallery
