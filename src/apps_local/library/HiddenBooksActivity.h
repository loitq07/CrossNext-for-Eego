#pragma once

#include <string>
#include <vector>

#include "activities/UiListActivity.h"

namespace libraryui {

class HiddenBooksActivity final : public UiListActivity {
 public:
  HiddenBooksActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  void onEnter() override;

 protected:
  int listCount() const override;
  const char* headerTitle() const override;
  void buildScreen(UiScreen& screen) override;
  void activateIndex(int index) override;
  void drawChrome() override;
  void drawFooter() override;

 private:
  struct RowEntry {
    std::string rawEntry;
    std::string title;
    std::string parent;
    bool isFolder = false;
  };

  void loadEntries();
  bool hasShowAllRow() const { return entries_.size() > 1; }
  static RowEntry makeRowEntry(const std::string& raw);
  static void provideRow(void* ctx, uint16_t index, freeink::ui::ListItem& item);

  std::vector<RowEntry> entries_;
  bool unicodeNames_ = false;
};

}  // namespace libraryui
