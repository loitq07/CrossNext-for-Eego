// Ported & upgraded from Sticky Tiempo / Weather (https://github.com/estebangel-crypto/sticky-weather)
// Copyright (c) 2026 estebangel-crypto — MIT License
#include "WeatherActivity.h"

#include <Arduino.h>
#include <EnvironmentSensor.h>
#include <HalClock.h>
#include <HalStorage.h>
#include <I18n.h>
#include <WiFi.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <variant>
#include <vector>

#include "../../CrossPointSettings.h"
#include "../../HapticFeedback.h"
#include "../../MappedInputManager.h"
#include "../../activities/network/WifiSelectionActivity.h"
#include "../../activities/util/KeyboardEntryActivity.h"
#include "../../network/HttpDownloader.h"
#include "../../util/TemperatureUnit.h"
#include "../Shelf.h"
#include "../ui/PixelMenuTheme.h"
#include "../ui/ToyboxFonts.h"
#include "WeatherIcons.h"
#include "WeatherModel.h"

namespace {

constexpr char kTag[] = "StickyWeather";
constexpr char kConfigPath[] = "/.crosspoint/weather_cfg.json";
constexpr char kLegacyCachePath[] = "/.crosspoint/weather.json";
constexpr int kW = 480;
constexpr int kH = 800;
constexpr int kMargin = 16;
constexpr int kContentW = kW - kMargin * 2;  // 448
constexpr int kCitiesPerPage = 7;

enum class View : uint8_t { Main = 0, CityList = 1, SearchResults = 2 };
enum class ForecastTab : uint8_t { FiveDay = 0, Hourly = 1 };

bool isVi() {
  return I18N.getLanguage() == Language::VI ||
         (!I18N.hasLanguagePack() && SETTINGS.language == static_cast<uint8_t>(Language::VI));
}

const char* wtr(const char* en, const char* vi) { return isVi() ? vi : en; }

const char* wmoLabel(int code) {
  if (code == 0) return tr(STR_WEATHER_CLEAR);
  if (code <= 3) return tr(STR_WEATHER_PARTLY_CLOUDY);
  if (code == 45 || code == 48) return tr(STR_WEATHER_FOGGY);
  if (code >= 51 && code <= 67) return tr(STR_WEATHER_RAIN);
  if (code >= 71 && code <= 77) return tr(STR_WEATHER_SNOW);
  if (code >= 80 && code <= 82) return tr(STR_WEATHER_SHOWERS);
  if (code >= 95) return tr(STR_WEATHER_THUNDERSTORM);
  return tr(STR_WEATHER_CLOUDY);
}

bool inRect(int px, int py, int x, int y, int w, int h) {
  return px >= x && px < x + w && py >= y && py < y + h;
}

// Draws text horizontally & vertically centered inside (bx, by, bw, bh) using real ink bounds.
void drawTextCenteredInBox(const GfxRenderer& r, int fontId, int bx, int by, int bw, int bh, const char* text,
                           bool black) {
  if (!text || !*text) return;
  const auto b = r.getTextBounds(fontId, text);
  const int tx = bx + (bw - b.width) / 2 - b.left;
  const int ty = by + (bh - b.height) / 2 - b.top;
  r.drawText(fontId, tx, ty, text, black);
}

// Draws text with ink top at `inkTopY`, vertically centered when `boxH > 0`.
void drawTextInkTop(const GfxRenderer& r, int fontId, int x, int inkTopY, const char* text, bool black) {
  if (!text || !*text) return;
  const auto b = r.getTextBounds(fontId, text);
  r.drawText(fontId, x - b.left, inkTopY - b.top, text, black);
}

void drawTextVertCentered(const GfxRenderer& r, int fontId, int x, int by, int bh, const char* text, bool black) {
  if (!text || !*text) return;
  const auto b = r.getTextBounds(fontId, text);
  const int ty = by + (bh - b.height) / 2 - b.top;
  r.drawText(fontId, x - b.left, ty, text, black);
}

void drawTextRightVertCentered(const GfxRenderer& r, int fontId, int rightX, int by, int bh, const char* text,
                               bool black) {
  if (!text || !*text) return;
  const auto b = r.getTextBounds(fontId, text);
  const int tx = rightX - b.width - b.left;
  const int ty = by + (bh - b.height) / 2 - b.top;
  r.drawText(fontId, tx, ty, text, black);
}

std::string cityCachePath(const weather_model::CityEntry& city) {
  char buf[64];
  std::snprintf(buf, sizeof(buf), "/.crosspoint/w_%08x.json",
                static_cast<unsigned>(weather_model::cityCacheKey(city)));
  return std::string(buf);
}

const char* uvLevelLabel(float uv) {
  if (uv < 3.0f) return wtr("Low", "Thấp");
  if (uv < 6.0f) return wtr("Mod", "TB");
  if (uv < 8.0f) return wtr("High", "Cao");
  if (uv < 11.0f) return wtr("V.High", "Rất cao");
  return wtr("Extreme", "Cực cao");
}

}  // namespace

struct WeatherActivity::Impl {
  std::vector<weather_model::CityEntry> cities;
  int cityIdx = 0;
  weather_model::WeatherData weather;

  View view = View::Main;
  ForecastTab tab = ForecastTab::FiveDay;
  int cityPage = 0;

  std::string searchQuery;
  std::vector<weather_model::CityEntry> searchResults;
  char searchStatus[96]{};

  char statusMsg[96]{};
  bool pendingFetch = false;
  bool pendingSearch = false;
  bool fullRefresh = true;

  freeink::EnvironmentSensor env;
  bool envOk = false;
  float roomT = 0.0f;
  float roomH = 0.0f;

