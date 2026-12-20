#pragma once

#include "exftxui/State/ConfirmDialog.hpp"
#include <ftxui/component/event.hpp>
#include <ftxui/dom/elements.hpp>

namespace gallery
{

class ConfirmDialogPage
{
public:
    ConfirmDialogPage();
    bool handleEvent(const ftxui::Event &event);
    ftxui::Element render() const;

private:
    const char *resultName() const;

    exftxui::ConfirmDialogState dialog;
};

} // namespace gallery
