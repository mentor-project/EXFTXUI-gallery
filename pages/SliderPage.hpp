#pragma once

#include "exftxui/State/ProgressBar.hpp"
#include "exftxui/State/Slider.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

class SliderPage
{
public:
    SliderPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render() const;

private:
    void syncFocus();
    static std::string formatValue(const exftxui::SliderState &slider);

    exftxui::SliderState volume{60.0, 0.0, 100.0, 5.0};
    exftxui::SliderState opacity{0.75, 0.0, 1.0, 0.05};
    exftxui::ProgressBarState progress{0.42};
    int focus = 0;
};

} // namespace gallery
