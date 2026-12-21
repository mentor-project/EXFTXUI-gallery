#include "SliderPage.hpp"

#include "exftxui/Component/ProgressBar.hpp"
#include "exftxui/Component/Slider.hpp"
#include "exftxui/Event/Slider.hpp"
#include "exftxui/Helper/Mouse.hpp"
#include <cstdio>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

SliderPage::SliderPage()
{
    syncFocus();
}

void SliderPage::syncFocus()
{
    volume.setFocused(focus == 0);
    opacity.setFocused(focus == 1);
}

bool SliderPage::handleEvent(const Event &event)
{
    if (event.is_mouse())
    {
        if (handleSliderEvent(volume, event))
        {
            focus = 0;
            syncFocus();
            return true;
        }
        if (handleSliderEvent(opacity, event))
        {
            focus = 1;
            syncFocus();
            return true;
        }
        return false;
    }

    if (event == Event::ArrowUp || event == Event::Character('k') ||
        event == Event::ArrowDown || event == Event::Character('j'))
    {
        focus = (focus + 1) % 2;
        syncFocus();
        return true;
    }
    if (event == Event::Character('p'))
    {
        progress.advance(0.05);
        return true;
    }
    if (event == Event::Character('r'))
    {
        progress.reset();
        return true;
    }
    if (event == Event::Character('c'))
    {
        progress.complete();
        return true;
    }
    return handleSliderEvent(focus == 0 ? volume : opacity, event);
}

std::string SliderPage::formatValue(const SliderState &slider)
{
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%.2f / %.2f", slider.getValue(), slider.getMax());
    return buffer;
}

Element SliderPage::render() const
{
    Element volume_view = renderSlider(volume);
    if (focus != 0)
        volume_view = volume_view | dim;
    Element opacity_view = renderSlider(opacity);
    if (focus != 1)
        opacity_view = opacity_view | dim;

    return vbox({
        text("SliderState / renderSlider() / handleSliderEvent()  &  ProgressBarState") | dim | center,
        separator(),
        window(text("Slider: Volume (click / drag)"),
               hbox({
                   volume_view | flex,
                   text("  " + formatValue(volume)) | dim,
               })),
        window(text("Slider: Opacity (click / drag)"),
               hbox({
                   opacity_view | flex,
                   text("  " + formatValue(opacity)) | dim,
               })),
        window(text("ProgressBar: download"),
               hbox({
                   renderProgressBar(progress) | flex,
               })),
        filler(),
        hbox({
            text("focus: ") | dim,
            text(focus == 0 ? "Volume" : "Opacity") | bold,
            text("  |  p: +5%  r: reset  c: complete") | dim,
        }) | hcenter,
    });
}

} // namespace gallery