  Impl() {
    cities = weather_model::defaultCities();
    std::snprintf(statusMsg, sizeof(statusMsg), "%s", tr(STR_WEATHER_TAP_REFRESH));
  }

  const weather_model::CityEntry& activeCity() const {
    const int idx = std::clamp(cityIdx, 0, static_cast<int>(cities.size()) - 1);
    return cities[idx];
  }

  float dispTemp(float c) const { return tempunit::fromCelsius(c); }
  char unitChar() const { return tempunit::symbol(); }

  void loadConfig() {
    std::string raw;
    if (Storage.readFileToString(kTag, kConfigPath, 8192, raw)) {
      std::vector<weather_model::CityEntry> loaded;
      int idx = 0;
      if (weather_model::deserializeConfig(raw, loaded, idx)) {
        cities = std::move(loaded);
        cityIdx = idx;
      }
    }
  }

  void saveConfig() const {
    if (!Storage.ready()) return;
    Storage.ensureDirectoryExists("/.crosspoint");
    const std::string json = weather_model::serializeConfig(cities, cityIdx);
    HalFile f;
    if (Storage.openFileForWrite(kTag, kConfigPath, f)) {
      f.write(reinterpret_cast<const uint8_t*>(json.data()), json.size());
      f.close();
    }
  }

  void loadCache() {
    weather = {};
    const std::string path = cityCachePath(activeCity());
    std::string raw;
    if (Storage.readFileToString(kTag, path.c_str(), 24576, raw) && weather_model::parseForecastJson(raw, weather)) {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s", tr(STR_WEATHER_CACHED_HINT));
      return;
    }
    // Fallback to legacy cache if present for city 0..9 migration
    if (Storage.readFileToString(kTag, kLegacyCachePath, 24576, raw) &&
        weather_model::parseForecastJson(raw, weather)) {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s", tr(STR_WEATHER_CACHED_HINT));
      return;
    }
    std::snprintf(statusMsg, sizeof(statusMsg), "%s",
                  WiFi.status() == WL_CONNECTED ? wtr("Tap Refresh to load", "Nhấn Làm mới để tải")
                                                : tr(STR_WEATHER_WIFI_OFFLINE));
  }

  bool fetchLive() {
    if (WiFi.status() != WL_CONNECTED) {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s", tr(STR_WEATHER_WIFI_OFFLINE));
      return false;
    }
    const auto& c = activeCity();
    char url[384];
    std::snprintf(url, sizeof(url),
                  "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
                  "&current=temperature_2m,relative_humidity_2m,apparent_temperature,is_day,"
                  "weather_code,wind_speed_10m,surface_pressure"
                  "&hourly=temperature_2m,weather_code,precipitation_probability"
                  "&daily=weather_code,temperature_2m_max,temperature_2m_min,"
                  "precipitation_probability_max,uv_index_max,sunrise,sunset"
                  "&timezone=auto&forecast_days=5&forecast_hours=24",
                  c.lat, c.lon);
    std::string body;
    if (!HttpDownloader::fetchUrl(url, body) || !weather_model::parseForecastJson(body, weather)) {
      std::snprintf(statusMsg, sizeof(statusMsg), tr(STR_WEATHER_FETCH_FAILED), HttpDownloader::lastStatus());
      return false;
    }
    if (Storage.ready()) {
      Storage.ensureDirectoryExists("/.crosspoint");
      const std::string path = cityCachePath(c);
      HalFile f;
      if (Storage.openFileForWrite(kTag, path.c_str(), f)) {
        f.write(reinterpret_cast<const uint8_t*>(body.data()), body.size());
        f.close();
      }
    }
    if (weather.observedTime[0]) {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s · %s", weather.observedTime, tr(STR_WEATHER_UPDATED));
    } else {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s", tr(STR_WEATHER_UPDATED));
    }
    return true;
  }

  bool fetchSearch() {
    searchResults.clear();
    if (WiFi.status() != WL_CONNECTED) {
      std::snprintf(searchStatus, sizeof(searchStatus), "%s", tr(STR_WEATHER_WIFI_OFFLINE));
      return false;
    }
    const std::string encoded = weather_model::urlEncode(searchQuery);
    char url[256];
    std::snprintf(url, sizeof(url),
                  "https://geocoding-api.open-meteo.com/v1/search?name=%s&count=5&language=%s&format=json",
                  encoded.c_str(), isVi() ? "vi" : "en");
    std::string body;
    if (!HttpDownloader::fetchUrl(url, body) || !weather_model::parseGeocodingJson(body, searchResults)) {
      std::snprintf(searchStatus, sizeof(searchStatus), tr(STR_WEATHER_FETCH_FAILED), HttpDownloader::lastStatus());
      return false;
    }
    if (searchResults.empty()) {
      std::snprintf(searchStatus, sizeof(searchStatus), "%s",
                    wtr("No matching cities found", "Không tìm thấy thành phố nào"));
    } else {
      searchStatus[0] = '\0';
    }
    return true;
  }

  void selectCity(int idx, bool queueFetch) {
    if (cities.empty()) return;
    cityIdx = ((idx % static_cast<int>(cities.size())) + static_cast<int>(cities.size())) %
              static_cast<int>(cities.size());
    saveConfig();
    loadCache();
    if (queueFetch && WiFi.status() == WL_CONNECTED) {
      std::snprintf(statusMsg, sizeof(statusMsg), "%s", wtr("Updating...", "Đang cập nhật..."));
      pendingFetch = true;
    }
  }

