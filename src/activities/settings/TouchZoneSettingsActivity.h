#pragma once

#include "activities/Activity.h"
#include "apps_local/readertext/TouchZone.h"
#include "components/OptionPopup.h"
#include "components/UiAppHost.h"

class TouchZoneSettingsActivity final : public Activity, private UiAppHost {
 public:
  TouchZoneSettingsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  void onEnter() override;
  void loop() override;
  void render(RenderLock&&) override;
  bool allowsRemoteControl() const override { return true; }

 private:
  static constexpr int kItemCount = touchzone::kZoneCount + 2;
  static constexpr freeink::ui::ActionId ACTION_ZONE = 1;
  static constexpr freeink::ui::ActionId ACTION_TOGGLE = 2;
  static constexpr freeink::ui::ActionId ACTION_PRESET = 3;

  OptionPopup optionPopup;
  int focusIndex = 0;
  bool buttonFocus = false;
  char toggleLabel[64]{};
  char zoneHeadline[64]{};

  static void screenTrampoline(UiScreen& screen, void* user);
  static void onAction(const freeink::ui::ActionEvent& event, void* user);

  void buildScreen(UiScreen& screen);
  void activateItem(int index);
  void openZonePicker(int zoneIndex);
  void openPresetPicker();
  void toggleEnabled();
};
