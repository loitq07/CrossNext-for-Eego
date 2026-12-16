#pragma once

#include <string>
#include <string_view>

// Converts a README-style Markdown document into an HTML fragment that the
// styled text viewer (DictionaryDefinitionActivity, via DictHtmlPages) lays
// out with headings, bold/italic, lists and quotes instead of showing the raw
// `**`, `###` and `- ` markers.
//
// Covers what plugin READMEs actually use: ATX headings, paragraphs, hard
// breaks, bullet/numbered lists (nested by indent), blockquotes and GitHub
// alerts (> [!TIP]), fenced code, rules, pipe tables (as one line per row),
// **bold**, *italic*, `code`, [links](url) and <autolinks>. Anything else is
// passed through as escaped text, so the output is always well-formed for the
// viewer's XHTML normalizer. Freestanding C++17: host-tests/markdown builds it.
namespace markdown {
std::string toHtml(std::string_view markdown);
}  // namespace markdown
