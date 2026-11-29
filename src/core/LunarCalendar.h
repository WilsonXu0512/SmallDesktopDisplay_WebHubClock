#ifndef SDD_LUNAR_CALENDAR_H
#define SDD_LUNAR_CALENDAR_H

// Offline Gregorian -> Chinese lunar calendar conversion.
// No network, no API key. Uses the MIT-licensed nongli data table
// (lib/Nongli, Copyright 2024-2025 JADE Software Co., Ltd.) for lunar
// month lengths / leap months, plus self-contained GanZhi and solar-term
// math calibrated against cnlunar (see tools/lunar_check).
//
// Supported range: 1901-2099 (same as the upstream table).

#include <stdint.h>

namespace sdd {

struct LunarDay {
  int lunarYear = 0;
  int lunarMonth = 0;   // 1-12
  int lunarDay = 0;     // 1-30
  bool leap = false;    // true if this is a leap lunar month

  const char *ganZhiYear = "";   // e.g. "丙午"
  const char *ganZhiMonth = "";  // e.g. "己亥"
  const char *ganZhiDay = "";    // e.g. "丁未"
  const char *zodiac = "";       // e.g. "马"

  const char *solarTerm = "";    // solar term name if today is one, else ""

  bool valid = false;           // false if date out of range
};

// Convert a Gregorian date to a full lunar snapshot.
// year: 1901-2099, month: 1-12, day: 1-31 (invalid dates return valid=false).
LunarDay solarToLunar(int year, int month, int day);

// Chinese day-of-month text, e.g. 1->"初一", 10->"初十", 11->"十一",
// 20->"二十", 21->"廿一", 30->"三十". Returns "" for out of range.
const char *lunarDayText(int day);

// Gregorian day-of-year helpers (used by solar-term math).
int daysFromCivil(int year, int month, int day);   // days since 1970-01-01
bool isLeapYear(int year);

}  // namespace sdd

#endif  // SDD_LUNAR_CALENDAR_H
