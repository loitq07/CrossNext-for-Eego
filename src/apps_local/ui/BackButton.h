#pragma once

#include <FreeInkUI.h>

#include <algorithm>

#include "../../../lib/GfxRenderer/ChromeRegion.h"
#include "../../components/HeaderBackTapTarget.h"
#include "../../components/icons/headerIcons.h"
#include "FreeInkUIIcon.h"
#include "UnifiedDesignTokens.h"

namespace backui {
namespace fui = freeink::ui;
constexpr int kWidth = 72;
constexpr int kSize = 44;
constexpr int kReserve = 72;

inline fui::Rect rect(const fui::DeviceContext& device, fui::Rect band) {
  const auto safe = device.safeRect();
  const int top = band.y > safe.y ? band.y : safe.y;
  const int height = band.bottom() - top;
  return fui::makeRect(safe.x, top, kWidth, height);
}

inline void paint(fui::DrawTarget& target, fui::Rect box, fui::Color color) {
  const int top = box.height >= 72 ? box.bottom() - 72 : box.y;
  const int bandH = box.height >= 72 ? 72 : (box.height > 0 ? box.height : 72);
  // icon_header_back_32 is 32x32 with the arrow tip at x+6; placing at box.x+14 keeps the 20 px inset.
  const auto iconRect = fui::makeRect(box.x + 14, top + (bandH - 32) / 2, 32, 32);
  target.bitmap(iconRect, fui::bitmapFromIcon(icon_header_back_32), fui::BitmapMode::Center, fui::Paint::solid(color));
}

inline void paint(fui::DrawTarget& target, fui::Rect box, bool light = chrome::lightHeader) {
  paint(target, box, light ? fui::Color::Black : fui::Color::White);
}

// The input manager folds this published region into logical Button::Back.
inline void publish(bool enabled, fui::Rect box) {
  if (enabled) {
    const int w = std::max(int(box.width), int(cds::kTouchTargetMin));
    const int h = std::max(int(box.height), int(cds::kTouchTargetMin));
    HeaderBackTapTarget::set(box.x, box.y, w, h);
  } else {
    HeaderBackTapTarget::clear();
  }
}
}  // namespace backui