  void addOrSelectSearchResult(const weather_model::CityEntry& entry) {
    for (size_t i = 0; i < cities.size(); ++i) {
      if (std::fabs(cities[i].lat - entry.lat) < 0.05 && std::fabs(cities[i].lon - entry.lon) < 0.05) {
        selectCity(static_cast<int>(i), true);
        return;
      }
    }
    if (static_cast<int>(cities.size()) >= weather_model::kMaxCities) {
      // Replace the last non-default city if possible, otherwise replace the last slot.
      int dropIdx = static_cast<int>(cities.size()) - 1;
      for (int i = static_cast<int>(cities.size()) - 1; i >= 0; --i) {
        if (!cities[i].isDefault) {
          dropIdx = i;
          break;
        }
      }
      cities.erase(cities.begin() + dropIdx);
    }
    cities.insert(cities.begin(), entry);
    selectCity(0, true);
  }
};

WeatherActivity::WeatherActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
    : Activity("StickyWeather", renderer, mappedInput) {}

WeatherActivity::~WeatherActivity() = default;

std::unique_ptr<Activity> WeatherActivity::create(GfxRenderer& renderer, MappedInputManager& mappedInput) {
  return std::unique_ptr<Activity>(new (std::nothrow) WeatherActivity(renderer, mappedInput));
}

bool WeatherActivity::skipLoopDelay() { return impl_ && (impl_->pendingFetch || impl_->pendingSearch); }

void WeatherActivity::onEnter() {
  Activity::onEnter();
  savedOrientation_ = renderer.getOrientation();
  renderer.setOrientation(GfxRenderer::Portrait);
  toybox::ensureFonts(renderer);

  impl_.reset(new Impl());
  impl_->loadConfig();
  impl_->envOk = impl_->env.begin();
  if (impl_->envOk) impl_->env.read(impl_->roomT, impl_->roomH);
  impl_->loadCache();
  if (WiFi.status() == WL_CONNECTED) {
    std::snprintf(impl_->statusMsg, sizeof(impl_->statusMsg), "%s",
                  wtr("Updating...", "Đang cập nhật..."));
    impl_->pendingFetch = true;
  }
  requestUpdate();
}

void WeatherActivity::onExit() {
  impl_.reset();
  renderer.setOrientation(savedOrientation_);
  Activity::onExit();
}

