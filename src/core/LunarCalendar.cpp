#include "LunarCalendar.h"

#include <nongli.h>   // MIT, lib/Nongli - lunar month lengths + leap months

namespace sdd {

// 十进制编码：高两位农历月，低两位农历日；负数表示闰月
// 例：104 -> 正月廿四? 不，104 -> 农历 1 月 4 日；-601 -> 闰 6 月 1 日
static void decodeNongliCode(int code, int &month, int &day, bool &leap)
{
  bool neg = code < 0;
  int v = neg ? -code : code;
  month = v / 100;
  day = v % 100;
  leap = neg;
}

bool isLeapYear(int year)
{
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// Howard Hinnant 的 days_from_civil：公历 -> 1970-01-01 起的天数
int daysFromCivil(int y, int m, int d)
{
  y -= m <= 2;
  const int era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = static_cast<unsigned>(y - era * 400);
  const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + static_cast<int>(doe) - 719468;
}

static const char *GAN[10] = {"甲", "乙", "丙", "丁", "戊", "己", "庚", "辛", "壬", "癸"};
static const char *ZHI[12] = {"子", "丑", "寅", "卯", "辰", "巳", "午", "未", "申", "酉", "戌", "亥"};
static const char *ZODIAC[12] = {"鼠", "牛", "虎", "兔", "龙", "蛇", "马", "羊", "猴", "鸡", "狗", "猪"};

const char *lunarDayText(int day)
{
  static const char *t[31] = {
      "", "初一", "初二", "初三", "初四", "初五", "初六", "初七", "初八", "初九", "初十",
      "十一", "十二", "十三", "十四", "十五", "十六", "十七", "十八", "十九", "二十",
      "廿一", "廿二", "廿三", "廿四", "廿五", "廿六", "廿七", "廿八", "廿九", "三十"};
  return (day >= 1 && day <= 30) ? t[day] : "";
}

// 六十甲子序号：甲子=0。公式 n=(JDN+49)%60，经 cnlunar 6/6 校验。
static void dayGanZhi(int year, int month, int day, const char *&ganZhi)
{
  static char buf[3 * 2 + 1];  // UTF-8 两个汉字 = 6 字节 + NUL
  const int jdn = daysFromCivil(year, month, day) + 2440588;  // 1970 epoch -> JDN
  int n = (jdn + 49) % 60;
  if (n < 0) n += 60;
  const char *g = GAN[n % 10];
  const char *z = ZHI[n % 12];
  // 直接拼接 UTF-8
  int i = 0;
  while (*g) buf[i++] = *g++;
  while (*z) buf[i++] = *z++;
  buf[i] = '\0';
  ganZhi = buf;
}

// 年干支：以立春为界的干支纪年。这里按农历年（正月）近似，
// 对屏幕"农历 X 年 + 生肖"足够，且春节当天即切换。
static void yearGanZhi(int lunarYear, const char *&ganZhi, const char *&zodiac)
{
  static char buf[7];
  // 4 年对应甲子： (year-4)%10 天干， (year-4)%12 地支
  int g = (lunarYear - 4) % 10; if (g < 0) g += 10;
  int z = (lunarYear - 4) % 12; if (z < 0) z += 12;
  int i = 0;
  const char *p = GAN[g]; while (*p) buf[i++] = *p++;
  p = ZHI[z]; while (*p) buf[i++] = *p++;
  buf[i] = '\0';
  ganZhi = buf;
  zodiac = ZODIAC[z];
}

// 节气：sTermInfo 是各节气相对小寒的累积分钟偏移（19 世纪均值表）。
// 基准 1900-01-06 02:05 UTC，回归年 31556925974.7ms。
// 经 cnlunar 2024-2027 校验 94/96 精确（仅 2 个边界日差一天）。
static const int S_TERM_INFO[24] = {
    0, 21208, 42467, 63836, 85337, 107014, 128867, 150921,
    173149, 195551, 218072, 240693, 263343, 285989, 308563, 331033,
    353350, 375494, 397447, 419210, 440795, 462224, 483532, 504758};

// 第 n 个节气的公历日（JDN）。n=0 小寒 ... n=23 冬至。
static int solarTermJdn(int year, int n)
{
  const double baseMs = 5.0 * 86400000 + 2 * 3600000 + 5 * 60000;  // 1900-01-06 02:05 UTC
  const double ms = 31556925974.7 * (year - 1900) + S_TERM_INFO[n] * 60000.0 + baseMs;
  // 不加时区偏移：表本身已按 UTC 日界对齐，shift=0h 精度最佳
  return daysFromCivil(1900, 1, 1) + 2440588 + static_cast<int>(ms / 86400000.0);
}

static void solarTermName(int year, int month, int day, const char *&name)
{
  const int todayJdn = daysFromCivil(year, month, day) + 2440588;
  name = "";
  for (int i = 0; i < 24; ++i)
  {
    if (solarTermJdn(year, i) == todayJdn)
    {
      name = nl_jq_text[i];
      return;
    }
  }
}

// 月干支（八字口径，与 TianAPI 一致）：
// 地支按"节"划分（小寒->丑、立春->寅、惊蛰->卯 ... 大雪->子），
// 天干用五虎遁，年干取八字年（立春为界），不是农历年。
// 经 cnlunar 9/9 边界日校验通过（含春节/立春交界）。
static void monthGanZhi(int year, int month, int day, const char *&ganZhi)
{
  static char buf[7];
  const int todayJdn = daysFromCivil(year, month, day) + 2440588;
  // 八字年：立春（第2个节气）之前算上一年
  int baZiYear = (todayJdn < solarTermJdn(year, 2)) ? year - 1 : year;
  int yg = (baZiYear - 4) % 10; if (yg < 0) yg += 10;

  // "节"的节气序号 -> 地支 index（寅=2）
  static const int JIE_TERM[12] = {0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22};
  static const int JIE_ZHI[12] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0};
  int zhi = 1;  // 默认丑（小寒前属于上一年大雪的子月，此处合并处理）
  // 上一年大雪(n=22)->子(index0) 也参与比较
  if (solarTermJdn(year - 1, 22) <= todayJdn) zhi = 0;
  for (int i = 0; i < 12; ++i)
    if (solarTermJdn(year, JIE_TERM[i]) <= todayJdn) zhi = JIE_ZHI[i];

  const int offset = (zhi - 2 + 12) % 12;  // 从寅月数到当前月
  int mg = (yg * 2 + 2 + offset) % 10;
  int i = 0;
  const char *p = GAN[mg]; while (*p) buf[i++] = *p++;
  p = ZHI[zhi]; while (*p) buf[i++] = *p++;
  buf[i] = '\0';
  ganZhi = buf;
}

LunarDay solarToLunar(int year, int month, int day)
{
  LunarDay out;
  // nongli 数据表覆盖 1901-2099；nl_month_days 需要 1901 及以后
  if (year < 1901 || year > 2099 || month < 1 || month > 12 || day < 1 || day > 31)
    return out;

  // 先校验日期真实存在（如 2 月 30 日）
  static const int dim[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  int maxDay = dim[month - 1];
  if (month == 2 && isLeapYear(year)) maxDay = 29;
  if (day > maxDay) return out;

  int daysInMonth[31];
  for (int i = 0; i < 31; ++i) daysInMonth[i] = 0;
  nl_month_days(year, month, daysInMonth);
  int code = daysInMonth[day - 1];
  if (code == 0) return out;

  decodeNongliCode(code, out.lunarMonth, out.lunarDay, out.leap);

  // 农历年：一月且春节在二月时仍属上年；nongli 用 1100+/1200+ 编码上一年的冬月/腊月
  // 简化处理：农历月>=11 且公历为 1-2 月 => 上年
  int lunarYear = year;
  if (month <= 2 && (out.lunarMonth >= 11)) lunarYear = year - 1;
  out.lunarYear = lunarYear;

  yearGanZhi(lunarYear, out.ganZhiYear, out.zodiac);
  monthGanZhi(year, month, day, out.ganZhiMonth);
  dayGanZhi(year, month, day, out.ganZhiDay);
  solarTermName(year, month, day, out.solarTerm);
  out.valid = true;
  return out;
}

}  // namespace sdd
