#pragma once

#include <FreeInkUIIcon.h>
#include <I18n.h>

#include "../../components/icons/BluetoothIcon.h"
#include "NavigationIcons.h"
#include "SettingsArt.h"
#include "SettingsOptionIcons.h"

namespace settingsicons {
namespace detail {
inline freeink::ui::BitmapRef pickOpt(int size, const freeink::ui::BitmapRef& s32, const freeink::ui::BitmapRef& s40,
                                      const freeink::ui::BitmapRef& s64) {
  return size <= 32 ? s32 : (size <= 40 ? s40 : s64);
}

inline freeink::ui::BitmapRef pickNav(int size, const freeink::Icon& s32, const freeink::Icon& s40,
                                      const freeink::Icon& s64) {
  return freeink::ui::bitmapFromIcon(size <= 32 ? s32 : (size <= 40 ? s40 : s64));
}
}  // namespace detail

inline freeink::ui::BitmapRef rowIconForSize(StrId name, int size) {
  switch (name) {
    case StrId::STR_TEXT_SETTINGS:
      return detail::pickNav(size, navicons::LettersRow32, navicons::LettersRow40, navicons::LettersRow64);
    case StrId::STR_READING_FORMATS:
      return detail::pickNav(size, navicons::SignalRow32, navicons::SignalRow40, navicons::SignalRow64);
    case StrId::STR_ORIENTATION:
      return detail::pickNav(size, navicons::OrientationRow32, navicons::OrientationRow40, navicons::OrientationRow64);
    case StrId::STR_READER_FOUR_ORIENTATIONS:
      return detail::pickNav(size, navicons::ExpandRow32, navicons::ExpandRow40, navicons::ExpandRow64);
    case StrId::STR_IMAGES:
      return detail::pickNav(size, navicons::PictureRow32, navicons::PictureRow40, navicons::PictureRow64);
    case StrId::STR_EPUB_ENGINE:
      return detail::pickNav(size, navicons::EpubRow32, navicons::EpubRow40, navicons::EpubRow64);
    case StrId::STR_READER_MENU_STYLE:
      return detail::pickNav(size, navicons::ReadingMenuRow32, navicons::ReadingMenuRow40, navicons::ReadingMenuRow64);
    case StrId::STR_WORD_DEFINITION_DICT:
      return detail::pickNav(size, navicons::DefineRow32, navicons::DefineRow40, navicons::DefineRow64);
    case StrId::STR_WORD_TRANSLATION_DICT:
      return detail::pickNav(size, navicons::TranslateRow32, navicons::TranslateRow40, navicons::TranslateRow64);

    case StrId::STR_SLEEP_SCREEN:
      return detail::pickOpt(size, Wallpaper32, Wallpaper40, Wallpaper);
    case StrId::STR_SLEEP_COVER_MODE:
      return detail::pickOpt(size, Fit32, Fit40, Fit);
    case StrId::STR_SLEEP_COVER_FILTER:
      return detail::pickOpt(size, Filter32, Filter40, Filter);
    case StrId::STR_QUICK_RESUME_TIMEOUT:
      return detail::pickOpt(size, Resume32, Resume40, Resume);
    case StrId::STR_SLEEP_READING_GOAL:
      return detail::pickOpt(size, Stats32, Stats40, Stats);
    case StrId::STR_SLEEP_CLIMATE:
      return detail::pickOpt(size, Sun32, Sun40, Sun);
    case StrId::STR_HIDE_BATTERY:
      return detail::pickOpt(size, BatteryOff32, BatteryOff40, BatteryOff);
    case StrId::STR_REFRESH_FREQ:
    case StrId::STR_CLEAN_UI_REFRESH:
      return detail::pickOpt(size, Refresh32, Refresh40, Refresh);
    case StrId::STR_RESTORE_LIGHT_ON_WAKE:
      return detail::pickOpt(size, Sun32, Sun40, Sun);
    case StrId::STR_NIGHT_MODE:
      return detail::pickOpt(size, Contrast32, Contrast40, Contrast);
    case StrId::STR_QUICK_CUSTOMISE:
      return detail::pickOpt(size, Sliders32, Sliders40, Sliders);
    case StrId::STR_HOME_BUTTON:
      return detail::pickOpt(size, Home32, Home40, Home);
    case StrId::STR_ROTATION_DIRECTION:
      return detail::pickOpt(size, Rotate32, Rotate40, Rotate);
    case StrId::STR_SIDE_BTN_LAYOUT:
      return detail::pickOpt(size, Book32, Book40, Book);
    case StrId::STR_SIDE_LEFT_ACTION:
      return detail::pickOpt(size, SideLeft32, SideLeft40, SideLeft);
    case StrId::STR_SIDE_RIGHT_ACTION:
      return detail::pickOpt(size, SideRight32, SideRight40, SideRight);
    case StrId::STR_POWER_SHORT_ACTION:
      return detail::pickOpt(size, PowerShort32, PowerShort40, PowerShort);
    case StrId::STR_POWER_LONG_ACTION:
      return detail::pickOpt(size, PowerLong32, PowerLong40, PowerLong);
    case StrId::STR_LONG_PRESS_BEHAVIOR:
    case StrId::STR_LONG_PRESS_MENU:
      return detail::pickOpt(size, Hold32, Hold40, Hold);
    case StrId::STR_POWER_WAKE_MODE:
      return detail::pickOpt(size, Wake32, Wake40, Wake);
    case StrId::STR_LEFT_EDGE_LIGHT:
    case StrId::STR_RIGHT_EDGE_LIGHT:
      return detail::pickOpt(size, Swipe32, Swipe40, Swipe);
    case StrId::STR_TOUCHSCREEN_LOCK:
    case StrId::STR_TOUCH_READER_CONTROLS:
    case StrId::STR_TOUCH_ZONE:
      return detail::pickOpt(size, Touch32, Touch40, Touch);
    case StrId::STR_NEXT_PAGE_GESTURE:
      return detail::pickOpt(size, PageNext32, PageNext40, PageNext);
    case StrId::STR_PREV_PAGE_GESTURE:
      return detail::pickOpt(size, PagePrevious32, PagePrevious40, PagePrevious);
    case StrId::STR_XTC_COVER_CCW:
      return detail::pickOpt(size, Rotate32, Rotate40, Rotate);
    case StrId::STR_SETTINGS_MANGA:
      return detail::pickNav(size, navicons::MangaRow32, navicons::MangaRow40, navicons::MangaRow64);
    case StrId::STR_XTC_INVERT_DIRECTION:
      return detail::pickOpt(size, Invert32, Invert40, Invert);
    case StrId::STR_KEYBOARD_LAYOUTS:
      return detail::pickOpt(size, Keyboard32, Keyboard40, Keyboard);
    case StrId::STR_SHOW_HIDDEN_FILES:
    case StrId::STR_LIBRARY_HIDDEN_BOOKS:
      return detail::pickOpt(size, FolderHidden32, FolderHidden40, FolderHidden);
    case StrId::STR_LIBRARY_USE_METADATA:
      return detail::pickOpt(size, BookInfo32, BookInfo40, BookInfo);
    case StrId::STR_REMOVE_READ_FROM_RECENTS:
      return detail::pickOpt(size, Trash32, Trash40, Trash);
    case StrId::STR_MOVE_FINISHED_TO_READ:
      return detail::pickOpt(size, ReadFolder32, ReadFolder40, ReadFolder);
    case StrId::STR_CLEAR_READING_CACHE:
      return detail::pickOpt(size, Broom32, Broom40, Broom);
    case StrId::STR_PREPARE_BOOKS:
      return detail::pickOpt(size, Books32, Books40, Books);
    case StrId::STR_PREPARE_ON_OPEN:
      return detail::pickOpt(size, BookZap32, BookZap40, BookZap);
    case StrId::STR_CROSSINK_IMPORT:
      return detail::pickOpt(size, Stats32, Stats40, Stats);
    case StrId::STR_PLUGIN_SYSTEM:
      return detail::pickOpt(size, Puzzle32, Puzzle40, Puzzle);
    case StrId::STR_WIFI_NETWORKS:
      return detail::pickOpt(size, Wifi32, Wifi40, Wifi);
    case StrId::STR_BT_PAGE_TURNER:
      return detail::pickOpt(size, Bluetooth32, Bluetooth40, Bluetooth);
    case StrId::STR_KOREADER_SYNC:
      return detail::pickOpt(size, Sync32, Sync40, Sync);
    case StrId::STR_OPDS_SERVERS:
      return detail::pickOpt(size, Servers32, Servers40, Servers);
    case StrId::STR_PLUGINS:
      return detail::pickOpt(size, Extensions32, Extensions40, Extensions);
    default:
      return {};
  }
}

inline freeink::ui::BitmapRef rowIcon(StrId name) { return rowIconForSize(name, 64); }

// Option rows share a canvas; category/home illustrations keep their native size.
inline freeink::ui::BitmapRef normalizeRowIconForSize(freeink::ui::BitmapRef icon, int size) {
  struct Entry {
    const uint8_t* source;
    freeink::ui::BitmapRef s32;
    freeink::ui::BitmapRef s40;
    freeink::ui::BitmapRef s64;
  };
  static constexpr Entry icons[] = {
      {settingsart::Book.data, settingsicons::Book32, settingsicons::Book40, settingsicons::Book},
      {settingsart::Clock.data, settingsrowart::Clock32, settingsrowart::Clock40, settingsrowart::Clock},
      {settingsart::Code.data, settingsrowart::Code32, settingsrowart::Code40, settingsrowart::Code},
      {settingsart::Display.data, settingsrowart::Display32, settingsrowart::Display40, settingsrowart::Display},
      {settingsart::Folder.data, settingsrowart::Folder32, settingsrowart::Folder40, settingsrowart::Folder},
      {settingsart::Font.data, settingsrowart::Font32, settingsrowart::Font40, settingsrowart::Font},
      {settingsart::Gear.data, settingsrowart::Gear32, settingsrowart::Gear40, settingsrowart::Gear},
      {settingsart::Globe.data, settingsrowart::Globe32, settingsrowart::Globe40, settingsrowart::Globe},
      {settingsart::Grid.data, settingsrowart::Grid32, settingsrowart::Grid40, settingsrowart::Grid},
      {settingsart::Hand.data, settingsrowart::Hand32, settingsrowart::Hand40, settingsrowart::Hand},
      {settingsart::Home.data, settingsicons::Home32, settingsicons::Home40, settingsicons::Home},
      {settingsart::Info.data, settingsrowart::Info32, settingsrowart::Info40, settingsrowart::Info},
      {settingsart::Letters.data, settingsrowart::Letters32, settingsrowart::Letters40, settingsrowart::Letters},
      {settingsart::Moon.data, settingsrowart::Moon32, settingsrowart::Moon40, settingsrowart::Moon},
      {settingsart::Orientation.data, settingsrowart::Orientation32, settingsrowart::Orientation40,
       settingsrowart::Orientation},
      {settingsart::Picture.data, settingsrowart::Picture32, settingsrowart::Picture40, settingsrowart::Picture},
      {settingsart::Puzzle.data, settingsicons::Puzzle32, settingsicons::Puzzle40, settingsicons::Puzzle},
      {settingsart::Sd.data, settingsrowart::Sd32, settingsrowart::Sd40, settingsrowart::Sd},
      {settingsart::Stats.data, settingsicons::Stats32, settingsicons::Stats40, settingsicons::Stats},
      {settingsart::Status.data, settingsrowart::Status32, settingsrowart::Status40, settingsrowart::Status},
      {settingsart::Translate.data, settingsrowart::Translate32, settingsrowart::Translate40, settingsrowart::Translate},
      {settingsart::Wifi.data, settingsicons::Wifi32, settingsicons::Wifi40, settingsicons::Wifi},
      {bluetoothIconBits, Bluetooth32, Bluetooth40, Bluetooth},
      {Lock.data, Lock32, Lock40, Lock},
  };
  for (const auto& entry : icons)
    if (icon.data == entry.source) return detail::pickOpt(size, entry.s32, entry.s40, entry.s64);
  return icon;
}

inline freeink::ui::BitmapRef normalizeRowIcon(freeink::ui::BitmapRef icon) { return normalizeRowIconForSize(icon, 64); }
}  // namespace settingsicons
