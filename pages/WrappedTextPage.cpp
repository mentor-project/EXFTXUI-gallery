#include "WrappedTextPage.hpp"

#include "exftxui/Element/WrappedText.hpp"
#include <algorithm>
#include <ftxui/dom/elements.hpp>
#include <string>

namespace gallery
{

using namespace ftxui;
using namespace exftxui;

Element renderWrappedTextPage(int terminal_width)
{
    const std::string mixed_text = "中文可以任意断行，English words stay together and break at spaces. "
                                   "调整宽度自动重排。";

    const std::string punctuation_text = "（括号）“引号”，句号。问号？感叹号！这些标点不应出现在行首，"
                                         "左括号不应留在行尾。";

    const std::string long_word_text = "Supercalifragilisticexpialidocious_pneumonoultramicroscopicsilicovolcanoconiosis";

    const int content_width = std::max(27, terminal_width - 2);
    const int left_width    = std::max(12, (content_width - 1) / 2);
    const int right_width   = std::max(12, content_width - 1 - left_width);

    auto make_samples = [&](bool use_paragraph)
    {
        auto body = [&](const std::string &sample) -> Element
        {
            if (use_paragraph)
                return paragraph(sample);
            return wrappedtext(sample);
        };
        return vbox({
            text("Mixed CJK / Latin") | bold,
            body(mixed_text),
            separator(),
            text("Punctuation") | bold,
            body(punctuation_text),
            separator(),
            text("Long Latin word") | bold,
            body(long_word_text),
        });
    };

    const Element left  = window(text("exftxui::wrappedtext"), make_samples(false)) |
                          size(WIDTH, EQUAL, left_width);
    const Element right = window(text("ftxui::paragraph"), make_samples(true)) |
                          size(WIDTH, EQUAL, right_width);

    return hbox({left, separator(), right});
}

} // namespace gallery
