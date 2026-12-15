#include <cassert>
#include <cstdio>

#include "src/apps_local/readertext/TouchZone.h"

int main() {
  using namespace touchzone;

  uint8_t zones[kZoneCount]{};
  applyPreset(zones, Preset::Default);
  assert(zones[0] == static_cast<uint8_t>(Action::PrevPage));
  assert(zones[4] == static_cast<uint8_t>(Action::ReaderMenu));
  assert(zones[8] == static_cast<uint8_t>(Action::NextPage));

  // Portrait 480x800 grid boundaries.
  assert(zoneIndexAt(0, 0, 480, 800) == 0);
  assert(zoneIndexAt(159, 265, 480, 800) == 0);
  assert(zoneIndexAt(160, 266, 480, 800) == 1);
  assert(zoneIndexAt(320, 266, 480, 800) == 2);
  assert(zoneIndexAt(240, 400, 480, 800) == 4);
  assert(zoneIndexAt(479, 799, 480, 800) == 8);
  assert(zoneIndexAt(-1, 0, 480, 800) == -1);
  assert(zoneIndexAt(480, 400, 480, 800) == -1);
  assert(zoneIndexAt(100, 800, 480, 800) == -1);

  // Landscape 800x480 grid boundaries.
  assert(zoneIndexAt(0, 0, 800, 480) == 0);
  assert(zoneIndexAt(400, 240, 800, 480) == 4);
  assert(zoneIndexAt(799, 479, 800, 480) == 8);

  // Boox Picco-style one-handed left preset: only left column active, others NoAction.
  applyPreset(zones, Preset::OneHandLeft);
  assert(actionAtPoint(zones, 50, 100, 480, 800) == Action::PrevPage);
  assert(actionAtPoint(zones, 50, 400, 480, 800) == Action::ReaderMenu);
  assert(actionAtPoint(zones, 50, 700, 480, 800) == Action::NextPage);
  assert(actionAtPoint(zones, 240, 400, 480, 800) == Action::NoAction);
  assert(actionAtPoint(zones, 400, 400, 480, 800) == Action::NoAction);

  // RTL / invertPageDirection swaps page turns and chapter skips, keeps menu fixed.
  assert(actionAtPoint(zones, 50, 100, 480, 800, true) == Action::NextPage);
  assert(actionAtPoint(zones, 50, 700, 480, 800, true) == Action::PrevPage);
  assert(actionAtPoint(zones, 50, 400, 480, 800, true) == Action::ReaderMenu);

  zones[4] = static_cast<uint8_t>(Action::NextChapter);
  assert(actionAtPoint(zones, 240, 400, 480, 800, true) == Action::PrevChapter);
  zones[4] = static_cast<uint8_t>(Action::PrevChapter);
  assert(actionAtPoint(zones, 240, 400, 480, 800, true) == Action::NextChapter);

  // Out-of-range action normalizes safely to NoAction.
  assert(normalizeAction(255) == static_cast<uint8_t>(Action::NoAction));
  zones[0] = 255;
  assert(actionAtPoint(zones, 10, 10, 480, 800) == Action::NoAction);

  // ClearAll leaves all 9 zones as NoAction.
  applyPreset(zones, Preset::ClearAll);
  for (int i = 0; i < kZoneCount; ++i) {
    assert(zones[i] == static_cast<uint8_t>(Action::NoAction));
  }

  // TapAnywhere sets all 9 zones to NextPage (Kobalt-style tap anywhere + swipe back).
  applyPreset(zones, Preset::TapAnywhere);
  for (int i = 0; i < kZoneCount; ++i) {
    assert(zones[i] == static_cast<uint8_t>(Action::NextPage));
  }
  assert(actionAtPoint(zones, 10, 10, 480, 800) == Action::NextPage);
  assert(actionAtPoint(zones, 240, 400, 480, 800) == Action::NextPage);
  assert(actionAtPoint(zones, 470, 790, 480, 800) == Action::NextPage);

  std::puts("Touch Zone 3x3 grid, presets, inversion, and bounds checks passed");
}
