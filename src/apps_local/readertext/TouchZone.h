#pragma once

#include <I18n.h>

#include <algorithm>
#include <cstdint>

namespace touchzone {

inline constexpr int kCols = 3;
inline constexpr int kRows = 3;
inline constexpr int kZoneCount = kCols * kRows;

enum class Action : uint8_t {
  NoAction = 0,
  NextPage = 1,
  PrevPage = 2,
  ReaderMenu = 3,
  Bookmark = 4,
  Contents = 5,
  QuickSettings = 6,
  ForceRefresh = 7,
  Dictionary = 8,
  CreateClipping = 9,
  NextChapter = 10,
  PrevChapter = 11,
  Home = 12,
  Count
};

enum class Preset : uint8_t {
  Default = 0,
  TapAnywhere = 1,
  OneHandLeft = 2,
  OneHandRight = 3,
  TopBottom = 4,
  ClearAll = 5,
  Count
};

inline constexpr StrId ACTION_LABELS[] = {
    StrId::STR_TOUCH_ZONE_NO_ACTION,
    StrId::STR_NEXT_PAGE,
    StrId::STR_PREV_PAGE,
    StrId::STR_SETTINGS_TITLE,
    StrId::STR_BOOKMARK_OPTION,
    StrId::STR_SELECT_CHAPTER,
    StrId::STR_QUICK_SETTINGS,
    StrId::STR_FORCE_REFRESH,
    StrId::STR_DICTIONARY,
    StrId::STR_SAVE_CLIPPING,
    StrId::STR_TOUCH_ZONE_NEXT_CHAPTER,
    StrId::STR_TOUCH_ZONE_PREV_CHAPTER,
    StrId::STR_HOME_SHORTCUT,
};
static_assert(sizeof(ACTION_LABELS) / sizeof(ACTION_LABELS[0]) == static_cast<size_t>(Action::Count));

inline constexpr StrId PRESET_LABELS[] = {
    StrId::STR_TOUCH_ZONE_PRESET_DEFAULT,
    StrId::STR_TOUCH_ZONE_PRESET_TAP_ANYWHERE,
    StrId::STR_TOUCH_ZONE_PRESET_LEFT,
    StrId::STR_TOUCH_ZONE_PRESET_RIGHT,
    StrId::STR_TOUCH_ZONE_PRESET_TOP_BOTTOM,
    StrId::STR_TOUCH_ZONE_PRESET_CLEAR,
};
static_assert(sizeof(PRESET_LABELS) / sizeof(PRESET_LABELS[0]) == static_cast<size_t>(Preset::Count));

constexpr uint8_t normalizeAction(const uint8_t raw) {
  return raw < static_cast<uint8_t>(Action::Count) ? raw : static_cast<uint8_t>(Action::NoAction);
}

constexpr void applyPreset(uint8_t (&zones)[kZoneCount], const Preset preset) {
  auto set = [&](const uint8_t z0, const uint8_t z1, const uint8_t z2, const uint8_t z3, const uint8_t z4,
                 const uint8_t z5, const uint8_t z6, const uint8_t z7, const uint8_t z8) {
    zones[0] = z0;
    zones[1] = z1;
    zones[2] = z2;
    zones[3] = z3;
    zones[4] = z4;
    zones[5] = z5;
    zones[6] = z6;
    zones[7] = z7;
    zones[8] = z8;
  };
  constexpr uint8_t kNone = static_cast<uint8_t>(Action::NoAction);
  constexpr uint8_t kNext = static_cast<uint8_t>(Action::NextPage);
  constexpr uint8_t kPrev = static_cast<uint8_t>(Action::PrevPage);
  constexpr uint8_t kMenu = static_cast<uint8_t>(Action::ReaderMenu);
  switch (preset) {
    case Preset::TapAnywhere:
      set(kNext, kNext, kNext, kNext, kNext, kNext, kNext, kNext, kNext);
      break;
    case Preset::OneHandLeft:
      set(kPrev, kNone, kNone, kMenu, kNone, kNone, kNext, kNone, kNone);
      break;
    case Preset::OneHandRight:
      set(kNone, kNone, kPrev, kNone, kNone, kMenu, kNone, kNone, kNext);
      break;
    case Preset::TopBottom:
      set(kPrev, kPrev, kPrev, kNone, kMenu, kNone, kNext, kNext, kNext);
      break;
    case Preset::ClearAll:
      set(kNone, kNone, kNone, kNone, kNone, kNone, kNone, kNone, kNone);
      break;
    case Preset::Default:
    case Preset::Count:
    default:
      set(kPrev, kNext, kNext, kPrev, kMenu, kNext, kPrev, kNext, kNext);
      break;
  }
}

constexpr int zoneIndexAt(const int x, const int y, const int width, const int height) {
  if (width <= 0 || height <= 0 || x < 0 || x >= width || y < 0 || y >= height) {
    return -1;
  }
  const int col = std::min(kCols - 1, (x * kCols) / width);
  const int row = std::min(kRows - 1, (y * kRows) / height);
  return row * kCols + col;
}

constexpr Action actionAtPoint(const uint8_t (&zones)[kZoneCount], const int x, const int y, const int width,
                              const int height, const bool invertPageDirection = false) {
  const int index = zoneIndexAt(x, y, width, height);
  if (index < 0) {
    return Action::NoAction;
  }
  Action action = static_cast<Action>(normalizeAction(zones[index]));
  if (invertPageDirection) {
    if (action == Action::NextPage) return Action::PrevPage;
    if (action == Action::PrevPage) return Action::NextPage;
    if (action == Action::NextChapter) return Action::PrevChapter;
    if (action == Action::PrevChapter) return Action::NextChapter;
  }
  return action;
}

inline StrId actionLabelId(const uint8_t raw) { return ACTION_LABELS[normalizeAction(raw)]; }

}  // namespace touchzone
