#pragma once

#include <ArduinoJson.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace weather_model {

constexpr int kMaxCities = 16;
constexpr int kMaxDays = 5;
constexpr int kMaxHours = 24;
constexpr int kMaxSearchResults = 5;

struct CityEntry {
  char name[48]{};
  char subtitle[64]{};  // e.g. "Vietnam" or "Da Nang City, Vietnam"
  double lat = 0.0;
  double lon = 0.0;
  bool isDefault = false;
};

struct DayForecast {
  char date[16]{};     // "YYYY-MM-DD"
  char sunrise[8]{};   // "HH:MM"
  char sunset[8]{};    // "HH:MM"
  float tmin = 0.0f;
  float tmax = 0.0f;
  int code = 0;
  int precipProb = 0;
  float uvMax = 0.0f;
};

struct HourForecast {
  char time[8]{};  // "HH:MM"
  float temp = 0.0f;
  int code = 0;
  int precipProb = 0;
};

struct WeatherData {
  bool hasData = false;
  float tempC = 0.0f;
  float feelsC = 0.0f;
  int hum = 0;
  float windKmh = 0.0f;
  float pressureHpa = 0.0f;
  int wcode = 0;
  bool isDay = true;
  char observedTime[8]{};  // "HH:MM" from current.time

  DayForecast days[kMaxDays]{};
  int dayCount = 0;

  HourForecast hours[kMaxHours]{};
  int hourCount = 0;
};

inline std::vector<CityEntry> defaultCities() {
  struct Preset {
    const char* name;
    const char* sub;
    double lat;
    double lon;
  };
  static constexpr Preset kPresets[] = {
      {"Ho Chi Minh", "Vietnam", 10.8231, 106.6297},
      {"Hanoi", "Vietnam", 21.0285, 105.8542},
      {"Da Nang", "Vietnam", 16.0544, 108.2022},
      {"Singapore", "Singapore", 1.3521, 103.8198},
      {"Bangkok", "Thailand", 13.7563, 100.5018},
      {"Tokyo", "Japan", 35.6762, 139.6503},
      {"Seoul", "South Korea", 37.5665, 126.9780},
      {"London", "United Kingdom", 51.5074, -0.1278},
      {"Paris", "France", 48.8566, 2.3522},
      {"Berlin", "Germany", 52.5200, 13.4050},
      {"Madrid", "Spain", 40.4168, -3.7038},
      {"New York", "United States", 40.7128, -74.0060},
      {"Sydney", "Australia", -33.8688, 151.2093},
  };
  std::vector<CityEntry> out;
  out.reserve(sizeof(kPresets) / sizeof(kPresets[0]));
  for (const auto& p : kPresets) {
    CityEntry c;
    std::snprintf(c.name, sizeof(c.name), "%s", p.name);
    std::snprintf(c.subtitle, sizeof(c.subtitle), "%s", p.sub);
    c.lat = p.lat;
    c.lon = p.lon;
    c.isDefault = true;
    out.push_back(c);
  }
  return out;
}

inline void extractHhMm(const char* iso, char* out, size_t outSize) {
  if (!out || outSize == 0) return;
  out[0] = '\0';
  if (!iso) return;
  const char* t = std::strchr(iso, 'T');
  if (t && std::strlen(t + 1) >= 5) {
    std::snprintf(out, outSize, "%.5s", t + 1);
  }
}

// Sakamoto's algorithm: returns 0 = Sun, 1 = Mon, ..., 6 = Sat.
inline int weekdayOf(int y, int m, int d) {
  static constexpr int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  if (m < 3) y -= 1;
  return (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d) % 7;
}

