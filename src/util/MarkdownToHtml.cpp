#include "MarkdownToHtml.h"

#include <cctype>
#include <vector>

namespace markdown {
namespace {

constexpr size_t npos = std::string_view::npos;
// Emphasis nests rarely; the cap only bounds recursion on hostile input.
constexpr int MAX_INLINE_DEPTH = 4;

bool isBlank(const char c) { return c == ' ' || c == '\t'; }
bool isWordChar(const char c) {
  const auto u = static_cast<unsigned char>(c);
  return std::isalnum(u) || u >= 0x80;
}

void escapeChar(std::string& out, const char c) {
  switch (c) {
    case '&':
      out += "&amp;";
      break;
    case '<':
      out += "&lt;";
      break;
    case '>':
      out += "&gt;";
      break;
    case '"':
      out += "&quot;";
      break;
    default:
      out.push_back(c);
  }
}

void appendEscaped(std::string& out, const std::string_view text) {
  for (const char c : text) escapeChar(out, c);
}

std::string_view trim(std::string_view s) {
  while (!s.empty() && (isBlank(s.front()) || s.front() == '\r')) s.remove_prefix(1);
  while (!s.empty() && (isBlank(s.back()) || s.back() == '\r')) s.remove_suffix(1);
  return s;
}

bool startsWith(const std::string_view s, const std::string_view prefix) {
  return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

size_t runLength(const std::string_view s, const size_t at, const char c) {
  size_t n = at;
  while (n < s.size() && s[n] == c) ++n;
  return n - at;
}

// Closing emphasis delimiter of width `width` (1 = italic, 2 = bold) for an
// opener ending at `from`. Code spans and escapes are skipped so `a*b` inside
// backticks never closes anything. Returns the index where the closer starts.
size_t findEmphasisClose(const std::string_view s, const size_t from, const char marker, const size_t width) {
  for (size_t i = from; i < s.size(); ++i) {
    const char c = s[i];
    if (c == '\\') {
      ++i;
      continue;
    }
    if (c == '`') {
      const size_t run = runLength(s, i, '`');
      const size_t end = s.find(std::string(run, '`'), i + run);
      if (end == npos) return npos;
      i = end + run - 1;
      continue;
    }
    if (c != marker) continue;
    const size_t run = runLength(s, i, marker);
    const bool closes = run >= width && i > from && !isBlank(s[i - 1]) && s[i - 1] != '\n' &&
                        !(marker == '_' && i + run < s.size() && isWordChar(s[i + run])) &&
                        !(width == 1 && run == 2);  // **bold** inside *italic*: not our closer
    if (closes) return i + run - width;
    i += run - 1;
  }
  return npos;
}

// [label](target) starting at s[at] == '['. On success fills label/url and
// returns the index just past ')'.
size_t parseLink(const std::string_view s, const size_t at, std::string_view& label, std::string_view& url) {
  int depth = 0;
  size_t close = npos;
  for (size_t i = at; i < s.size(); ++i) {
    if (s[i] == '\\') {
      ++i;
    } else if (s[i] == '[') {
      ++depth;
    } else if (s[i] == ']' && --depth == 0) {
      close = i;
      break;
    }
  }
  if (close == npos || close + 1 >= s.size() || s[close + 1] != '(') return npos;
  depth = 0;
  for (size_t i = close + 1; i < s.size(); ++i) {
    if (s[i] == '(') {
      ++depth;
    } else if (s[i] == ')' && --depth == 0) {
      label = s.substr(at + 1, close - at - 1);
      url = trim(s.substr(close + 2, i - close - 2));
      const size_t space = url.find(' ');  // drop an optional "title"
      if (space != npos) url = url.substr(0, space);
      if (url.size() >= 2 && url.front() == '<' && url.back() == '>') url = url.substr(1, url.size() - 2);
      return i + 1;
    }
  }
  return npos;
}

bool isExternalUrl(const std::string_view url) {
  return startsWith(url, "http://") || startsWith(url, "https://") || startsWith(url, "mailto:");
}

void inlineTo(std::string& out, const std::string_view s, const int depth) {
  size_t i = 0;
  while (i < s.size()) {
    const char c = s[i];
    if (c == '\n') {  // hard break recorded by the block parser
      out += "<br/>";
      ++i;
      continue;
    }
    if (c == '\\' && i + 1 < s.size() && std::ispunct(static_cast<unsigned char>(s[i + 1]))) {
      escapeChar(out, s[i + 1]);
      i += 2;
      continue;
    }
    if (c == '`') {
      const size_t run = runLength(s, i, '`');
      const size_t end = s.find(std::string(run, '`'), i + run);
      if (end != npos) {
        appendEscaped(out, trim(s.substr(i + run, end - i - run)));
        i = end + run;
      } else {
        out.append(run, '`');
        i += run;
      }
      continue;
    }
    if (c == '*' || c == '_') {
      const size_t run = runLength(s, i, c);
      const size_t width = run >= 2 ? 2 : 1;
      const bool canOpen = depth < MAX_INLINE_DEPTH && i + width < s.size() && !isBlank(s[i + width]) &&
                           !(c == '_' && i > 0 && isWordChar(s[i - 1]));
      const size_t close = canOpen ? findEmphasisClose(s, i + width, c, width) : npos;
      if (close != npos) {
        out += width == 2 ? "<b>" : "<i>";
        inlineTo(out, s.substr(i + width, close - i - width), depth + 1);
        out += width == 2 ? "</b>" : "</i>";
        i = close + width;
      } else {
        out.append(run, c);
        i += run;
      }
      continue;
    }
    if (c == '~' && i + 1 < s.size() && s[i + 1] == '~') {  // strikethrough markers: keep the words
      i += 2;
      continue;
    }
    if (c == '[' || (c == '!' && i + 1 < s.size() && s[i + 1] == '[')) {
      const bool image = c == '!';
      std::string_view label, url;
      const size_t end = parseLink(s, i + (image ? 1 : 0), label, url);
      if (end != npos) {
        if (!image) {  // images cannot be shown here; drop them
          inlineTo(out, label, depth + 1);
          // The URL is the instruction on a device with no browser: keep it
          // visible unless the label already is the URL.
          if (isExternalUrl(url) && trim(label) != url) {
            out += " (";
            appendEscaped(out, url);
            out += ')';
          }
        }
        i = end;
        continue;
      }
    }
    if (c == '<') {
      const size_t end = s.find('>', i + 1);
      if (end != npos) {
        const std::string_view inner = s.substr(i + 1, end - i - 1);
        if (isExternalUrl(inner) && inner.find(' ') == npos) {  // <https://...> autolink
          appendEscaped(out, inner);
          i = end + 1;
          continue;
        }
        if (inner == "br" || inner == "br/" || inner == "br /") {
          out += "<br/>";
          i = end + 1;
          continue;
        }
      }
    }
    escapeChar(out, c);
    ++i;
  }
}

// GitHub alert marker "[!TIP]" -> its label, or empty.
std::string_view alertLabel(const std::string_view line) {
  static constexpr std::string_view kinds[][2] = {
      {"[!NOTE]", "Note"},       {"[!TIP]", "Tip"},         {"[!IMPORTANT]", "Important"},
      {"[!WARNING]", "Warning"}, {"[!CAUTION]", "Caution"},
  };
  for (const auto& kind : kinds)
    if (line == kind[0]) return kind[1];
  return {};
}

// "---", "***", "___" (spaces allowed), three or more of one marker.
bool isRule(const std::string_view line) {
  if (line.empty() || (line[0] != '-' && line[0] != '*' && line[0] != '_')) return false;
  size_t count = 0;
  for (const char c : line) {
    if (c == line[0]) {
      ++count;
    } else if (!isBlank(c)) {
      return false;
    }
  }
  return count >= 3;
}

bool isTableSeparator(const std::string_view line) {
  bool dash = false;
  for (const char c : line) {
    if (c == '-') {
      dash = true;
    } else if (c != '|' && c != ':' && !isBlank(c)) {
      return false;
    }
  }
  return dash;
}

class Converter {
 public:
  std::string run(const std::string_view md) {
    out.reserve(md.size() + md.size() / 4);
    size_t start = 0;
    while (start <= md.size()) {
      size_t end = md.find('\n', start);
      if (end == npos) end = md.size();
      std::string_view line = md.substr(start, end - start);
      if (!line.empty() && line.back() == '\r') line.remove_suffix(1);
      processLine(line);
      start = end + 1;
    }
    if (fence) out += "</pre>";
    closeAll();
    setQuote(false);
    return std::move(out);
  }

 private:
  struct List {
    bool ordered;
    bool writtenNumbers;  // <ol> without automatic numbering: items carry "N. "
    size_t indent;
  };

  std::string out;
  std::string para;  // raw inline Markdown of the open paragraph; '\n' = hard break
  bool paraHardBreak = false;
  bool lastBlank = false;
  bool fence = false;
  size_t fenceIndent = 0;  // a fence nested in a list item: strip that much from its lines
  bool quote = false;
  bool itemHasText = false;
  int tableRow = -1;  // -1: not inside a table
  std::vector<List> lists;

  void flushParagraph() {
    if (para.empty()) return;
    if (!lists.empty()) {
      if (itemHasText) out += "<br/>";
      inlineTo(out, para, 0);
      itemHasText = true;
    } else {
      out += "<p>";
      inlineTo(out, para, 0);
      out += "</p>";
    }
    para.clear();
    paraHardBreak = false;
  }

  void closeList() {
    out += lists.back().ordered ? "</li></ol>" : "</li></ul>";
    lists.pop_back();
    itemHasText = true;  // the parent item already has its text
  }

  void closeAll() {
    flushParagraph();
    while (!lists.empty()) closeList();
    tableRow = -1;
  }

  void setQuote(const bool on) {
    if (on == quote) return;
    closeAll();
    out += on ? "<blockquote>" : "</blockquote>";
    quote = on;
  }

  void openItem(const size_t indent, const bool ordered, const unsigned number, const std::string_view text) {
    flushParagraph();
    tableRow = -1;
    while (!lists.empty() && indent < lists.back().indent) closeList();
    if (!lists.empty() && indent <= lists.back().indent + 1 && lists.back().ordered == ordered) {
      out += "</li>";
    } else {
      if (!lists.empty() && indent <= lists.back().indent + 1) closeList();  // same level, other kind
      // The layout numbers <ol> items from 1. A list that starts elsewhere
      // (continued after a code block) keeps its written numbers instead.
      const bool written = ordered && number != 1;
      out += !ordered ? "<ul>" : written ? "<ol style=\"list-style-type: none\">" : "<ol>";
      lists.push_back({ordered, written, indent});
    }
    out += "<li>";
    itemHasText = false;
    if (lists.back().writtenNumbers) {
      out += std::to_string(number);
      out += ". ";
    }
    para.assign(text.data(), text.size());
  }

  void appendText(const std::string_view text, const bool hardBreak) {
    if (!para.empty()) para.push_back(paraHardBreak ? '\n' : ' ');
    para.append(text.data(), text.size());
    paraHardBreak = hardBreak;
  }

  void processLine(std::string_view line) {
    if (fence) {
      if (startsWith(trim(line), "```") || startsWith(trim(line), "~~~")) {
        out += "</pre>";
        fence = false;
      } else {
        size_t strip = 0;
        while (strip < fenceIndent && strip < line.size() && line[strip] == ' ') ++strip;
        appendEscaped(out, line.substr(strip));
        out.push_back('\n');
      }
      return;
    }

    // Blockquote prefix (nested quotes are flattened to one level).
    std::string_view content = line;
    const std::string_view lead = trim(line);
    const bool quoted = !lead.empty() && lead[0] == '>';
    if (quoted) {
      content = lead.substr(1);
      while (!content.empty() && content[0] == '>') content.remove_prefix(1);
      if (!content.empty() && content[0] == ' ') content.remove_prefix(1);
    }
    setQuote(quoted);

    const std::string_view text = trim(content);
    if (text.empty()) {
      flushParagraph();
      tableRow = -1;
      lastBlank = true;
      return;
    }

    size_t indent = 0;
    for (const char c : content) {
      if (c == ' ') {
        ++indent;
      } else if (c == '\t') {
        indent += 4;
      } else {
        break;
      }
    }

    const bool wasBlank = lastBlank;
    lastBlank = false;

    if (startsWith(text, "```") || startsWith(text, "~~~")) {
      closeAll();
      out += "<pre>";
      fence = true;
      fenceIndent = indent;
      return;
    }

    // Setext heading: a "===" or "---" line under paragraph text.
    const bool setext1 = text.find_first_not_of('=') == npos, setext2 = text.find_first_not_of('-') == npos;
    if (!para.empty() && lists.empty() && (setext1 || setext2)) {
      const std::string title = std::move(para);
      para.clear();
      paraHardBreak = false;
      emitHeading(setext1 ? 1 : 2, title);
      return;
    }

    if (text[0] == '#') {
      const size_t level = runLength(text, 0, '#');
      if (level <= 6 && (level == text.size() || isBlank(text[level]))) {
        std::string_view title = trim(text.substr(level));
        while (!title.empty() && title.back() == '#') title.remove_suffix(1);
        closeAll();
        emitHeading(level, trim(title));
        return;
      }
    }

    if (isRule(text)) {
      closeAll();
      out += "<hr/>";
      return;
    }

    const std::string_view alert = quoted ? alertLabel(text) : std::string_view{};
    if (!alert.empty()) {
      flushParagraph();
      out += "<p><b>";
      out += alert;
      out += "</b></p>";
      return;
    }

    if (text[0] == '|') {
      emitTableRow(text);
      return;
    }
    tableRow = -1;

    // List items: "- x", "* x", "+ x", "1. x", "1) x".
    if ((text[0] == '-' || text[0] == '*' || text[0] == '+') && text.size() > 1 && isBlank(text[1])) {
      openItem(indent, false, 0, trim(text.substr(2)));
      return;
    }
    size_t digits = 0;
    while (digits < text.size() && digits < 9 && std::isdigit(static_cast<unsigned char>(text[digits]))) ++digits;
    if (digits > 0 && digits + 1 < text.size() && (text[digits] == '.' || text[digits] == ')') &&
        isBlank(text[digits + 1])) {
      const unsigned number = static_cast<unsigned>(std::stoul(std::string(text.substr(0, digits))));
      openItem(indent, true, number, trim(text.substr(digits + 2)));
      return;
    }

    // Plain text. After a blank line, only indented text continues a list item.
    if (!lists.empty() && wasBlank) {
      if (indent < lists.back().indent + 2) {
        closeAll();
      } else {
        flushParagraph();
      }
    }
    std::string_view body = text;
    bool hardBreak = content.size() >= 2 && content.substr(content.size() - 2) == "  ";
    if (!body.empty() && body.back() == '\\') {
      body.remove_suffix(1);
      hardBreak = true;
    }
    appendText(body, hardBreak);
  }

  void emitHeading(const size_t level, const std::string_view title) {
    flushParagraph();
    const char tag = static_cast<char>('0' + (level > 4 ? 4 : level));
    out += "<h";
    out.push_back(tag);
    out += '>';
    inlineTo(out, title, 0);
    out += "</h";
    out.push_back(tag);
    out += '>';
  }

  // Tables would need the file-backed table layout; a narrow screen reads
  // rows better as lines anyway: "cell · cell · cell", header row in bold.
  void emitTableRow(const std::string_view text) {
    if (tableRow < 0) {
      closeAll();
      tableRow = 0;
    }
    if (isTableSeparator(text)) return;
    std::string_view row = text.substr(1);
    if (!row.empty() && row.back() == '|') row.remove_suffix(1);
    out += tableRow == 0 ? "<p><b>" : "<p>";
    bool first = true;
    size_t start = 0;
    for (size_t i = 0; i <= row.size(); ++i) {
      if (i < row.size() && row[i] == '\\') {
        ++i;
        continue;
      }
      if (i < row.size() && row[i] != '|') continue;
      const std::string_view cell = trim(row.substr(start, i - start));
      start = i + 1;
      if (cell.empty()) continue;
      if (!first) out += " \xC2\xB7 ";
      inlineTo(out, cell, 0);
      first = false;
    }
    out += tableRow == 0 ? "</b></p>" : "</p>";
    ++tableRow;
  }
};

}  // namespace

std::string toHtml(const std::string_view markdown) { return Converter().run(markdown); }

}  // namespace markdown
