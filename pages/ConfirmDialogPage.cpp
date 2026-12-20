#include "ConfirmDialogPage.hpp"

#include "exftxui/Component/ConfirmDialog.hpp"
#include "exftxui/Event/ConfirmDialog.hpp"
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

ConfirmDialogPage::ConfirmDialogPage()
{
    dialog.setTitle("Delete file");
    dialog.setMessage("Delete \"report.md\"? This action cannot be undone.");
    dialog.setOptions({"Delete", "Cancel"});
}

const char *ConfirmDialogPage::resultName() const
{
    switch (dialog.getResult())
    {
    case ConfirmDialogResult::confirmed:
        return "confirmed";
    case ConfirmDialogResult::cancelled:
        return "cancelled";
    default:
        return "pending";
    }
}

bool ConfirmDialogPage::handleEvent(const Event &event)
{
    if (event == Event::Character('r'))
    {
        dialog.resetResult();
        dialog.getSelection().setSelected(0);
        return true;
    }
    return handleConfirmDialogEvent(dialog, event);
}

Element ConfirmDialogPage::render() const
{
    const ToggleState &selection = dialog.getSelection();
    const std::string focused    = selection.empty() ? "(none)" : selection.getSelectedLabel();
    return vbox({
        text("ConfirmDialogState + renderConfirmDialog() + handleConfirmDialogEvent()") | dim | center,
        separator(),
        renderConfirmDialog(dialog) | hcenter,
        filler(),
        separator(),
        hbox({
            text("focused option: ") | dim,
            text(focused) | bold,
            text("    result: ") | dim,
            text(resultName()) | bold,
        }) | hcenter,
        text("Options are horizontal, highlight-only, with no prefix. Click an option to confirm.") | dim | center,
    });
}

} // namespace gallery