void WeatherActivity::loop() {
  if (!impl_) return;

  if (impl_->pendingFetch) {
    impl_->pendingFetch = false;
    if (impl_->envOk) impl_->env.read(impl_->roomT, impl_->roomH);
    impl_->fetchLive();
    impl_->fullRefresh = true;
    requestUpdate();
    return;
  }

  if (impl_->pendingSearch) {
    impl_->pendingSearch = false;
    impl_->fetchSearch();
    impl_->fullRefresh = true;
    requestUpdate();
    return;
  }

  auto openSearchKeyboard = [this]() {
    auto kb = makeUniqueNoThrow<KeyboardEntryActivity>(
        renderer, mappedInput, wtr("Search City", "Tìm thành phố"), impl_->searchQuery, 48);
    if (!kb) return;
    startActivityForResult(std::move(kb), [this](const ActivityResult& result) {
      if (!impl_ || result.isCancelled) return;
      const auto& typed = std::get<KeyboardResult>(result.data).text;
      if (typed.empty()) return;
      impl_->searchQuery = typed;
      impl_->searchResults.clear();
      std::snprintf(impl_->searchStatus, sizeof(impl_->searchStatus), "%s",
                    wtr("Searching...", "Đang tìm kiếm..."));
      impl_->view = View::SearchResults;
      impl_->pendingSearch = true;
      impl_->fullRefresh = true;
      requestUpdate();
    });
  };

  auto openWifi = [this]() {
    auto wifi = makeUniqueNoThrow<WifiSelectionActivity>(renderer, mappedInput);
    if (!wifi) return;
    startActivityForResult(std::move(wifi), [this](const ActivityResult&) {
      if (!impl_) return;
      if (impl_->view == View::SearchResults && !impl_->searchQuery.empty()) {
        impl_->pendingSearch = true;
      } else {
        impl_->pendingFetch = true;
      }
      impl_->fullRefresh = true;
      requestUpdate();
    });
  };

  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    haptic_feedback::touchAction();
    if (impl_->view != View::Main) {
      impl_->view = View::Main;
      impl_->fullRefresh = true;
      requestUpdate();
    } else {
      shelf::leave(renderer, mappedInput);
    }
    return;
  }

  if (impl_->view == View::Main) {
    if (mappedInput.wasReleased(MappedInputManager::Button::Up)) {
      haptic_feedback::touchAction();
      impl_->selectCity(impl_->cityIdx - 1, true);
      requestUpdate();
      return;
    }
    if (mappedInput.wasReleased(MappedInputManager::Button::Down)) {
      haptic_feedback::touchAction();
      impl_->selectCity(impl_->cityIdx + 1, true);
      requestUpdate();
      return;
    }
    if (mappedInput.wasReleased(MappedInputManager::Button::Left) ||
        mappedInput.wasReleased(MappedInputManager::Button::Right)) {
      haptic_feedback::touchAction();
      impl_->tab = (impl_->tab == ForecastTab::FiveDay) ? ForecastTab::Hourly : ForecastTab::FiveDay;
      requestUpdate();
      return;
    }
    if (mappedInput.wasReleased(MappedInputManager::Button::Confirm)) {
      haptic_feedback::touchAction();
      std::snprintf(impl_->statusMsg, sizeof(impl_->statusMsg), "%s",
                    wtr("Updating...", "Đang cập nhật..."));
      impl_->pendingFetch = true;
      requestUpdate();
      return;
    }
  } else if (impl_->view == View::CityList) {
    const int totalPages = std::max(1, (static_cast<int>(impl_->cities.size()) + kCitiesPerPage - 1) / kCitiesPerPage);
    if (mappedInput.wasReleased(MappedInputManager::Button::Left) ||
        mappedInput.wasReleased(MappedInputManager::Button::Up)) {
      if (totalPages > 1) {
        haptic_feedback::touchAction();
        impl_->cityPage = (impl_->cityPage + totalPages - 1) % totalPages;
        requestUpdate();
      }
      return;
    }
    if (mappedInput.wasReleased(MappedInputManager::Button::Right) ||
        mappedInput.wasReleased(MappedInputManager::Button::Down)) {
      if (totalPages > 1) {
        haptic_feedback::touchAction();
        impl_->cityPage = (impl_->cityPage + 1) % totalPages;
        requestUpdate();
      }
      return;
    }
  }

  int tx = 0, ty = 0;
  if (!mappedInput.wasScreenTapped(tx, ty)) return;

  // Header back tap
  if (inRect(tx, ty, 0, 0, 100, 72)) {
    haptic_feedback::touchAction();
    if (impl_->view != View::Main) {
      impl_->view = View::Main;
      impl_->fullRefresh = true;
      requestUpdate();
    } else {
      shelf::leave(renderer, mappedInput);
    }
    return;
  }

  if (impl_->view == View::CityList) {
    // Search any city button: (16, 80, 448, 48)
    if (inRect(tx, ty, kMargin, 80, kContentW, 48)) {
      haptic_feedback::touchAction();
      openSearchKeyboard();
      return;
    }
    // City rows
    const int start = impl_->cityPage * kCitiesPerPage;
    for (int i = 0; i < kCitiesPerPage && start + i < static_cast<int>(impl_->cities.size()); ++i) {
      const int idx = start + i;
      const int ry = 138 + i * 74;
      if (inRect(tx, ty, kMargin, ry, kContentW, 66)) {
        haptic_feedback::touchAction();
        if (impl_->cities.size() > 1 && inRect(tx, ty, kW - kMargin - 52, ry + 6, 48, 54)) {
          impl_->cities.erase(impl_->cities.begin() + idx);
          if (impl_->cityIdx >= static_cast<int>(impl_->cities.size())) {
            impl_->cityIdx = static_cast<int>(impl_->cities.size()) - 1;
          } else if (idx < impl_->cityIdx) {
            impl_->cityIdx--;
          }
          const int pagesAfter =
              std::max(1, (static_cast<int>(impl_->cities.size()) + kCitiesPerPage - 1) / kCitiesPerPage);
          impl_->cityPage = std::clamp(impl_->cityPage, 0, pagesAfter - 1);
          impl_->saveConfig();
          impl_->loadCache();
          requestUpdate();
          return;
        }
        impl_->selectCity(idx, true);
        impl_->view = View::Main;
        impl_->fullRefresh = true;
        requestUpdate();
        return;
      }
    }
    // Bottom bar in CityList
    const int totalPages = std::max(1, (static_cast<int>(impl_->cities.size()) + kCitiesPerPage - 1) / kCitiesPerPage);
    if (totalPages > 1 && inRect(tx, ty, 16, 720, 110, 62)) {
      haptic_feedback::touchAction();
      impl_->cityPage = (impl_->cityPage + totalPages - 1) % totalPages;
      requestUpdate();
    } else if (totalPages > 1 && inRect(tx, ty, 354, 720, 110, 62)) {
      haptic_feedback::touchAction();
      impl_->cityPage = (impl_->cityPage + 1) % totalPages;
      requestUpdate();
    } else if (inRect(tx, ty, 136, 720, 208, 62)) {
      haptic_feedback::touchAction();
      impl_->view = View::Main;
      impl_->fullRefresh = true;
      requestUpdate();
    }
    return;
  }

  if (impl_->view == View::SearchResults) {
    if (inRect(tx, ty, kMargin, 80, kContentW, 48)) {
      haptic_feedback::touchAction();
      openSearchKeyboard();
      return;
    }
    for (size_t i = 0; i < impl_->searchResults.size(); ++i) {
      const int ry = 140 + static_cast<int>(i) * 84;
      if (inRect(tx, ty, kMargin, ry, kContentW, 74)) {
        haptic_feedback::touchAction();
        impl_->addOrSelectSearchResult(impl_->searchResults[i]);
        impl_->view = View::Main;
        impl_->fullRefresh = true;
        requestUpdate();
        return;
      }
    }
    if (inRect(tx, ty, 16, 720, 142, 62)) {
      haptic_feedback::touchAction();
      impl_->view = View::Main;
      impl_->fullRefresh = true;
      requestUpdate();
    } else if (inRect(tx, ty, 169, 720, 142, 62)) {
      haptic_feedback::touchAction();
      openWifi();
    } else if (inRect(tx, ty, 322, 720, 142, 62)) {
      haptic_feedback::touchAction();
      openSearchKeyboard();
    }
    return;
  }

  // Main View hit testing
  if (inRect(tx, ty, 16, 80, 50, 46)) {
    haptic_feedback::touchAction();
    impl_->selectCity(impl_->cityIdx - 1, true);
    requestUpdate();
  } else if (inRect(tx, ty, 74, 80, 278, 46)) {
    haptic_feedback::touchAction();
    impl_->cityPage = impl_->cityIdx / kCitiesPerPage;
    impl_->view = View::CityList;
    impl_->fullRefresh = true;
    requestUpdate();
  } else if (inRect(tx, ty, 360, 80, 46, 46)) {
    haptic_feedback::touchAction();
    openSearchKeyboard();
  } else if (inRect(tx, ty, 414, 80, 50, 46)) {
    haptic_feedback::touchAction();
    impl_->selectCity(impl_->cityIdx + 1, true);
    requestUpdate();
  } else if (inRect(tx, ty, 16, 366, 220, 38)) {
    if (impl_->tab != ForecastTab::FiveDay) {
      haptic_feedback::touchAction();
      impl_->tab = ForecastTab::FiveDay;
      requestUpdate();
    }
  } else if (inRect(tx, ty, 244, 366, 220, 38)) {
    if (impl_->tab != ForecastTab::Hourly) {
      haptic_feedback::touchAction();
      impl_->tab = ForecastTab::Hourly;
      requestUpdate();
    }
  } else if (inRect(tx, ty, 16, 720, 142, 62)) {
    SETTINGS.temperatureUnit =
        tempunit::fahrenheit() ? CrossPointSettings::TEMP_CELSIUS : CrossPointSettings::TEMP_FAHRENHEIT;
    SETTINGS.saveToFile();
    haptic_feedback::touchAction();
    requestUpdate();
  } else if (inRect(tx, ty, 169, 720, 142, 62)) {
    haptic_feedback::touchAction();
    openWifi();
  } else if (inRect(tx, ty, 322, 720, 142, 62)) {
    haptic_feedback::touchAction();
    std::snprintf(impl_->statusMsg, sizeof(impl_->statusMsg), "%s",
                  wtr("Updating...", "Đang cập nhật..."));
    impl_->pendingFetch = true;
    requestUpdate();
  }
}