inline void formatDayLabel(const char* isoDate, int dayIndex, bool vi, char* out, size_t outSize) {
  if (dayIndex == 0) {
    std::snprintf(out, outSize, "%s", vi ? "Hôm nay" : "Today");
    return;
  }
  int y = 0, m = 0, d = 0;
  if (isoDate && std::sscanf(isoDate, "%d-%d-%d", &y, &m, &d) == 3 && m >= 1 && m <= 12 && d >= 1 && d <= 31) {
    static constexpr const char* kEnWday[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
    static constexpr const char* kViWday[] = {"CN", "T2", "T3", "T4", "T5", "T6", "T7"};
    const int wd = weekdayOf(y, m, d);
    std::snprintf(out, outSize, "%s %02d/%02d", vi ? kViWday[wd] : kEnWday[wd], d, m);
  } else {
    std::snprintf(out, outSize, "%s", isoDate ? isoDate : "");
  }
}

inline std::string urlEncode(const std::string& raw) {
  static constexpr char kHex[] = "0123456789ABCDEF";
  std::string out;
  out.reserve(raw.size() * 3);
  for (unsigned char c : raw) {
    const bool safe = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                      c == '-' || c == '_' || c == '.' || c == '~';
    if (safe) {
      out.push_back(static_cast<char>(c));
    } else if (c == ' ') {
      out.append("%20");
    } else {
      out.push_back('%');
      out.push_back(kHex[(c >> 4) & 0xF]);
      out.push_back(kHex[c & 0xF]);
    }
  }
  return out;
}

inline bool parseForecastJson(const std::string& raw, WeatherData& out) {
  JsonDocument doc;
  if (deserializeJson(doc, raw) != DeserializationError::Ok) return false;
  JsonObjectConst cur = doc["current"];
  if (cur.isNull()) return false;

  WeatherData parsed;
  parsed.tempC = cur["temperature_2m"] | 0.0f;
  parsed.feelsC = cur["apparent_temperature"] | parsed.tempC;
  parsed.hum = cur["relative_humidity_2m"] | 0;
  parsed.windKmh = cur["wind_speed_10m"] | 0.0f;
  parsed.pressureHpa = cur["surface_pressure"] | 0.0f;
  parsed.wcode = cur["weather_code"] | 0;
  parsed.isDay = (cur["is_day"] | 1) != 0;
  extractHhMm(cur["time"] | "", parsed.observedTime, sizeof(parsed.observedTime));

  JsonObjectConst daily = doc["daily"];
  JsonArrayConst dates = daily["time"];
  JsonArrayConst tmax = daily["temperature_2m_max"];
  JsonArrayConst tmin = daily["temperature_2m_min"];
  JsonArrayConst codes = daily["weather_code"];
  JsonArrayConst pops = daily["precipitation_probability_max"];
  JsonArrayConst uvs = daily["uv_index_max"];
  JsonArrayConst sunrises = daily["sunrise"];
  JsonArrayConst sunsets = daily["sunset"];

  parsed.dayCount = 0;
  for (int i = 0; i < kMaxDays && i < static_cast<int>(dates.size()); ++i) {
    DayForecast& df = parsed.days[parsed.dayCount];
    std::snprintf(df.date, sizeof(df.date), "%s", dates[i] | "");
    df.tmax = tmax[i] | 0.0f;
    df.tmin = tmin[i] | 0.0f;
    df.code = codes[i] | 0;
    df.precipProb = pops[i] | 0;
    df.uvMax = uvs[i] | 0.0f;
    extractHhMm(sunrises[i] | "", df.sunrise, sizeof(df.sunrise));
    extractHhMm(sunsets[i] | "", df.sunset, sizeof(df.sunset));
    parsed.dayCount++;
  }

  JsonObjectConst hourly = doc["hourly"];
  JsonArrayConst hTimes = hourly["time"];
  JsonArrayConst hTemps = hourly["temperature_2m"];
  JsonArrayConst hCodes = hourly["weather_code"];
  JsonArrayConst hPops = hourly["precipitation_probability"];

  parsed.hourCount = 0;
  for (int i = 0; i < kMaxHours && i < static_cast<int>(hTimes.size()); ++i) {
    HourForecast& hf = parsed.hours[parsed.hourCount];
    extractHhMm(hTimes[i] | "", hf.time, sizeof(hf.time));
    hf.temp = hTemps[i] | 0.0f;
    hf.code = hCodes[i] | 0;
    hf.precipProb = hPops[i] | 0;
    parsed.hourCount++;
  }

  parsed.hasData = true;
  out = parsed;
  return true;
}

inline bool parseGeocodingJson(const std::string& raw, std::vector<CityEntry>& results) {
  results.clear();
  JsonDocument doc;
  if (deserializeJson(doc, raw) != DeserializationError::Ok) return false;
  JsonArrayConst arr = doc["results"];
  if (arr.isNull()) return true;
  for (JsonObjectConst item : arr) {
    if (static_cast<int>(results.size()) >= kMaxSearchResults) break;
    const char* name = item["name"] | "";
    if (!*name) continue;
    CityEntry entry;
    std::snprintf(entry.name, sizeof(entry.name), "%s", name);
    const char* admin1 = item["admin1"] | "";
    const char* country = item["country"] | "";
    if (*admin1 && *country && std::strcmp(admin1, name) != 0) {
      std::snprintf(entry.subtitle, sizeof(entry.subtitle), "%s, %s", admin1, country);
    } else if (*country) {
      std::snprintf(entry.subtitle, sizeof(entry.subtitle), "%s", country);
    } else if (*admin1) {
      std::snprintf(entry.subtitle, sizeof(entry.subtitle), "%s", admin1);
    }
    entry.lat = item["latitude"] | 0.0;
    entry.lon = item["longitude"] | 0.0;
    entry.isDefault = false;
    results.push_back(entry);
  }
  return true;
}

inline std::string serializeConfig(const std::vector<CityEntry>& cities, int activeIdx) {
  JsonDocument doc;
  doc["active"] = activeIdx;
  JsonArray arr = doc["cities"].to<JsonArray>();
  for (const auto& c : cities) {
    JsonObject o = arr.add<JsonObject>();
    o["n"] = c.name;
    o["s"] = c.subtitle;
    o["lat"] = c.lat;
    o["lon"] = c.lon;
    o["d"] = c.isDefault;
  }
  std::string out;
  serializeJson(doc, out);
  return out;
}

inline bool deserializeConfig(const std::string& raw, std::vector<CityEntry>& cities, int& activeIdx) {
  JsonDocument doc;
  if (deserializeJson(doc, raw) != DeserializationError::Ok) return false;
  JsonArrayConst arr = doc["cities"];
  if (arr.isNull() || arr.size() == 0) return false;

  std::vector<CityEntry> parsed;
  for (JsonObjectConst o : arr) {
    if (static_cast<int>(parsed.size()) >= kMaxCities) break;
    const char* name = o["n"] | "";
    if (!*name) continue;
    CityEntry c;
    std::snprintf(c.name, sizeof(c.name), "%s", name);
    std::snprintf(c.subtitle, sizeof(c.subtitle), "%s", o["s"] | "");
    c.lat = o["lat"] | 0.0;
    c.lon = o["lon"] | 0.0;
    c.isDefault = o["d"] | false;
    parsed.push_back(c);
  }
  if (parsed.empty()) return false;
  cities = std::move(parsed);
  int idx = doc["active"] | 0;
  activeIdx = std::clamp(idx, 0, static_cast<int>(cities.size()) - 1);
  return true;
}

inline uint32_t cityCacheKey(const CityEntry& c) {
  uint32_t h = 2166136261u;
  char buf[48];
  std::snprintf(buf, sizeof(buf), "%.3f,%.3f", c.lat, c.lon);
  for (const char* p = buf; *p; ++p) {
    h ^= static_cast<unsigned char>(*p);
    h *= 16777619u;
  }
  return h;
}

}  // namespace weather_model
