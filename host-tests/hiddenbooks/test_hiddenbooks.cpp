#include <cstdio>
#include <cstring>
#include <string>

#include "HiddenBooks.h"
#include "ProfilePath.h"

namespace {

int checks = 0;
int failures = 0;

void check(const bool ok, const std::string& msg) {
  ++checks;
  if (!ok) {
    ++failures;
    std::printf("FAIL: %s\n", msg.c_str());
  }
}

std::string resolvePath(const char* path) {
  char buf[512];
  if (profilepath::resolve(path, buf, sizeof(buf))) return buf;
  return path;
}

}  // namespace

int main() {
  using libraryui::HiddenBookSet;

  // 1. Per-profile isolation via ProfilePath.
  profilepath::setActiveProfile("default");
  check(resolvePath("/.crosspoint/hidden-books.cfg") == "/.crosspoint/hidden-books.cfg",
        "default profile stores hidden-books.cfg at root");
  profilepath::setActiveProfile("p2");
  check(resolvePath("/.crosspoint/hidden-books.cfg") == "/.crosspoint/profiles/p2/hidden-books.cfg",
        "secondary profile isolates hidden-books.cfg");
  check(resolvePath("/.crosspoint/shelf-hidden.cfg") == "/.crosspoint/profiles/p2/shelf-hidden.cfg",
        "secondary profile isolates shelf-hidden.cfg");
  profilepath::setActiveProfile("default");

  // 2. Empty / malformed input fails open.
  HiddenBookSet empty;
  empty.parse(nullptr);
  check(empty.empty(), "nullptr leaves set empty");
  empty.parse("\n  \r\nnot-a-path\n/\n///\n");
  check(empty.empty(), "invalid/root paths are ignored");
  check(!empty.contains("/Books/Novel.epub"), "empty set hides nothing");

  // 3. Individual books.
  HiddenBookSet books;
  check(books.set("/Books/Novel.epub", true, false), "hide book returns true");
  check(!books.set("/Books/Novel.epub", true, false), "hiding same book twice returns false");
  check(books.contains("/Books/Novel.epub"), "hidden book is matched");
  check(books.contains("//Books/Novel.epub"), "duplicate leading slash still matched");
  check(!books.contains("/Books/Novel2.epub"), "other book is not matched");
  check(books.set("/Books/Novel.epub", false, false), "unhide book returns true");
  check(!books.contains("/Books/Novel.epub"), "unhidden book is no longer matched");

  // 4. Folder prefixes.
  HiddenBookSet folders;
  check(folders.set("/Books/Manga", true, true), "hide folder adds trailing slash");
  check(folders.containsExact("/Books/Manga/", true), "exact folder match works");
  check(!folders.containsExact("/Books/Manga", false), "folder entry is distinct from file entry");
  check(folders.contains("/Books/Manga"), "folder itself is hidden");
  check(folders.contains("/Books/Manga/Vol 1.xtc"), "direct child book is hidden");
  check(folders.contains("/Books/Manga/Sub/Ch 2.epub"), "nested child book is hidden");
  check(!folders.contains("/Books/Manga2/Vol 1.xtc"), "sibling prefix does not falsely match");

  // 5. Parse/format round trip & rename.
  const char* raw = "  /Books/Secret.epub \r\n/Books/Manga/\n/Books/Secret.epub\n";
  HiddenBookSet parsed;
  parsed.parse(raw);
  check(parsed.size() == 2, "duplicate lines deduplicated");
  check(parsed.contains("/Books/Secret.epub"), "parsed file entry");
  check(parsed.contains("/Books/Manga/Ch1.epub"), "parsed folder entry");
  check(parsed.renameExact("/Books/Secret.epub", "/Books/Renamed.epub", false), "rename updates entry");
  check(!parsed.contains("/Books/Secret.epub"), "old path no longer hidden");
  check(parsed.contains("/Books/Renamed.epub"), "new path stays hidden");

  HiddenBookSet roundTrip;
  roundTrip.parse(parsed.format().c_str());
  check(roundTrip.size() == 2, "round trip preserves count");
  check(roundTrip.contains("/Books/Renamed.epub"), "round trip preserves renamed book");
  check(roundTrip.contains("/Books/Manga/Ch1.epub"), "round trip preserves folder");

  check(roundTrip.clear(), "clear returns true when non-empty");
  check(!roundTrip.clear(), "clear returns false when already empty");
  check(roundTrip.empty(), "set is empty after clear");

  std::printf("hiddenbooks: %d checks, %d failed\n", checks, failures);
  return failures ? 1 : 0;
}
