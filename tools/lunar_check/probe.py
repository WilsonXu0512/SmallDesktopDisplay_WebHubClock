# -*- coding: utf-8 -*-
# 验证八字口径：年干支以立春为界、月干支以"节"为界
import cnlunar, datetime

GAN=['甲','乙','丙','丁','戊','己','庚','辛','壬','癸']
ZHI=['子','丑','寅','卯','辰','巳','午','未','申','酉','戌','亥']
STI=[0,21208,42467,63836,85337,107014,128867,150921,173149,195551,218072,240693,263343,285989,308563,331033,353350,375494,397447,419210,440795,462224,483532,504758]
def days_from_civil(y,m,d):
    y-= 1 if m<=2 else 0
    era=y//400 if y>=0 else (y-399)//400
    yoe=y-era*400
    doy=(153*(m+(-3 if m>2 else 9))+2)//5+d-1
    doe=yoe*365+yoe//4-yoe//100+doy
    return era*146097+doe-719468
def jdn(y,m,d): return days_from_civil(y,m,d)+2440588
def term_jdn(y,n):
    base=5*86400000+2*3600000+5*60000
    ms=31556925974.7*(y-1900)+STI[n]*60000.0+base
    return jdn(1900,1,1)+int(ms/86400000.0)

JIE=[(0,1),(2,2),(4,3),(6,4),(8,5),(10,6),(12,7),(14,8),(16,9),(18,10),(20,11),(22,0)]

def bazi_year(y,m,d):
    lichun=term_jdn(y,2)
    return y-1 if jdn(y,m,d)<lichun else y

def ganzhi_year(y):
    g=(y-4)%10; z=(y-4)%12
    return GAN[g]+ZHI[z], g

def month_gz(y,m,d):
    by=bazi_year(y,m,d); yg=(by-4)%10
    today=jdn(y,m,d)
    candidates=[(term_jdn(y-1,22),0)]
    for n,z in JIE: candidates.append((term_jdn(y,n),z))
    candidates.sort()
    best_zhi=1
    for tj,z in candidates:
        if tj<=today: best_zhi=z
    offset=(best_zhi-2)%12
    mg=(yg*2+2+offset)%10
    return GAN[mg]+ZHI[best_zhi]

tests=[(2026,11,29),(2026,2,17),(2025,1,29),(2024,2,10),(2000,1,1),(2026,8,7),
       (2026,2,3),(2026,2,4),(2025,2,3),(2025,2,4),(2023,4,20),(2026,7,10)]
for y,m,d in tests:
    a=cnlunar.Lunar(datetime.datetime(y,m,d,12,0),godType='8char')
    ref_y=a.year8Char; ref_m=a.month8Char
    gy,_=ganzhi_year(bazi_year(y,m,d)); gm=month_gz(y,m,d)
    print(f'{y}-{m}-{d}: year ref={ref_y} got={gy} {"OK" if ref_y==gy else "DIFF"} | month ref={ref_m} got={gm} {"OK" if ref_m==gm else "DIFF"}')
