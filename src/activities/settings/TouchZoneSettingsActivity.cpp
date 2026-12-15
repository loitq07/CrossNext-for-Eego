#include "TouchZoneSettingsActivity.h"

#include <GfxRenderer.h>
#include <I18n.h>

#include <algorithm>
#include <cstdio>

#include "CrossPointSettings.h"
#include "HapticFeedback.h"
#include "MappedInputManager.h"
#include "apps_local/ui/PixelMenuTheme.h"
#include "components/UITheme.h"

namespace fui = freeink::ui;

namespace {
constexpr int kBottomBarHeight = 48;
constexpr int kBottomBarGap = 12;
constexpr int kBottomReserve = kBottomBarHeight + kBottomBarGap;
}  // namespace

TouchZoneSettingsActivity::TouchZoneSettingsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
    : Activity("TouchZoneSettings", renderer, mappedInput), UiAppHost(renderer) {}

void TouchZoneSettingsActivity::onEnter() {
  Activity::onEnter();
  focusIndex = 0;
  buttonFocus = !mappedInput.hasTouch();
  resetUi();
  app.on(ACTION_ZONE, &TouchZoneSettingsActivity::onAction, this);
  app.on(ACTION_TOGGLE, &TouchZoneSettingsActivity::onAction, this);
  app.on(ACTION_PRESET, &TouchZoneSettingsActivity::onAction, this);
  app.setScreen(&TouchZoneSettingsActivity::screenTrampoline, this);
  requestUpdate();
}

void TouchZoneSettingsActivity::screenTrampoline(UiScreen& screen, void* user) {
  static_cast<TouchZoneSettingsActivity*>(user)->buildScreen(screen);
}

void TouchZoneSettingsActivity::onAction(const fui::ActionEvent& event, void* user) {
  auto* self = static_cast<TouchZoneSettingsActivity*>(user);
  self->app.clearTapFlash();
  haptic_feedback::touchAction();
  if (event.action == ACTION_ZONE) {
    self->focusIndex = std::clamp<int>(event.value, 0, touchzone::kZoneCount - 1);
    self->openZonePicker(self->focusIndex);
  } else if (event.action == ACTION_TOGGLE) {
    self->focusIndex = touchzone::kZoneCount;
    self->toggleEnabled();
  } else if (event.action == ACTION_PRESET) {
    self->focusIndex = touchzone::kZoneCount + 1;
    self->openPresetPicker();
  }
}

void TouchZoneSettingsActivity::toggleEnabled() {
  SETTINGS.touchZoneEnabled = SETTINGS.touchZoneEnabled ? 0 : 1;
  SETTINGS.saveToFile();
  requestUpdate();
}

void TouchZoneSettingsActivity::openZonePicker(const int zoneIndex) {
  if (zoneIndex < 0 || zoneIndex >= touchzone::kZoneCount) return;
  const int row = zoneIndex / touchzone::kCols;
  const int col = zoneIndex % touchzone::kCols;
  static constexpr StrId kRowNames[touchzone::kRows] = {
      StrId::STR_TOP,
      StrId::STR_TOUCH_ZONE_MIDDLE,
      StrId::STR_BOTTOM,
  };
  static constexpr StrId kColNames[touchzone::kCols] = {
      StrId::STR_DIR_LEFT,
      StrId::STR_CENTER,
      StrId::STR_DIR_RIGHT,
  };
  std::snprintf(zoneHeadline, sizeof(zoneHeadline), "%s \xc2\xb7 %s", I18N.get(kRowNames[row]), I18N.get(kColNames[col]));
  constexpr int count = static_cast<int>(touchzone::Action::Count);
  const char* labels[count]{};
  for (int i = 0; i < count; ++i) {
    labels[i] = I18N.get(touchzone::ACTION_LABELS[i]);
  }
  const int current = touchzone::normalizeAction(SETTINGS.touchZones[zoneIndex]);
  optionPopup.show(tr(STR_TOUCH_ZONE), zoneHeadline, labels, count, current, [this, zoneIndex](const int choice) {
    if (choice >= 0 && choice < static_cast<int>(touchzone::Action::Count)) {
      SETTINGS.touchZones[zoneIndex] = static_cast<uint8_t>(choice);
      SETTINGS.touchZoneEnabled = 1;
      SETTINGS.saveToFile();
    }
    requestUpdate();
  });
  requestUpdate();
}

