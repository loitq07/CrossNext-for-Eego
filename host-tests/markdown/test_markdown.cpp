// Host tests for markdown::toHtml, the converter behind the styled plugin
// README viewer. Each case pins the exact fragment so a regression reads at a
// glance; the viewer's XHTML normalizer needs every tag balanced.

#include <cstdio>
#include <string>

#include "../../src/util/MarkdownToHtml.h"

namespace {

int checksRun = 0;
int checksFailed = 0;

void expect(const char* markdown, const char* html, const int line) {
  ++checksRun;
  const std::string got = markdown::toHtml(markdown);
  if (got != html) {
    ++checksFailed;
    std::printf("FAIL line %d\n  input:    %s\n  expected: %s\n  got:      %s\n", line, markdown, html, got.c_str());
  }
}

#define EXPECT(md, html) expect(md, html, __LINE__)

}  // namespace

int main() {
  // Blocks
  EXPECT("", "");
  EXPECT("Hello\nworld", "<p>Hello world</p>");
  EXPECT("One\n\nTwo", "<p>One</p><p>Two</p>");
  EXPECT("Line one  \nLine two", "<p>Line one<br/>Line two</p>");
  EXPECT("Line one\\\nLine two", "<p>Line one<br/>Line two</p>");
  EXPECT("# Title", "<h1>Title</h1>");
  EXPECT("### Cách 2: Chép thủ công", "<h3>Cách 2: Chép thủ công</h3>");
  EXPECT("###### Deep ##", "<h4>Deep</h4>");
  EXPECT("#hashtag", "<p>#hashtag</p>");
  EXPECT("Title\n=====", "<h1>Title</h1>");
  EXPECT("Sub\n---", "<h2>Sub</h2>");
  EXPECT("A\n\n---\n\nB", "<p>A</p><hr/><p>B</p>");
  EXPECT("```\nint a = 1 < 2;\n```", "<pre>int a = 1 &lt; 2;\n</pre>");
  EXPECT("```js\nx\n", "<pre>x\n\n</pre>");  // unterminated fence still closes
  EXPECT("1. a\n   ```\n   code\n     more\n   ```\n2. b",
         "<ol><li>a</li></ol><pre>code\n  more\n</pre><ol style=\"list-style-type: none\"><li>2. b</li></ol>");

  // Lists
  EXPECT("- a\n- b", "<ul><li>a</li><li>b</li></ul>");
  EXPECT("* a\n+ b", "<ul><li>a</li><li>b</li></ul>");
  EXPECT("1. a\n2. b", "<ol><li>a</li><li>b</li></ol>");
  EXPECT("3. c\n4. d", "<ol style=\"list-style-type: none\"><li>3. c</li><li>4. d</li></ol>");
  EXPECT("- a\n  - b\n- c", "<ul><li>a<ul><li>b</li></ul></li><li>c</li></ul>");
  EXPECT("1. a\n   - b\n2. c", "<ol><li>a<ul><li>b</li></ul></li><li>c</li></ol>");
  EXPECT("- a\n  more", "<ul><li>a more</li></ul>");
  EXPECT("- a\n\n- b", "<ul><li>a</li><li>b</li></ul>");
  EXPECT("- a\n\n  more", "<ul><li>a<br/>more</li></ul>");
  EXPECT("- a\n\nAfter", "<ul><li>a</li></ul><p>After</p>");
  EXPECT("- a\n1. b", "<ul><li>a</li></ul><ol><li>b</li></ol>");
  EXPECT("Text\n- a", "<p>Text</p><ul><li>a</li></ul>");
  EXPECT("-not a list", "<p>-not a list</p>");

  // Quotes and GitHub alerts
  EXPECT("> quoted\n> text", "<blockquote><p>quoted text</p></blockquote>");
  EXPECT("> [!TIP]\n> Use **A**.", "<blockquote><p><b>Tip</b></p><p>Use <b>A</b>.</p></blockquote>");
  EXPECT("> q\n\nafter", "<blockquote><p>q</p></blockquote><p>after</p>");

  // Tables become one line per row
  EXPECT("| Key | Value |\n|---|:---:|\n| a | `b` |", "<p><b>Key · Value</b></p><p>a · b</p>");

  // Inline
  EXPECT("**Plugin → Plugin Hub**.", "<p><b>Plugin → Plugin Hub</b>.</p>");
  EXPECT("*(khuyên dùng)*", "<p><i>(khuyên dùng)</i></p>");
  EXPECT("__bold__ and _it_", "<p><b>bold</b> and <i>it</i></p>");
  EXPECT("refresh_token and client_id", "<p>refresh_token and client_id</p>");
  EXPECT("**a *b* c**", "<p><b>a <i>b</i> c</b></p>");
  EXPECT("*a **b** c*", "<p><i>a <b>b</b> c</i></p>");
  EXPECT("2 * 3 * 4", "<p>2 * 3 * 4</p>");
  EXPECT("**unclosed", "<p>**unclosed</p>");
  EXPECT("`/plugins/dropbox/`", "<p>/plugins/dropbox/</p>");
  EXPECT("`a**b**`", "<p>a**b**</p>");
  EXPECT("``a ` b``", "<p>a ` b</p>");
  EXPECT("`/Apps/<Tên_App>`", "<p>/Apps/&lt;Tên_App&gt;</p>");
  EXPECT("a < b & c", "<p>a &lt; b &amp; c</p>");
  EXPECT("\\*literal\\*", "<p>*literal*</p>");
  EXPECT("~~gone~~ kept", "<p>gone kept</p>");
  EXPECT("[Dropbox App Console](https://www.dropbox.com/developers/apps)",
         "<p>Dropbox App Console (https://www.dropbox.com/developers/apps)</p>");
  EXPECT("[https://x.io](https://x.io)", "<p>https://x.io</p>");
  EXPECT("[local](#setup)", "<p>local</p>");
  EXPECT("[**bold** link](https://a.b \"t\")", "<p><b>bold</b> link (https://a.b)</p>");
  EXPECT("![logo](icon.png) Dropbox", "<p> Dropbox</p>");
  EXPECT("<https://crosspoint.local>", "<p>https://crosspoint.local</p>");
  EXPECT("a<br>b", "<p>a<br/>b</p>");
  EXPECT("[not a link]", "<p>[not a link]</p>");
  EXPECT("Windows\r\nline", "<p>Windows line</p>");

  std::printf("%d/%d markdown checks passed\n", checksRun - checksFailed, checksRun);
  return checksFailed == 0 ? 0 : 1;
}
