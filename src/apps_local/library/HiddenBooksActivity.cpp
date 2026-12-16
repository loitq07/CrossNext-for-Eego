#include "HiddenBooksActivity.h"

#include <I18n.h>
#include <Utf8.h>

#include <algorithm>

#include "HiddenBooks.h"
#include "MappedInputManager.h"
#include "apps_local/ui/PixelMenuTheme.h"
#include "apps_local/ui/SettingsRowIcon.h"
#include "apps_local/ui/ToyboxFonts.h"
#include "components/UITheme.h"
#include "components/UiAppHelpers.h"
#include "components/icons/listIcons.h"

namespace fui = freeink::ui;

namespace libraryui {
namespace {

bool hasNonAscii(const std::string& s) {
  return std::any_of(s.begin(), s.end(), [](unsigned char c) { return c >= 0x80; });
}

}  // namespace

HiddenBooksActivity::RowEntry HiddenBooksActivity::makeRowEntry(const std::string& raw) {
  RowEntry row;
  row.rawEntry = raw;
  row.isFolder = HiddenBookSet::isFolderEntry(raw);

  std::string_view clean(raw);
  if (row.isFolder && !clean.empty()) clean.remove_suffix(1);

  const size_t slash = clean.rfind('/');
  std::string_view name = (slash == std::string_view::npos) ? clean : clean.substr(slash + 1);
  std::string_view parent = (slash == std::string_view::npos || slash == 0) ? "/" : clean.substr(0, slash);

  if (!row.isFolder) {
    const size_t dot = name.rfind('.');
    if (dot != std::string_view::npos && dot > 0) {
      name = name.substr(0, dot);
    }
  }

  row.title = utf8ComposeNfc(std::string(name));
  if (row.isFolder) row.title.push_back('/');
  row.parent = utf8ComposeNfc(std::string(parent));
  return row;
}

HiddenBooksActivity::HiddenBooksActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
    : UiListActivity("HiddenBooks", renderer, mappedInput, false, false) {
  setInterfaceFontSection(menufont::Section::Library);
}

void HiddenBooksActivity::onEnter() {
  loadEntries();
  UiListActivity::onEnter();
}

void HiddenBooksActivity::loadEntries() {
  entries_.clear();
  unicodeNames_ = false;
  const auto& saved = HIDDEN_BOOKS.entries();
  entries_.reserve(saved.size());
  for (const std::string& raw : saved) {
    RowEntry row = makeRowEntry(raw);
    unicodeNames_ |= hasNonAscii(row.title) || hasNonAscii(row.parent);
    entries_.push_back(std::move(row));
  }
}

int HiddenBooksActivity::listCount() const {
  return static_cast<int>(entries_.size()) + (hasShowAllRow() ? 1 : 0);
}

const char* HiddenBooksActivity::headerTitle() const { return tr(STR_LIBRARY_HIDDEN_BOOKS); }

void HiddenBooksActivity::provideRow(void* ctx, const uint16_t index, fui::ListItem& item) {
  auto* self = static_cast<HiddenBooksActivity*>(ctx);
  if (index < self->entries_.size()) {
    const RowEntry& row = self->entries_[index];
    const bool hidden = HIDDEN_BOOKS.isDirectlyHidden(row.rawEntry, row.isFolder);
    item.label = row.title.c_str();
    item.subtitle = row.parent.c_str();
    item.value = hidden ? tr(STR_HIDDEN_LABEL) : tr(STR_SHOWN_LABEL);
    item.icon = row.isFolder ? settingsicons::FolderHidden32
                             : listIconFor(UITheme::getFileIcon(row.rawEntry), 32);
    item.actionValue = static_cast<int16_t>(index);
    return;
  }
  if (self->hasShowAllRow() && index == self->entries_.size()) {
    item.label = tr(STR_LIBRARY_SHOW_ALL);
    item.icon = settingsicons::FolderHidden32;
    item.actionValue = static_cast<int16_t>(index);
  }
}

void HiddenBooksActivity::buildScreen(UiScreen& screen) {
  const bool unicode = unicodeNames_ || I18N.getLanguage() != Language::EN;
  pixelui::FontScope fonts(uiTarget, renderer, unicode);
  pixelui::begin(screen, pixelui::kPageReserve);

  if (entries_.empty()) {
    const auto body = screen.body();
    fui::TextStyle titleStyle;
    titleStyle.font = 0;
    titleStyle.bold = true;
    titleStyle.align = fui::TextAlign::Center;
    titleStyle.maxLines = 2;
    const int midY = body.y + body.height / 2 - 48;
    screen.target().text(fui::makeRect(body.x + 16, midY, body.width - 32, 48), tr(STR_LIBRARY_NO_HIDDEN), titleStyle);

    fui::TextStyle hintStyle;
    hintStyle.font = pixelui::kSmall;
    hintStyle.align = fui::TextAlign::Center;
    hintStyle.maxLines = 4;
    screen.target().text(fui::makeRect(body.x + 20, midY + 52, body.width - 40, 120), tr(STR_LIBRARY_HIDDEN_HINT),
                         hintStyle);
    return;
  }

  fui::ListProps props;
  pixelui::styleList(props, true);
  uiTarget.setFont(4, toybox::kBookListFontId);
  props.rowProvider = &HiddenBooksActivity::provideRow;
  props.rowProviderCtx = this;
  props.count = static_cast<uint16_t>(listCount());
  props.action = ACTION_ROW;
  props.inputMask = fui::InputTouch;
  props.rowHeight = 64;
  props.labelText.font = 4;
  props.labelText.bold = false;
  props.labelText.maxLines = 1;
  props.subtitleText.font = 3;
  props.subtitleText.maxLines = 1;
  props.valueText.font = 3;
  props.iconSize = 32;
  props.rowPaddingY = 6;
  props.sidePadding = 12;
  props.textGap = 12;
  if (chrome::lightHeader) {
    props.rowStyles.normal.borderWidth = 0;
    props.rowStyles.normal.background = fui::Paint::solid(fui::Color::White);
    props.rowStyles.normal.foreground = fui::Paint::solid(fui::Color::Black);
    pixelui::styleListFocus(props);
    props.separatorPaint = fui::Paint::dither(fui::Color::DarkGray);
  } else {
    props.rowStyles.normal.borderWidth = 1;
  }
  syncListViewport(screen, props);
  if (chrome::lightHeader) {
    fui::list(screen.frame(), screen.body(), props);
  } else {
    pixelui::list(screen, props, false, false, 2);
  }
}

void HiddenBooksActivity::drawChrome() {
  pixelui::drawHeader(renderer, headerTitle(), unicodeNames_ || I18N.getLanguage() != Language::EN, nullptr, false,
                      true);
}

void HiddenBooksActivity::activateIndex(const int index) {
  if (index < 0 || index >= listCount()) return;
  app.clearTapFlash();
  if (hasShowAllRow() && index == static_cast<int>(entries_.size())) {
    HIDDEN_BOOKS.clearAll();
    requestUpdate();
    return;
  }
  const RowEntry& row = entries_[static_cast<size_t>(index)];
  const bool currentlyHidden = HIDDEN_BOOKS.isDirectlyHidden(row.rawEntry, row.isFolder);
  HIDDEN_BOOKS.setHidden(row.rawEntry, !currentlyHidden, row.isFolder);
  requestUpdate();
}

void HiddenBooksActivity::drawFooter() {
  const char* confirmLabel = entries_.empty() ? "" : tr(STR_TOGGLE);
  const auto labels = mappedInput.mapLabels(tr(STR_BACK), confirmLabel, entries_.empty() ? "" : tr(STR_DIR_UP),
                                            entries_.empty() ? "" : tr(STR_DIR_DOWN));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
}

}  // namespace libraryui