void TouchZoneSettingsActivity::openPresetPicker() {
  constexpr int count = static_cast<int>(touchzone::Preset::Count);
  optionPopup.show(StrId::STR_TOUCH_ZONE_PRESETS, touchzone::PRESET_LABELS, count, 0, [this](const int choice) {
    if (choice >= 0 && choice < static_cast<int>(touchzone::Preset::Count)) {
      const auto preset = static_cast<touchzone::Preset>(choice);
      touchzone::applyPreset(SETTINGS.touchZones, preset);
      SETTINGS.touchZoneEnabled = 1;
      if (preset == touchzone::Preset::TapAnywhere &&
          SETTINGS.previousPageGesture != CrossPointSettings::TAP_AND_SWIPE &&
          SETTINGS.previousPageGesture != CrossPointSettings::SWIPE_ONLY) {
        SETTINGS.previousPageGesture = CrossPointSettings::TAP_AND_SWIPE;
      }
      SETTINGS.saveToFile();
    }
    requestUpdate();
  });
  requestUpdate();
}

void TouchZoneSettingsActivity::activateItem(const int index) {
  if (index >= 0 && index < touchzone::kZoneCount) {
    openZonePicker(index);
  } else if (index == touchzone::kZoneCount) {
    toggleEnabled();
  } else if (index == touchzone::kZoneCount + 1) {
    openPresetPicker();
  }
}

void TouchZoneSettingsActivity::loop() {
  if (optionPopup.handleInput(mappedInput, [this] { requestUpdate(); })) return;

  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    finish();
    return;
  }

  const auto route = routeTouch(mappedInput);
  if (route.routed && route.snap.touchReleased && buttonFocus) {
    buttonFocus = false;
    requestUpdate();
  }
  if (route.routed && app.invalidated()) {
    requestUpdate();
  }
  if (route) return;

  if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
    activateItem(focusIndex);
    return;
  }

  if (mappedInput.wasPressed(MappedInputManager::Button::NavNext)) {
    buttonFocus = true;
    focusIndex = (focusIndex + 1) % kItemCount;
    requestUpdate();
    return;
  }

  if (mappedInput.wasPressed(MappedInputManager::Button::NavPrevious)) {
    buttonFocus = true;
    focusIndex = (focusIndex + kItemCount - 1) % kItemCount;
    requestUpdate();
    return;
  }
}

