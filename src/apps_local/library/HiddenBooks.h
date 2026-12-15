#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace libraryui {

/**
 * Per-profile set of hidden book and folder paths.
 *
 * Stored in /.crosspoint/hidden-books.cfg (one normalized SD path per line;
 * folder prefixes end with '/'). ProfilePath redirects /.crosspoint/... to
 * /.crosspoint/profiles/<id>/... automatically for non-default profiles.
 */
class HiddenBookSet {
 public:
  static constexpr size_t MAX_ENTRIES = 512;
  static constexpr size_t MAX_PATH_BYTES = 512;

  static bool isFolderEntry(std::string_view entry) { return entry.size() > 1 && entry.back() == '/'; }

  static std::string normalize(std::string_view raw, bool isFolder);

  bool empty() const { return entries_.empty(); }
  size_t size() const { return entries_.size(); }
  const std::vector<std::string>& entries() const { return entries_; }

  bool contains(std::string_view path) const;
  bool containsExact(std::string_view path, bool isFolder) const;
  bool set(std::string_view path, bool hide, bool isFolder);
  bool renameExact(std::string_view oldPath, std::string_view newPath, bool isFolder = false);
  bool clear();

  void parse(const char* text);
  std::string format() const;

 private:
  std::vector<std::string> entries_;
};

#if defined(ARDUINO_ARCH_ESP32) || defined(SIMULATOR)
class HiddenBooksStore {
 public:
  static constexpr const char* kFilePath = "/.crosspoint/hidden-books.cfg";

  static HiddenBooksStore& getInstance();

  void reload();
  bool empty() const;
  size_t size() const;
  const std::vector<std::string>& entries() const;
  uint32_t revision() const { return revision_; }

  bool isHidden(std::string_view path) const;
  bool isDirectlyHidden(std::string_view path, bool isFolder = false) const;

  bool setHidden(std::string_view path, bool hide, bool isFolder = false);
  bool clearAll();
  bool renamePath(std::string_view oldPath, std::string_view newPath);
  bool removePath(std::string_view path);

 private:
  HiddenBooksStore() = default;
  void ensureLoaded() const;
  bool persist();

  mutable HiddenBookSet set_;
  mutable bool loaded_ = false;
  uint32_t revision_ = 1;
};

#define HIDDEN_BOOKS libraryui::HiddenBooksStore::getInstance()
#endif

}  // namespace libraryui
