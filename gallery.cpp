#include "exftxui/Helper/Mouse.hpp"
#include "pages/ConfirmDialogPage.hpp"
#include "pages/ControlsPage.hpp"
#include "pages/DropdownPage.hpp"
#include "pages/InputPage.hpp"
#include "pages/OptionListPage.hpp"
#include "pages/OptionPage.hpp"
#include "pages/SliderPage.hpp"
#include "pages/WrappedTextPage.hpp"

#include <array>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace
{

constexpr int kPageCount = 8;

using namespace ftxui;
using namespace exftxui;

} // namespace

int main()
{
    int page = 0;
    gallery::OptionListPage option_list_page;
    gallery::ConfirmDialogPage dialog_page;
    gallery::ControlsPage controls_page;
    gallery::InputPage input_page;
    gallery::SliderPage slider_page;
    gallery::DropdownPage dropdown_page;

    std::array<Box, kPageCount> tab_boxes;
    for (auto &box : tab_boxes)
        box = Box{1, 0, 1, 0};

    auto screen = App::Fullscreen();

    auto tab = [&](int index, const char *label)
    {
        Element chip = text(std::string(label) + " ");
        if (page == index)
            chip = chip | bold | inverted;
        else
            chip = chip | dim;
        return chip | reflect(tab_boxes[static_cast<std::size_t>(index)]);
    };

    const char *footers[kPageCount] = {
        "1-8/Tab: page (or click tabs) | q/Esc: quit | resize to re-wrap",
        "1-8/Tab: page (or click tabs) | q/Esc: quit | Option element states",
        "j/k move | Space/Enter | h/l list | click rows | 1-8/Tab | q/Esc quit",
        "←→/hl: move | Enter/Space/click: confirm | Esc: cancel | r: reset | q: quit",
        "↑↓ jk: focus | ←→ hl: change | Enter/Space/click: activate | q/Esc: quit",
        "type | click: cursor | ←→ Home/End Del | Ctrl+W/U/A/E | Tab: page | Esc: quit",
        "↑↓ jk: slider | ←→ hl: adjust | click/drag | PgUp/PgDn | p/r: bar | q: quit",
        "↑↓ jk: focus | Enter/Space/click: open/select | ←→: cycle | Esc: close/quit",
    };

    auto renderer = Renderer([&]
                             {
                                 Element body;
                                 switch (page)
                                 {
                                 case 0:
                                     body = gallery::renderWrappedTextPage(screen.dimx());
                                     break;
                                 case 1:
                                     body = gallery::renderOptionPage();
                                     break;
                                 case 2:
                                     body = option_list_page.render(screen.dimx());
                                     break;
                                 case 3:
                                     body = dialog_page.render();
                                     break;
                                 case 4:
                                     body = controls_page.render();
                                     break;
                                 case 5:
                                     body = input_page.render();
                                     break;
                                 case 6:
                                     body = slider_page.render();
                                     break;
                                 default:
                                     body = dropdown_page.render();
                                     break;
                                 }

                                 return vbox({
                                            hbox({
                                                text(" exftxui ") | bold,
                                                separator(),
                                                tab(0, "1 Wrap"),
                                                tab(1, "2 Opt"),
                                                tab(2, "3 List"),
                                                tab(3, "4 Dialog"),
                                                tab(4, "5 Form"),
                                                tab(5, "6 Input"),
                                                tab(6, "7 Slider"),
                                                tab(7, "8 Drop"),
                                                filler(),
                                            }),
                                            separator(),
                                            body | flex,
                                            text(footers[page]) | dim | center,
                                        }) |
                                        border;
                             });

    auto component = CatchEvent(renderer, [&](Event event)
                                {
                                    if (event == Event::CtrlC)
                                    {
                                        screen.Exit();
                                        return true;
                                    }

                                    // Clicking a header tab switches pages.
                                    if (isLeftMousePress(event))
                                    {
                                        const Mouse &mouse = getMouse(event);
                                        for (int i = 0; i < kPageCount; ++i)
                                        {
                                            if (tab_boxes[static_cast<std::size_t>(i)].Contain(mouse.x, mouse.y))
                                            {
                                                page = i;
                                                return true;
                                            }
                                        }
                                    }

                                    // Let the current page consume its keys and mouse
                                    // clicks first (e.g. typing into the input, canceling
                                    // the dialog, closing an open dropdown).
                                    bool handled = false;
                                    switch (page)
                                    {
                                    case 2:
                                        handled = option_list_page.handleEvent(event);
                                        break;
                                    case 3:
                                        handled = dialog_page.handleEvent(event);
                                        break;
                                    case 4:
                                        handled = controls_page.handleEvent(event);
                                        break;
                                    case 5:
                                        handled = input_page.handleEvent(event);
                                        break;
                                    case 6:
                                        handled = slider_page.handleEvent(event);
                                        break;
                                    case 7:
                                        handled = dropdown_page.handleEvent(event);
                                        break;
                                    default:
                                        break;
                                    }
                                    if (handled)
                                        return true;

                                    if (event == Event::Tab)
                                    {
                                        page = (page + 1) % kPageCount;
                                        return true;
                                    }
                                    if (event == Event::TabReverse)
                                    {
                                        page = (page + kPageCount - 1) % kPageCount;
                                        return true;
                                    }
                                    if (event == Event::Character('q') || event == Event::Escape)
                                    {
                                        screen.Exit();
                                        return true;
                                    }
                                    if (event.is_character())
                                    {
                                        const std::string ch = event.character();
                                        if (ch.size() == 1 && ch[0] >= '1' && ch[0] <= '0' + kPageCount)
                                        {
                                            page = ch[0] - '1';
                                            return true;
                                        }
                                    }
                                    return false;
                                });

    screen.Loop(component);
}
