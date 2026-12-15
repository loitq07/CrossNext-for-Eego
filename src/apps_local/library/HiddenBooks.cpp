#include "HiddenBooks.h"

#include <algorithm>

#if defined(ARDUINO_ARCH_ESP32) || defined(SIMULATOR)
#include <HalStorage.h>
#include <Logging.h>
#endif

namespace libraryui {
namespace {

std::string_view trimAscii(std::string_view s) {
  while (!s.empty() && (s.front() == ' ' || s.front() == '\t' || s.front() == '\r' || s.front() == '\n')) {
    s.remove_prefix(1);
  }
  while (!s.empty() && (s.back() == ' ' || s.back() == '\t' || s.back() == '\r' || s.back() == '\n')) {
    s.remove_suffix(1);
  }
  return s;
}

}  // namespace

std::string HiddenBookSet::normalize(std::string_view raw, const bool isFolder) {
  raw = trimAscii(raw);
  if (raw.empty() || raw.front() != '/') return {};
  while (raw.size() > 1 && raw[1] == '/') raw.remove_prefix(1);
  while (raw.size() > 1 && raw.back() == '/') raw.remove_suffix(1);
  if (raw == "/") return {};

  std::string out(raw);
  if (isFolder) out.push_back('/');
  if (out.size() > MAX_PATH_BYTES) return {};
  return out;
}

bool HiddenBookSet::contains(std::string_view path) const {
  if (entries_.empty()) return false;
  const std::string norm = normalize(path, false);
  if (norm.empty()) return false;

  for (const std::string& entry : entries_) {
    if (isFolderEntry(entry)) {
      const std::string_view dirNoSlash(entry.data(), entry.size() - 1);
      if (norm == dirNoSlash || norm.rfind(entry, 0) == 0) return true;
    } else if (norm == entry) {
      return true;
    }
  }
  return false;
}

bool HiddenBookSet::containsExact(std::string_view path, const bool isFolder) const {
  const std::string norm = normalize(path, isFolder);
  if (norm.empty()) return false;
  return std::find(entries_.begin(), entries_.end(), norm) != entries_.end();
}

bool HiddenBookSet::set(std::string_view path, const bool hide, const bool isFolder) {
  const std::string norm = normalize(path, isFolder);
  if (norm.empty()) return false;

  auto it = std::find(entries_.begin(), entries_.end(), norm);
  if (hide) {
    if (it != entries_.end() || entries_.size() >= MAX_ENTRIES) return false;
    entries_.push_back(norm);
    return true;
  }
  if (it == entries_.end()) return false;
  entries_.erase(it);
  return true;
}

bool HiddenBookSet::renameExact(std::string_view oldPath, std::string_view newPath, const bool isFolder) {
  const std::string oldNorm = normalize(oldPath, isFolder);
  const std::string newNorm = normalize(newPath, isFolder);
  if (oldNorm.empty() || newNorm.empty() || oldNorm == newNorm) return false;

  auto it = std::find(entries_.begin(), entries_.end(), oldNorm);
  if (it == entries_.end()) return false;

  if (std::find(entries_.begin(), entries_.end(), newNorm) != entries_.end()) {
    entries_.erase(it);
  } else {
    *it = newNorm;
  }
  return true;
}

bool HiddenBookSet::clear() {
  if (entries_.empty()) return false;
  entries_.clear();
  return true;
}

void HiddenBookSet::parse(const char* text) {
  entries_.clear();
  if (!text) return;

  const char* cursor = text;
  while (*cursor != '\0' && entries_.size() < MAX_ENTRIES) {
    const char* end = cursor;
    while (*end != '\0' && *end != '\n') ++end;
    const std::string_view line = trimAscii(std::string_view(cursor, static_cast<size_t>(end - cursor)));
    if (!line.empty() && line.size() <= MAX_PATH_BYTES) {
      const bool isFolder = line.back() == '/';
      set(line, true, isFolder);
    }
    if (*end == '\0') break;
    cursor = end + 1;
  }
}

std::string HiddenBookSet::format() const {
  std::string out;
  for (const std::string& entry : entries_) {
    out += entry;
    out += '\n';
  }
  return out;
}

#if defined(ARDUINO_ARCH_ESP32) || defined(SIMULATOR)
HiddenBooksStore& HiddenBooksStore::getInstance() {
  static HiddenBooksStore instance;
  return instance;
}

void HiddenBooksStore::ensureLoaded() const {
  if (loaded_) return;
  loaded_ = true;
  set_ = HiddenBookSet{};
  if (!Storage.ready() || !Storage.exists(kFilePath)) return;
  const String content = Storage.readFile(kFilePath);
  set_.parse(content.c_str());
}

void HiddenBooksStore::reload() {
  loaded_ = false;
  ensureLoaded();
  ++revision_;
}

bool HiddenBooksStore::persist() {
  if (!Storage.ready()) return false;
  Storage.ensureDirectoryExists("/.crosspoint");
  if (!Storage.writeFile(kFilePath, String(set_.format().c_str()))) {
    LOG_ERR("HIDDEN", "Failed to write %s", kFilePath);
    return false;
  }
  ++revision_;
  return true;
}

bool HiddenBooksStore::empty() const {
  ensureLoaded();
  return set_.empty();
}

size_t HiddenBooksStore::size() const {
  ensureLoaded();
  return set_.size();
}

const std::vector<std::string>& HiddenBooksStore::entries() const {
  ensureLoaded();
  return set_.entries();
}

bool HiddenBooksStore::isHidden(std::string_view path) const {
  ensureLoaded();
  return set_.contains(path);
}

bool HiddenBooksStore::isDirectlyHidden(std::string_view path, const bool isFolder) const {
  ensureLoaded();
  return set_.containsExact(path, isFolder);
}

bool HiddenBooksStore::setHidden(std::string_view path, const bool hide, const bool isFolder) {
  ensureLoaded();
  const HiddenBookSet previous = set_;
  if (!set_.set(path, hide, isFolder)) return false;
  if (!persist()) {
    set_ = previous;
    return false;
  }
  return true;
}

bool HiddenBooksStore::clearAll() {
  ensureLoaded();
  const HiddenBookSet previous = set_;
  if (!set_.clear()) return false;
  if (!persist()) {
    set_ = previous;
    return false;
  }
  return true;
}

bool HiddenBooksStore::renamePath(std::string_view oldPath, std::string_view newPath) {
  ensureLoaded();
  const HiddenBookSet previous = set_;
  const bool changed = set_.renameExact(oldPath, newPath, false) || set_.renameExact(oldPath, newPath, true);
  if (!changed) return false;
  if (!persist()) {
    set_ = previous;
    return false;
  }
  return true;
}

bool HiddenBooksStore::removePath(std::string_view path) {
  ensureLoaded();
  const HiddenBookSet previous = set_;
  const bool changed = set_.set(path, false, false) || set_.set(path, false, true);
  if (!changed) return false;
  if (!persist()) {
    set_ = previous;
    return false;
  }
  return true;
}
#endif

}  // namespace libraryui
