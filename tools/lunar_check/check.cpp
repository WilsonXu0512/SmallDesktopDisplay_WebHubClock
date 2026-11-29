// Native cross-check of LunarCalendar.cpp against cnlunar reference vectors.
// Build: g++ -std=c++11 -I<proj>/src/core -I<proj>/lib/Nongli/src \
//          check.cpp <proj>/src/core/LunarCalendar.cpp <proj>/lib/Nongli/src/nongli.cpp -lm
#include "LunarCalendar.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Ref {
  int y, m, d, ly, lm, ld, leap;
  std::string gy, gm, gd, zodiac, jq;
};

static std::vector<std::string> split(const std::string &s, char sep)
{
  std::vector<std::string> v;
  std::stringstream ss(s);
  std::string item;
  while (std::getline(ss, item, sep)) v.push_back(item);
  return v;
}

int main(int argc, char **argv)
{
  const char *path = argc > 1 ? argv[1] : "vectors.tsv";
  std::ifstream in(path);
  if (!in)
  {
    std::cerr << "cannot open " << path << "\n";
    return 2;
  }

  int total = 0, pass = 0;
  int badLy = 0, badLm = 0, badLd = 0, badLeap = 0, badGy = 0, badGm = 0, badGd = 0, badZodiac = 0, badJq = 0;
  std::string line;
  while (std::getline(in, line))
  {
    if (line.empty()) continue;
    std::vector<std::string> f = split(line, '\t');
    if (f.size() < 12) continue;
    Ref r;
    r.y = std::stoi(f[0]); r.m = std::stoi(f[1]); r.d = std::stoi(f[2]);
    r.ly = std::stoi(f[3]); r.lm = std::stoi(f[4]); r.ld = std::stoi(f[5]);
    r.leap = std::stoi(f[6]);
    r.gy = f[7]; r.gm = f[8]; r.gd = f[9]; r.zodiac = f[10];
    r.jq = (f[11] == "-") ? "" : f[11];

    sdd::LunarDay got = sdd::solarToLunar(r.y, r.m, r.d);
    ++total;
    bool ok = true;
    if (!got.valid) { ok = false; }
    else
    {
      if (got.lunarYear != r.ly) { ++badLy; ok = false; }
      if (got.lunarMonth != r.lm) { ++badLm; ok = false; }
      if (got.lunarDay != r.ld) { ++badLd; ok = false; }
      if ((got.leap ? 1 : 0) != r.leap) { ++badLeap; ok = false; }
      if (std::string(got.ganZhiYear) != r.gy) { ++badGy; ok = false; }
      if (std::string(got.ganZhiMonth) != r.gm) { ++badGm; ok = false; }
      if (std::string(got.ganZhiDay) != r.gd) { ++badGd; ok = false; }
      if (std::string(got.zodiac) != r.zodiac) { ++badZodiac; ok = false; }
      std::string gj = got.solarTerm ? got.solarTerm : "";
      if (gj != r.jq) { ++badJq; ok = false; }
    }
    if (ok) ++pass;
    else if (total <= 25)
    {
      std::cout << "DIFF " << r.y << "-" << r.m << "-" << r.d
                << " ref=" << r.ly << "/" << r.lm << "/" << r.ld << (r.leap ? "L" : "")
                << " " << r.gy << " " << r.gm << " " << r.gd << " " << r.zodiac
                << " jq=" << (r.jq.empty() ? "-" : r.jq)
                << " | got=" << got.lunarYear << "/" << got.lunarMonth << "/" << got.lunarDay
                << (got.leap ? "L" : "") << " " << got.ganZhiYear << " " << got.ganZhiMonth
                << " " << got.ganZhiDay << " " << got.zodiac
                << " jq=" << (got.solarTerm ? got.solarTerm : "-") << "\n";
    }
  }
  std::cout << "RESULT " << pass << "/" << total
            << "  badLy=" << badLy << " badLm=" << badLm << " badLd=" << badLd
            << " badLeap=" << badLeap << " badGy=" << badGy << " badGm=" << badGm
            << " badGd=" << badGd << " badZodiac=" << badZodiac << " badJq=" << badJq << "\n";
  return pass == total ? 0 : 1;
}