void WeatherActivity::render(RenderLock&&) {
  if (!impl_) return;
  renderer.clearScreen();

  if (impl_->view == View::CityList) {
    pixelui::drawHeader(renderer, wtr("SELECT CITY", "CHỌN THÀNH PHỐ"), false);

    // Search trigger bar
    renderer.drawRoundedRect(kMargin, 80, kContentW, 48, 2, 8, true);
    weather_icons::drawSearchMagnifier(renderer, kMargin + 26, 104, 24, true);
    drawTextVertCentered(renderer, toybox::kButtonFontId, kMargin + 50, 80, 48,
                         wtr("Search any city worldwide...", "Tìm bất kỳ thành phố nào..."),
                         true);

    const int start = impl_->cityPage * kCitiesPerPage;
    const int totalPages = std::max(1, (static_cast<int>(impl_->cities.size()) + kCitiesPerPage - 1) / kCitiesPerPage);

    for (int i = 0; i < kCitiesPerPage && start + i < static_cast<int>(impl_->cities.size()); ++i) {
      const int idx = start + i;
      const auto& c = impl_->cities[idx];
      const int ry = 138 + i * 74;
      const bool active = (idx == impl_->cityIdx);
      if (active) {
        renderer.fillRoundedRect(kMargin, ry, kContentW, 66, 10, Black);
      } else {
        renderer.drawRoundedRect(kMargin, ry, kContentW, 66, 1, 10, true);
      }

      const int nameMaxW = impl_->cities.size() > 1 ? 350 : 410;
      const std::string title = renderer.truncatedText(toybox::kUiFontId, c.name, nameMaxW);
      drawTextInkTop(renderer, toybox::kUiFontId, kMargin + 16, ry + 11, title.c_str(), !active);

      char sub[96];
      if (c.subtitle[0]) {
        std::snprintf(sub, sizeof(sub), "%s  (%.2f, %.2f)", c.subtitle, c.lat, c.lon);
      } else {
        std::snprintf(sub, sizeof(sub), "%.2f, %.2f", c.lat, c.lon);
      }
      const std::string subCut = renderer.truncatedText(toybox::kTileFontId, sub, nameMaxW);
      drawTextInkTop(renderer, toybox::kTileFontId, kMargin + 16, ry + 42, subCut.c_str(), !active);

      if (impl_->cities.size() > 1) {
        const int dx = kW - kMargin - 50;
        const int dy = ry + 11;
        renderer.drawRoundedRect(dx, dy, 40, 44, 1, 6, !active);
        drawTextCenteredInBox(renderer, toybox::kButtonFontId, dx, dy, 40, 44, "X", !active);
      }
    }

    if (totalPages > 1) {
      renderer.drawRoundedRect(16, 720, 110, 62, 2, 10, true);
      drawTextCenteredInBox(renderer, toybox::kButtonFontId, 16, 720, 110, 62, "<", true);
      renderer.drawRoundedRect(354, 720, 110, 62, 2, 10, true);
      drawTextCenteredInBox(renderer, toybox::kButtonFontId, 354, 720, 110, 62, ">", true);
    }
    renderer.fillRoundedRect(136, 720, 208, 62, 10, Black);
    drawTextCenteredInBox(renderer, toybox::kButtonFontId, 136, 720, 208, 62, wtr("BACK", "QUAY LẠI"), false);

    renderer.displayBuffer(impl_->fullRefresh ? HalDisplay::FULL_REFRESH : HalDisplay::FAST_REFRESH);
    impl_->fullRefresh = false;
    return;
  }

  if (impl_->view == View::SearchResults) {
    pixelui::drawHeader(renderer, wtr("SEARCH CITY", "TÌM THÀNH PHỐ"), false);

    renderer.drawRoundedRect(kMargin, 80, kContentW, 48, 2, 8, true);
    weather_icons::drawSearchMagnifier(renderer, kMargin + 26, 104, 24, true);
    const std::string qCut = renderer.truncatedText(toybox::kUiFontId, impl_->searchQuery.c_str(), 360);
    drawTextVertCentered(renderer, toybox::kUiFontId, kMargin + 50, 80, 48, qCut.c_str(), true);

    if (impl_->searchResults.empty()) {
      renderer.drawRoundedRect(kMargin, 160, kContentW, 140, 1, 10, true);
      const std::string msg = renderer.truncatedText(toybox::kButtonFontId, impl_->searchStatus, 410);
      drawTextCenteredInBox(renderer, toybox::kButtonFontId, kMargin, 160, kContentW, 140, msg.c_str(), true);
    } else {
      for (size_t i = 0; i < impl_->searchResults.size(); ++i) {
        const auto& r = impl_->searchResults[i];
        const int ry = 140 + static_cast<int>(i) * 84;
        renderer.drawRoundedRect(kMargin, ry, kContentW, 74, 2, 10, true);
        const std::string nameCut = renderer.truncatedText(toybox::kUiFontId, r.name, 412);
        drawTextInkTop(renderer, toybox::kUiFontId, kMargin + 16, ry + 12, nameCut.c_str(), true);

        char sub[128];
        if (r.subtitle[0]) {
          std::snprintf(sub, sizeof(sub), "%s  (%.2f, %.2f)", r.subtitle, r.lat, r.lon);
        } else {
          std::snprintf(sub, sizeof(sub), "%.2f, %.2f", r.lat, r.lon);
        }
        const std::string subCut = renderer.truncatedText(toybox::kTileFontId, sub, 412);
        drawTextInkTop(renderer, toybox::kTileFontId, kMargin + 16, ry + 45, subCut.c_str(), true);
      }
    }

    renderer.drawRoundedRect(16, 720, 142, 62, 2, 10, true);
    drawTextCenteredInBox(renderer, toybox::kButtonFontId, 16, 720, 142, 62, wtr("BACK", "QUAY LẠI"), true);
    renderer.drawRoundedRect(169, 720, 142, 62, 2, 10, true);
    drawTextCenteredInBox(renderer, toybox::kButtonFontId, 169, 720, 142, 62, "WI-FI", true);
    renderer.fillRoundedRect(322, 720, 142, 62, 10, Black);
    drawTextCenteredInBox(renderer, toybox::kButtonFontId, 322, 720, 142, 62, wtr("SEARCH", "TÌM LẠI"), false);

    renderer.displayBuffer(impl_->fullRefresh ? HalDisplay::FULL_REFRESH : HalDisplay::FAST_REFRESH);
    impl_->fullRefresh = false;
    return;
  }

  // ---- View::Main ----
  pixelui::drawHeader(renderer, tr(STR_WEATHER_TITLE), false);

  // 1. City Selector Bar (y = 80..126)
  renderer.drawRoundedRect(16, 80, 50, 46, 2, 8, true);
  drawTextCenteredInBox(renderer, toybox::kUiFontId, 16, 80, 50, 46, "<", true);

  renderer.drawRoundedRect(74, 80, 278, 46, 2, 8, true);
  const auto& city = impl_->activeCity();
  const std::string cityLabel = renderer.truncatedText(toybox::kUiFontId, city.name, 234);
  drawTextCenteredInBox(renderer, toybox::kUiFontId, 74, 80, 258, 46, cityLabel.c_str(), true);
  drawTextCenteredInBox(renderer, toybox::kTileFontId, 328, 80, 20, 46, "v", true);

  renderer.drawRoundedRect(360, 80, 46, 46, 2, 8, true);
  weather_icons::drawSearchMagnifier(renderer, 383, 103, 22, true);

  renderer.drawRoundedRect(414, 80, 50, 46, 2, 8, true);
  drawTextCenteredInBox(renderer, toybox::kUiFontId, 414, 80, 50, 46, ">", true);

  // 2. Hero Weather Card (y = 136..314, h = 178)
  renderer.fillRoundedRect(16, 136, kContentW, 178, 12, Black);
  char b[112];
  const auto& wd = impl_->weather;

  if (wd.hasData) {
    // Big temperature number with kLargeFontId (60px tall, crisp, never overlaps)
    std::snprintf(b, sizeof(b), "%.1f", static_cast<double>(impl_->dispTemp(wd.tempC)));
    const auto tb = renderer.getTextBounds(toybox::kLargeFontId, b);
    const int tempX = 34;
    const int tempTopY = 152;
    renderer.drawText(toybox::kLargeFontId, tempX - tb.left, tempTopY - tb.top, b, false);

    // Superscript degree + unit in kUiFontId (has U+00B0 degree sign!)
    char unitBuf[8];
    std::snprintf(unitBuf, sizeof(unitBuf), "°%c", impl_->unitChar());
    drawTextInkTop(renderer, toybox::kUiFontId, tempX + tb.width + 6, tempTopY + 2, unitBuf, false);

    // Weather condition text safely below temperature (tempTopY + 60 = 212 -> gap 16px -> 228)
    const std::string cond = renderer.truncatedText(toybox::kUiFontId, wmoLabel(wd.wcode), 300);
    drawTextInkTop(renderer, toybox::kUiFontId, 34, 228, cond.c_str(), false);

    // Vector weather icon on top-right of Hero Card
    weather_icons::drawWeatherIcon(renderer, wd.wcode, wd.isDay, 400, 198, 76, false);

    // Subtle divider & bottom metrics line
    renderer.drawLine(32, 268, 448, 268, false);
    std::snprintf(b, sizeof(b), "%s %.1f°%c  |  %d%% %s  |  %.0f km/h", wtr("Feels", "Cảm giác"),
                  static_cast<double>(impl_->dispTemp(wd.feelsC)), impl_->unitChar(), wd.hum, wtr("RH", "ẩm"),
                  static_cast<double>(wd.windKmh));
    const std::string metrics = renderer.truncatedText(toybox::kButtonFontId, b, 416);
    drawTextVertCentered(renderer, toybox::kButtonFontId, 34, 272, 38, metrics.c_str(), false);
  } else {
    const std::string msg = renderer.truncatedText(toybox::kUiFontId, impl_->statusMsg, 408);
    drawTextCenteredInBox(renderer, toybox::kUiFontId, 28, 152, kContentW - 24, 146, msg.c_str(), false);
  }

  // 3. Room Sensor + Status Strip (y = 322..358)
  renderer.drawRoundedRect(16, 322, kContentW, 36, 1, 8, true);
  int leftUsed = 0;
  if (impl_->envOk) {
    std::snprintf(b, sizeof(b), "%s: %.1f°%c · %.0f%%", wtr("Room", "Phòng"),
                  static_cast<double>(impl_->dispTemp(impl_->roomT)), impl_->unitChar(),
                  static_cast<double>(impl_->roomH));
    const std::string roomStr = renderer.truncatedText(toybox::kTileFontId, b, 210);
    drawTextVertCentered(renderer, toybox::kTileFontId, 28, 322, 36, roomStr.c_str(), true);
    leftUsed = renderer.getTextWidth(toybox::kTileFontId, roomStr.c_str()) + 20;
  }
  const int statusMaxW = std::max(120, kContentW - 24 - leftUsed);
  const std::string statusCut = renderer.truncatedText(toybox::kTileFontId, impl_->statusMsg, statusMaxW);
  drawTextRightVertCentered(renderer, toybox::kTileFontId, 452, 322, 36, statusCut.c_str(), true);

  // 4. View Tabs (y = 366..404)
  const bool fiveDay = (impl_->tab == ForecastTab::FiveDay);
  if (fiveDay) {
    renderer.fillRoundedRect(16, 366, 220, 38, 8, Black);
    renderer.drawRoundedRect(244, 366, 220, 38, 2, 8, true);
  } else {
    renderer.drawRoundedRect(16, 366, 220, 38, 2, 8, true);
    renderer.fillRoundedRect(244, 366, 220, 38, 8, Black);
  }
  drawTextCenteredInBox(renderer, toybox::kButtonFontId, 16, 366, 220, 38,
                        wtr("5-DAY FORECAST", "DỰ BÁO 5 NGÀY"), !fiveDay);
  drawTextCenteredInBox(renderer, toybox::kButtonFontId, 244, 366, 220, 38,
                        wtr("24H & DETAILS", "24 GIỜ & CHI TIẾT"), fiveDay);

  // 5. Forecast / Hourly Content Area (y = 414..708)
  if (!wd.hasData) {
    renderer.drawRoundedRect(16, 414, kContentW, 294, 1, 10, true);
    drawTextCenteredInBox(renderer, toybox::kButtonFontId, 32, 414, kContentW - 32, 294,
                          wtr("Connect Wi-Fi and tap Refresh", "Kết nối Wi-Fi và nhấn Làm mới"),
                          true);
  } else if (fiveDay) {
    // Compute weekly min/max span for proportional temperature range bars
    float weekMin = 1000.0f;
    float weekMax = -1000.0f;
    for (int i = 0; i < wd.dayCount; ++i) {
      weekMin = std::min(weekMin, wd.days[i].tmin);
      weekMax = std::max(weekMax, wd.days[i].tmax);
    }
    const float weekSpan = std::max(1.0f, weekMax - weekMin);

    for (int i = 0; i < wd.dayCount && i < weather_model::kMaxDays; ++i) {
      const int ry = 414 + i * 60;
      const auto& day = wd.days[i];
      renderer.drawRoundedRect(16, ry, kContentW, 54, 1, 8, true);

      // Day label (x = 28..108)
      char dayLbl[24];
      weather_model::formatDayLabel(day.date, i, isVi(), dayLbl, sizeof(dayLbl));
      const std::string dayCut = renderer.truncatedText(toybox::kButtonFontId, dayLbl, 86);
      drawTextVertCentered(renderer, toybox::kButtonFontId, 28, ry, 54, dayCut.c_str(), true);

      // Mini weather icon (cx = 130)
      weather_icons::drawWeatherIcon(renderer, day.code, true, 130, ry + 27, 28, true);

      // Condition + rain probability (x = 154..278)
      const std::string condCut = renderer.truncatedText(toybox::kTileFontId, wmoLabel(day.code), 122);
      if (day.precipProb > 0) {
        drawTextInkTop(renderer, toybox::kTileFontId, 154, ry + 11, condCut.c_str(), true);
        weather_icons::drawDroplet(renderer, 159, ry + 36, 10, true);
        std::snprintf(b, sizeof(b), "%d%%", day.precipProb);
        drawTextInkTop(renderer, toybox::kTileFontId, 168, ry + 30, b, true);
      } else {
        drawTextVertCentered(renderer, toybox::kTileFontId, 154, ry, 54, condCut.c_str(), true);
      }

      // Temp range bar (x = 286..348, w = 62)
      constexpr int barX = 286;
      constexpr int barW = 62;
      const int barY = ry + 24;
      renderer.drawRoundedRect(barX, barY, barW, 6, 1, 3, true);
      const int x0 = barX + static_cast<int>(((day.tmin - weekMin) / weekSpan) * (barW - 8));
      const int x1 = barX + static_cast<int>(((day.tmax - weekMin) / weekSpan) * barW);
      const int fillW = std::max(8, std::min(barX + barW - x0, x1 - x0));
      renderer.fillRoundedRect(x0, barY, fillW, 6, 3, Black);

      // Min / Max right-aligned (x = 354..452)
      std::snprintf(b, sizeof(b), "%.0f° / %.0f°", static_cast<double>(impl_->dispTemp(day.tmin)),
                    static_cast<double>(impl_->dispTemp(day.tmax)));
      drawTextRightVertCentered(renderer, toybox::kButtonFontId, 452, ry, 54, b, true);
    }
  } else {
    // Tab 1: 24H Hourly (6 slots x 4h step: +0h, +4h, +8h, +12h, +16h, +20h) + Today Details
    static constexpr int kSlotCount = 6;
    constexpr int colW = 70;
    constexpr int colGap = 5;
    constexpr int startX = 18;
    for (int s = 0; s < kSlotCount; ++s) {
      const int hIdx = s * 4;
      const int cx = startX + s * (colW + colGap);
      renderer.drawRoundedRect(cx, 414, colW, 166, 1, 8, true);
      if (hIdx < wd.hourCount) {
        const auto& hf = wd.hours[hIdx];
        int hr = 12;
        if (hf.time[0]) hr = std::atoi(hf.time);
        const bool slotIsDay = (hr >= 6 && hr < 18);
        drawTextCenteredInBox(renderer, toybox::kTileFontId, cx, 422, colW, 20, hf.time[0] ? hf.time : "--:--", true);
        weather_icons::drawWeatherIcon(renderer, hf.code, slotIsDay, cx + colW / 2, 476, 34, true);

        std::snprintf(b, sizeof(b), "%.0f°", static_cast<double>(impl_->dispTemp(hf.temp)));
        drawTextCenteredInBox(renderer, toybox::kButtonFontId, cx, 508, colW, 28, b, true);

        weather_icons::drawDroplet(renderer, cx + 18, 554, 10, true);
        std::snprintf(b, sizeof(b), "%d%%", hf.precipProb);
        drawTextVertCentered(renderer, toybox::kTileFontId, cx + 26, 542, 24, b, true);
      }
    }

    // Today Details 2x2 Card (y = 590..708, h = 118)
    renderer.drawRoundedRect(16, 590, kContentW, 118, 1, 10, true);
    renderer.drawLine(240, 600, 240, 698, true);
    renderer.drawLine(28, 649, 452, 649, true);

    const auto* today = wd.dayCount > 0 ? &wd.days[0] : nullptr;

    // Top-Left: Sunrise / Sunset
    drawTextInkTop(renderer, toybox::kTileFontId, 30, 600, wtr("SUNRISE / SUNSET", "MẶT TRỜI MỌC / LẶN"),
                   true);
    std::snprintf(b, sizeof(b), "%s - %s", (today && today->sunrise[0]) ? today->sunrise : "--:--",
                  (today && today->sunset[0]) ? today->sunset : "--:--");
    drawTextInkTop(renderer, toybox::kButtonFontId, 30, 620, b, true);

    // Top-Right: Rain Chance
    drawTextInkTop(renderer, toybox::kTileFontId, 254, 600, wtr("RAIN CHANCE", "KHẢ NĂNG MƯA"), true);
    std::snprintf(b, sizeof(b), "%d%%", today ? today->precipProb : 0);
    drawTextInkTop(renderer, toybox::kButtonFontId, 254, 620, b, true);

    // Bottom-Left: UV Max
    drawTextInkTop(renderer, toybox::kTileFontId, 30, 659, wtr("UV INDEX MAX", "CHỈ SỐ UV CAO NHẤT"), true);
    if (today) {
      std::snprintf(b, sizeof(b), "%.1f (%s)", static_cast<double>(today->uvMax), uvLevelLabel(today->uvMax));
    } else {
      std::snprintf(b, sizeof(b), "--");
    }
    drawTextInkTop(renderer, toybox::kButtonFontId, 30, 679, b, true);

    // Bottom-Right: Pressure
    drawTextInkTop(renderer, toybox::kTileFontId, 254, 659, wtr("PRESSURE", "ÁP SUẤT KHÍ QUYỂN"), true);
    if (wd.pressureHpa > 0.0f) {
      std::snprintf(b, sizeof(b), "%.0f hPa", static_cast<double>(wd.pressureHpa));
    } else {
      std::snprintf(b, sizeof(b), "--");
    }
    drawTextInkTop(renderer, toybox::kButtonFontId, 254, 679, b, true);
  }

  // 6. Bottom Action Bar (y = 720..782)
  renderer.drawRoundedRect(16, 720, 142, 62, 2, 10, true);
  std::snprintf(b, sizeof(b), "%s: °%c", wtr("UNIT", "ĐƠN VỊ"), impl_->unitChar());
  drawTextCenteredInBox(renderer, toybox::kButtonFontId, 16, 720, 142, 62, b, true);

  renderer.drawRoundedRect(169, 720, 142, 62, 2, 10, true);
  drawTextCenteredInBox(renderer, toybox::kButtonFontId, 169, 720, 142, 62, "WI-FI", true);

  renderer.fillRoundedRect(322, 720, 142, 62, 10, Black);
  drawTextCenteredInBox(renderer, toybox::kButtonFontId, 322, 720, 142, 62, tr(STR_REFRESH_CAPS), false);

  renderer.displayBuffer(impl_->fullRefresh ? HalDisplay::FULL_REFRESH : HalDisplay::FAST_REFRESH);
  impl_->fullRefresh = false;
}
