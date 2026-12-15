#pragma once

#include <GfxRenderer.h>

#include <algorithm>
#include <cmath>

namespace weather_icons {

namespace detail {

inline void drawCircleOutline(const GfxRenderer& r, int cx, int cy, int rad, int thickness, bool black) {
  if (rad <= 0) return;
  const int inner = std::max(0, rad - std::max(1, thickness));
  const int r2 = rad * rad;
  const int i2 = inner * inner;
  for (int dy = -rad; dy <= rad; ++dy) {
    for (int dx = -rad; dx <= rad; ++dx) {
      const int d2 = dx * dx + dy * dy;
      if (d2 <= r2 && d2 >= i2) {
        r.drawPixel(cx + dx, cy + dy, black);
      }
    }
  }
}

inline void fillDisc(const GfxRenderer& r, int cx, int cy, int rad, bool black) {
  if (rad <= 0) return;
  const int r2 = rad * rad;
  for (int dy = -rad; dy <= rad; ++dy) {
    const int span = static_cast<int>(std::sqrt(static_cast<double>(r2 - dy * dy)));
    r.drawLine(cx - span, cy + dy, cx + span, cy + dy, black);
  }
}

inline void drawThickLine(const GfxRenderer& r, int x0, int y0, int x1, int y1, int w, bool black) {
  r.drawLine(x0, y0, x1, y1, w, black);
}

inline void drawCloudFilled(const GfxRenderer& r, int cx, int cy, int scale, bool fgBlack) {
  // Cloud silhouette centered around (cx, cy), width ~ scale, height ~ scale * 0.55
  const int baseW = std::max(10, (scale * 84) / 100);
  const int baseH = std::max(5, (scale * 26) / 100);
  const int baseY = cy + (scale * 4) / 100;
  const int rLeft = std::max(4, (scale * 17) / 100);
  const int rMid = std::max(5, (scale * 24) / 100);
  const int rRight = std::max(4, (scale * 15) / 100);

  fillDisc(r, cx - (scale * 20) / 100, baseY - (scale * 2) / 100, rLeft, fgBlack);
  fillDisc(r, cx - (scale * 2) / 100, baseY - (scale * 12) / 100, rMid, fgBlack);
  fillDisc(r, cx + (scale * 22) / 100, baseY, rRight, fgBlack);
  r.fillRoundedRect(cx - baseW / 2, baseY - baseH / 2 + (scale * 4) / 100, baseW, baseH, std::max(2, baseH / 2),
                    fgBlack ? Color::Black : Color::White);
}

inline void drawCloudOutline(const GfxRenderer& r, int cx, int cy, int scale, int stroke, bool fgBlack) {
  // Draw solid outer silhouette, then carve inside with opposite color.
  drawCloudFilled(r, cx, cy, scale, fgBlack);
  const int innerScale = std::max(8, scale - stroke * 5);
  drawCloudFilled(r, cx, cy + 1, innerScale, !fgBlack);
}

inline void drawSun(const GfxRenderer& r, int cx, int cy, int scale, int stroke, bool fgBlack) {
  const int coreR = std::max(4, (scale * 18) / 100);
  const int rayIn = coreR + std::max(3, (scale * 6) / 100);
  const int rayOut = coreR + std::max(6, (scale * 15) / 100);
  fillDisc(r, cx, cy, coreR, fgBlack);
  static constexpr int dx[] = {100, 71, 0, -71, -100, -71, 0, 71};
  static constexpr int dy[] = {0, 71, 100, 71, 0, -71, -100, -71};
  for (int i = 0; i < 8; ++i) {
    const int x0 = cx + (rayIn * dx[i]) / 100;
    const int y0 = cy + (rayIn * dy[i]) / 100;
    const int x1 = cx + (rayOut * dx[i]) / 100;
    const int y1 = cy + (rayOut * dy[i]) / 100;
    drawThickLine(r, x0, y0, x1, y1, stroke, fgBlack);
  }
}

inline void drawCrescentMoon(const GfxRenderer& r, int cx, int cy, int scale, bool fgBlack) {
  const int rad = std::max(6, (scale * 28) / 100);
  fillDisc(r, cx, cy, rad, fgBlack);
  fillDisc(r, cx + (rad * 48) / 100, cy - (rad * 32) / 100, (rad * 84) / 100, !fgBlack);
}

}  // namespace detail

// Draws a crisp monochrome weather icon centered at (cx, cy) inside `size x size`.
// `fgBlack = true` draws black ink on white card; `fgBlack = false` draws white ink on black card.
inline void drawWeatherIcon(const GfxRenderer& r, int wmoCode, bool isDay, int cx, int cy, int size, bool fgBlack) {
  const int stroke = size >= 48 ? 3 : 2;

  if (wmoCode == 0) {
    // Clear sky
    if (isDay) {
      detail::drawSun(r, cx, cy, size, stroke, fgBlack);
    } else {
      detail::drawCrescentMoon(r, cx, cy, size, fgBlack);
    }
    return;
  }

  if (wmoCode <= 3) {
    if (wmoCode <= 2) {
      // Partly cloudy: sun/moon top-left + cloud front-bottom
      const int sunCx = cx - (size * 18) / 100;
      const int sunCy = cy - (size * 18) / 100;
      if (isDay) {
        detail::drawSun(r, sunCx, sunCy, (size * 56) / 100, std::max(1, stroke - 1), fgBlack);
      } else {
        detail::drawCrescentMoon(r, sunCx, sunCy, (size * 58) / 100, fgBlack);
      }
      detail::drawCloudOutline(r, cx + (size * 6) / 100, cy + (size * 10) / 100, (size * 84) / 100, stroke, fgBlack);
    } else {
      // Overcast / Cloudy
      detail::drawCloudOutline(r, cx, cy + (size * 4) / 100, (size * 94) / 100, stroke, fgBlack);
    }
    return;
  }

  if (wmoCode == 45 || wmoCode == 48) {
    // Foggy: smaller cloud + 3 horizontal mist lines
    detail::drawCloudOutline(r, cx, cy - (size * 12) / 100, (size * 76) / 100, stroke, fgBlack);
    const int lineW = (size * 68) / 100;
    const int y0 = cy + (size * 16) / 100;
    const int gap = std::max(4, (size * 11) / 100);
    for (int i = 0; i < 3; ++i) {
      const int inset = (i % 2) * (size * 8) / 100;
      detail::drawThickLine(r, cx - lineW / 2 + inset, y0 + i * gap, cx + lineW / 2 - inset, y0 + i * gap, stroke,
                            fgBlack);
    }
    return;
  }

  if ((wmoCode >= 51 && wmoCode <= 67) || (wmoCode >= 80 && wmoCode <= 82)) {
    // Rain / Showers
    const bool heavy = (wmoCode >= 80) || (wmoCode >= 63);
    detail::drawCloudOutline(r, cx, cy - (size * 12) / 100, (size * 84) / 100, stroke, fgBlack);
    const int dropTop = cy + (size * 14) / 100;
    const int dropLen = std::max(5, (size * (heavy ? 24 : 18)) / 100);
    const int count = heavy ? 4 : 3;
    const int span = (size * 44) / 100;
    for (int i = 0; i < count; ++i) {
      const int dx = -span / 2 + (count > 1 ? (i * span) / (count - 1) : 0);
      const int yOff = (i % 2) * std::max(2, (size * 5) / 100);
      detail::drawThickLine(r, cx + dx, dropTop + yOff, cx + dx - std::max(2, dropLen / 3),
                            dropTop + yOff + dropLen, stroke, fgBlack);
    }
    return;
  }

  if (wmoCode >= 71 && wmoCode <= 77) {
    // Snow: cloud + snowflakes (dots/crosses)
    detail::drawCloudOutline(r, cx, cy - (size * 12) / 100, (size * 84) / 100, stroke, fgBlack);
    const int flR = std::max(2, size / 18);
    const int y1 = cy + (size * 20) / 100;
    const int y2 = cy + (size * 34) / 100;
    detail::fillDisc(r, cx - (size * 18) / 100, y1, flR, fgBlack);
    detail::fillDisc(r, cx, y2, flR, fgBlack);
    detail::fillDisc(r, cx + (size * 18) / 100, y1, flR, fgBlack);
    return;
  }

  if (wmoCode >= 95) {
    // Thunderstorm: cloud + lightning bolt
    detail::drawCloudOutline(r, cx, cy - (size * 14) / 100, (size * 86) / 100, stroke, fgBlack);
    const int topY = cy + (size * 8) / 100;
    const int midY = cy + (size * 24) / 100;
    const int botY = cy + (size * 42) / 100;
    const int dx = std::max(3, (size * 10) / 100);
    detail::drawThickLine(r, cx + dx / 2, topY, cx - dx, midY, stroke, fgBlack);
    detail::drawThickLine(r, cx - dx, midY, cx + dx / 2, midY, stroke, fgBlack);
    detail::drawThickLine(r, cx + dx / 2, midY, cx - dx / 2, botY, stroke, fgBlack);
    return;
  }

  // Fallback cloudy
  detail::drawCloudOutline(r, cx, cy + (size * 4) / 100, (size * 90) / 100, stroke, fgBlack);
}

inline void drawSearchMagnifier(const GfxRenderer& r, int cx, int cy, int size, bool fgBlack) {
  const int rad = std::max(5, (size * 28) / 100);
  const int off = std::max(2, (size * 10) / 100);
  const int lx = cx - off;
  const int ly = cy - off;
  detail::drawCircleOutline(r, lx, ly, rad, 2, fgBlack);
  const int start = (rad * 72) / 100;
  const int end = start + std::max(4, (size * 22) / 100);
  detail::drawThickLine(r, lx + start, ly + start, lx + end, ly + end, 3, fgBlack);
}

inline void drawDroplet(const GfxRenderer& r, int cx, int cy, int h, bool fgBlack) {
  const int rad = std::max(2, h / 4);
  detail::fillDisc(r, cx, cy + rad / 2, rad, fgBlack);
  const int xs[3] = {cx, cx - rad, cx + rad};
  const int ys[3] = {cy - h / 2, cy + rad / 2, cy + rad / 2};
  r.fillPolygon(xs, ys, 3, fgBlack);
}

}  // namespace weather_icons
