# -*- coding: utf-8 -*-
# 复刻 LunarCalendar.cpp + nongli 解码逻辑，用 cnlunar 基准向量交叉校验
import re, os, sys

BASE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.normpath(os.path.join(BASE, '..', '..'))

src = open(os.path.join(PROJ, 'lib', 'Nongli', 'src', 'nongli.cpp'), encoding='utf-8').read()
blk = re.search(r'_LunarCalDic\[\]\s*=\s*\{(.*?)\};', src, re.S).group(1)
TAB = [int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]+', blk)]
assert len(TAB) == 199, len(TAB)

def days_in_month(y, m):
    dim = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    leap = (y % 4 == 0 and y % 100 != 0) or y % 400 == 0
    return 29 if (m == 2 and leap) else dim[m - 1]

def nl_month_days(year, month):
    res = [0] * 31
    dim = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    if year % 4 == 0 and (year % 100 != 0 or year % 400 == 0):
        dim[1] = 29
    info = TAB[year - 1901]
    newYearDay = info & 0x1F
    newYearMonth = (info >> 5) & 0x3
    leapMonth = (info >> 20) & 0xF
    if newYearMonth > month:
        daysCount = newYearDay - 1 + dim[0]
        last = TAB[year - 1901 - 1]; ll = (last >> 20) & 0xF
        l12 = (last >> (7 + (0 if ll > 0 else 1))) & 1
        l11 = (last >> (8 + (0 if ll > 0 else 1))) & 1
        begin = 29 + l12 + 29 + l11 - daysCount + 1
        for i in range(dim[0]):
            res[i] = 1100 + begin + i if begin + i <= 29 + l11 else 1200 + i + begin - 29 - l11
    elif newYearMonth == month:
        last = TAB[year - 1901 - 1]; ll = (last >> 20) & 0xF
        isLast = (last >> (7 + (0 if ll > 0 else 1))) & 1
        lastDay = 29 + isLast
        for i in range(dim[newYearMonth - 1] - newYearDay + 1):
            res[newYearDay + i - 1] = 100 + i + 1
        for i in range(newYearDay - 1):
            res[i] = 1200 + lastDay - newYearDay + 2 + i
    else:
        daysCount = -newYearDay + 1
        for i in range(newYearMonth, month):
            daysCount += dim[i - 1]
        lunarMonth = 0; lunarDayInMonth = 0
        while True:
            isLarge = (info >> (19 - lunarMonth)) & 1
            lunarDayInMonth = 29 + isLarge
            if daysCount >= lunarDayInMonth:
                daysCount -= lunarDayInMonth; lunarMonth += 1
            else:
                break
        for i in range(dim[month - 1]):
            if daysCount >= lunarDayInMonth:
                daysCount -= lunarDayInMonth; lunarMonth += 1
            if leapMonth == 0 or leapMonth >= lunarMonth + 1:
                res[i] = (lunarMonth + 1) * 100 + daysCount + 1
            elif leapMonth == lunarMonth:
                res[i] = -(lunarMonth * 100 + daysCount + 1)
            else:
                res[i] = lunarMonth * 100 + daysCount + 1
            daysCount += 1
    return res

def days_from_civil(y, m, d):
    y -= 1 if m <= 2 else 0
    era = y // 400 if y >= 0 else (y - 399) // 400
    yoe = y - era * 400
    doy = (153 * (m + (-3 if m > 2 else 9)) + 2) // 5 + d - 1
    doe = yoe * 365 + yoe // 4 - yoe // 100 + doy
    return era * 146097 + doe - 719468

GAN = ['甲','乙','丙','丁','戊','己','庚','辛','壬','癸']
ZHI = ['子','丑','寅','卯','辰','巳','午','未','申','酉','戌','亥']
ZOD = ['鼠','牛','虎','兔','龙','蛇','马','羊','猴','鸡','狗','猪']
STI = [0,21208,42467,63836,85337,107014,128867,150921,173149,195551,218072,240693,263343,285989,308563,331033,353350,375494,397447,419210,440795,462224,483532,504758]
JQ = ['小寒','大寒','立春','雨水','惊蛰','春分','清明','谷雨','立夏','小满','芒种','夏至','小暑','大暑','立秋','处暑','白露','秋分','寒露','霜降','立冬','小雪','大雪','冬至']

def jdn(y, m, d):
    return days_from_civil(y, m, d) + 2440588

def solar_term_jdn(y, n):
    base = 5 * 86400000 + 2 * 3600000 + 5 * 60000
    ms = 31556925974.7 * (y - 1900) + STI[n] * 60000.0 + base
    return jdn(1900, 1, 1) + int(ms / 86400000.0)

JIE_TERM = [0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22]
JIE_ZHI = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0]

def month_gz_bazi(y, m, d):
    today = jdn(y, m, d)
    ba_zi_year = y - 1 if today < solar_term_jdn(y, 2) else y
    yg = (ba_zi_year - 4) % 10
    zhi = 1
    if solar_term_jdn(y - 1, 22) <= today:
        zhi = 0
    for i in range(12):
        if solar_term_jdn(y, JIE_TERM[i]) <= today:
            zhi = JIE_ZHI[i]
    offset = (zhi - 2 + 12) % 12
    return GAN[(yg * 2 + 2 + offset) % 10] + ZHI[zhi]

def solar_to_lunar(y, m, d):
    if not (1901 <= y <= 2099 and 1 <= m <= 12 and 1 <= d <= 31):
        return None
    if d > days_in_month(y, m):
        return None
    code = nl_month_days(y, m)[d - 1]
    if code == 0:
        return None
    neg = code < 0; v = abs(code); lm = v // 100; ld = v % 100; leap = neg
    ly = y
    if m <= 2 and lm >= 11:
        ly = y - 1
    g = (ly - 4) % 10; z = (ly - 4) % 12
    gy = GAN[g] + ZHI[z]; zod = ZOD[z]
    gm = month_gz_bazi(y, m, d)
    today_jdn = jdn(y, m, d)
    n = (today_jdn + 49) % 60
    gd = GAN[n % 10] + ZHI[n % 12]
    jq = ''
    for i in range(24):
        if solar_term_jdn(y, i) == today_jdn:
            jq = JQ[i]; break
    return dict(ly=ly, lm=lm, ld=ld, leap=1 if leap else 0, gy=gy, gm=gm, gd=gd, zodiac=zod, jq=jq)

rows = open(os.path.join(BASE, 'vectors.tsv'), encoding='utf-8').read().strip().split('\n')
tot = passn = 0
bad = {}
for line in rows:
    f = line.split('\t')
    y, m, d, ly, lm, ld, leap = map(int, f[:7])
    gy, gm, gd, zod, jq = f[7], f[8], f[9], f[10], (f[11] if f[11] != '-' else '')
    ref = dict(ly=ly, lm=lm, ld=ld, leap=leap, gy=gy, gm=gm, gd=gd, zodiac=zod, jq=jq)
    got = solar_to_lunar(y, m, d)
    tot += 1
    if got is None:
        bad.setdefault('invalid', []).append((y, m, d)); continue
    diffs = [k for k in ref if ref[k] != got[k]]
    if not diffs:
        passn += 1
    else:
        for k in diffs:
            bad.setdefault(k, []).append((y, m, d, ref[k], got[k]))

print('RESULT %d/%d' % (passn, tot))
for k, v in sorted(bad.items()):
    print('  %s: %d 例, 前3: %s' % (k, len(v), v[:3]))
sys.exit(0 if passn == tot else 1)