void TouchZoneSettingsActivity::buildScreen(UiScreen& screen) {
  pixelui::FontScope fonts(uiTarget, renderer, I18N.getLanguage() != Language::EN);
  const int hintReserve = mappedInput.hasTouch() ? 0 : UITheme::getInstance().getMetrics().buttonHintsHeight;
  const auto body = pixelui::geometry(screen.device(), kBottomReserve + hintReserve).body;
  const fui::Rect gridRect = body;
  if (gridRect.width <= 0 || gridRect.height <= 0) return;

  auto& target = screen.target();
  auto& frame = screen.frame();
  const auto black = fui::Paint::solid(fui::Color::Black);
  const auto white = fui::Paint::solid(fui::Color::White);

  target.fill(gridRect, white);

  auto colX = [&](const int c) -> int16_t {
    return static_cast<int16_t>(gridRect.x + (gridRect.width * c) / touchzone::kCols);
  };
  auto rowY = [&](const int r) -> int16_t {
    return static_cast<int16_t>(gridRect.y + (gridRect.height * r) / touchzone::kRows);
  };

  for (int r = 0; r < touchzone::kRows; ++r) {
    for (int c = 0; c < touchzone::kCols; ++c) {
      const int idx = r * touchzone::kCols + c;
      const int16_t x0 = colX(c);
      const int16_t y0 = rowY(r);
      const int16_t x1 = colX(c + 1);
      const int16_t y1 = rowY(r + 1);
      const fui::Rect cell = fui::makeRect(x0, y0, static_cast<int16_t>(x1 - x0), static_cast<int16_t>(y1 - y0));

      frame.hit(cell, ACTION_ZONE, static_cast<int16_t>(idx), fui::InputTouch);

      const bool selected = (!mappedInput.hasTouch() || buttonFocus) && focusIndex == idx;
      if (selected) {
        target.fill(cell, black);
      }

      const char* label = I18N.get(touchzone::actionLabelId(SETTINGS.touchZones[idx]));
      fui::TextStyle style;
      style.font = pixelui::kSmall;
      style.color = selected ? fui::Color::White : fui::Color::Black;
      style.align = fui::TextAlign::Center;
      style.maxLines = 3;

      const int16_t textW = std::max<int16_t>(1, static_cast<int16_t>(cell.width - 16));
      auto measured = fui::measureWrappedText(target, label, style, textW);
      if (measured.height > cell.height - 12 || measured.width > textW) {
        style.font = 3;
        measured = fui::measureWrappedText(target, label, style, textW);
      }
      const int16_t textY = static_cast<int16_t>(cell.y + std::max(4, (cell.height - measured.height) / 2));
      target.text(fui::makeRect(static_cast<int16_t>(cell.x + 8), textY, textW,
                                std::max<int16_t>(1, static_cast<int16_t>(cell.height - 8))),
                  label, style);
    }
  }

  for (int c = 1; c < touchzone::kCols; ++c) {
    const int16_t x = colX(c);
    target.line({x, gridRect.y}, {x, gridRect.bottom()}, 1, black);
  }
  for (int r = 1; r < touchzone::kRows; ++r) {
    const int16_t y = rowY(r);
    target.line({gridRect.x, y}, {gridRect.right(), y}, 1, black);
  }
  target.stroke(gridRect, black, pixelui::kBorder);

  std::snprintf(toggleLabel, sizeof(toggleLabel), "%s: %s", tr(STR_TOUCH_ZONE),
                SETTINGS.touchZoneEnabled ? tr(STR_STATE_ON) : tr(STR_STATE_OFF));

  const int16_t barY = static_cast<int16_t>(gridRect.bottom() + kBottomBarGap);
  const int16_t halfW = static_cast<int16_t>((gridRect.width - kBottomBarGap) / 2);
  const fui::Rect toggleRect = fui::makeRect(gridRect.x, barY, halfW, kBottomBarHeight);
  const fui::Rect presetRect = fui::makeRect(static_cast<int16_t>(gridRect.x + halfW + kBottomBarGap), barY,
                                             static_cast<int16_t>(gridRect.width - halfW - kBottomBarGap),
                                             kBottomBarHeight);

  fui::ButtonProps btnProps;
  btnProps.styles = pixelui::buttonStyles();
  btnProps.text.font = pixelui::kSmall;
  btnProps.text.align = fui::TextAlign::Center;
  btnProps.text.maxLines = 1;
  btnProps.inputMask = fui::InputTouch;

  btnProps.label = toggleLabel;
  btnProps.action = ACTION_TOGGLE;
  btnProps.state = ((!mappedInput.hasTouch() || buttonFocus) && focusIndex == touchzone::kZoneCount)
                       ? fui::StateFocused
                       : fui::StateNormal;
  fui::button(frame, toggleRect, btnProps);

  btnProps.label = tr(STR_TOUCH_ZONE_PRESETS);
  btnProps.action = ACTION_PRESET;
  btnProps.state = ((!mappedInput.hasTouch() || buttonFocus) && focusIndex == touchzone::kZoneCount + 1)
                       ? fui::StateFocused
                       : fui::StateNormal;
  fui::button(frame, presetRect, btnProps);
}

void TouchZoneSettingsActivity::render(RenderLock&&) {
  if (optionPopup.processRender(renderer, mappedInput)) return;

  renderer.clearScreen();
  pixelui::drawHeader(renderer, tr(STR_TOUCH_ZONE), I18N.getLanguage() != Language::EN);
  renderUi();
  if (!mappedInput.hasTouch()) {
    const auto labels = mappedInput.mapLabels(tr(STR_BACK), tr(STR_SELECT), tr(STR_DIR_UP), tr(STR_DIR_DOWN));
    GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  }
  renderer.displayBuffer();
}
