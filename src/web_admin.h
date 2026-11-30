/* *****************************************************************
 * web_admin.h - SmallDesktopDisplay 常驻网页管理后台
 * 依赖：SmallDesktopDisplay.cpp 中已定义的全局变量与函数
 * 端口 80 / 无密码 / WiFi 常连
 * *****************************************************************/
#ifndef SDD_WEB_ADMIN_H
#define SDD_WEB_ADMIN_H

// ---------- 定时亮度 EEPROM 地址（从 162 起，避开 wifi 30-125 / key 130-161）----------
constexpr int PlanFlag_addr = 162;   // 0=关闭 1=开启
constexpr int PlanStart_addr = 163;  // 起始小时 0-23
constexpr int PlanEnd_addr = 164;    // 结束小时 0-23
constexpr int PlanValue_addr = 165;  // 定时亮度 0-255
constexpr int Animation_addr = 168;  // 动画选择 0=关闭 1=太空人 2=胡桃 3=初音未来

int planLightFlag = 0;
int planLightStart = 23;
int planLightEnd = 7;
int planLightValue = 30;

// 天气快照（供网页状态页显示）
String webWeatherTemp = "";
String webWeatherHumidity = "";
String webWeatherText = "";
String webWeatherCity = "";

// ---------- 定时亮度：跨午夜正确判断 ----------
bool webInPlanWindow(int hour)
{
  if (planLightFlag != 1)
    return false;
  if (planLightStart == planLightEnd)
    return false; // 起止相同视为不启用
  if (planLightStart < planLightEnd)
    return hour >= planLightStart && hour < planLightEnd; // 同日区间
  return hour >= planLightStart || hour < planLightEnd;   // 跨午夜
}

int webLastAppliedBrightness = -1;
// 触摸临时亮度：-1 表示无覆盖。触摸只改这个变量，不改基准 LCD_BL_PWM，
// 也不写 EEPROM，因此定时结束或重启后都会回到网页后台设定的屏幕亮度。
int webTouchBrightness = -1;

// 当前应生效的亮度（纯查询，不改状态）
int webEffectiveBrightness()
{
  if (webTouchBrightness >= 0)
    return constrain(webTouchBrightness, 0, 255);
  if (webInPlanWindow(hour()))
    return constrain(planLightValue, 0, 255);
  return constrain(LCD_BL_PWM, 0, 255);
}

void webApplyBrightness()
{
  // 进出定时时段的那一刻清掉触摸临时覆盖：
  // 23:00 进窗口 -> 走定时暗亮度；07:00 出窗口 -> 回到网页设的基准亮度。
  static int lastPlanWindow = -1;
  const int inWindow = webInPlanWindow(hour()) ? 1 : 0;
  if (lastPlanWindow != -1 && inWindow != lastPlanWindow)
    webTouchBrightness = -1;
  lastPlanWindow = inWindow;

  const int target = webEffectiveBrightness();
  if (target != webLastAppliedBrightness)
  {
    analogWrite(LCD_BL_PIN, sdd::brightnessToPwm(target));
    webLastAppliedBrightness = target;
  }
}

// 触摸临时亮度：只覆盖当前显示，不碰网页设定的基准，也不写 EEPROM。
// 真正写硬件交给 loop 里的 webApplyBrightness，避免两处写 PWM 打架。
void webSetTouchBrightness(int v)
{
  webTouchBrightness = constrain(v, 0, 255);
}

void webLoadPlanConfig()
{
  int f = EEPROM.read(PlanFlag_addr);
  int s = EEPROM.read(PlanStart_addr);
  int e = EEPROM.read(PlanEnd_addr);
  int v = EEPROM.read(PlanValue_addr);
  // 定时亮度同样从 0-100 升级到 0-255，首次启动等比换算旧值
  constexpr int PlanScaleDoneAddr = 167;
  if (EEPROM.read(PlanScaleDoneAddr) != 0xA5)
  {
    if (v >= 0 && v <= 100) v = (v * 255 + 50) / 100;
    EEPROM.write(PlanValue_addr, constrain(v, 0, 255));
    EEPROM.write(PlanScaleDoneAddr, 0xA5);
    EEPROM.commit();
  }
  planLightFlag = (f == 1) ? 1 : 0;
  planLightStart = (s >= 0 && s <= 23) ? s : 23;
  planLightEnd = (e >= 0 && e <= 23) ? e : 7;
  planLightValue = sdd::isValidBrightness(v) ? v : 30;
}

void webSavePlanConfig()
{
  EEPROM.write(PlanFlag_addr, planLightFlag ? 1 : 0);
  EEPROM.write(PlanStart_addr, constrain(planLightStart, 0, 23));
  EEPROM.write(PlanEnd_addr, constrain(planLightEnd, 0, 23));
  EEPROM.write(PlanValue_addr, constrain(planLightValue, 0, 255));
  EEPROM.commit();
}

// ---------- HTML 页面 ----------
const char WEB_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="zh-CN"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>桌面天气时钟 管理</title>
<style>
body{font-family:system-ui,-apple-system,sans-serif;margin:0;background:#f5f6f8;color:#222}
.wrap{max-width:720px;margin:0 auto;padding:16px}
h1{font-size:20px;margin:0 0 4px} .sub{color:#888;font-size:13px;margin-bottom:16px}
.card{background:#fff;border-radius:12px;padding:16px;margin-bottom:14px;box-shadow:0 1px 3px rgba(0,0,0,.08)}
.card h2{font-size:15px;margin:0 0 12px;font-weight:600}
.grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
label{font-size:12px;color:#666;display:block;margin-bottom:3px}
input,select{width:100%;box-sizing:border-box;padding:8px;border:1px solid #ddd;border-radius:6px;font-size:14px}
button{padding:9px 14px;border:0;border-radius:6px;background:#1a73e8;color:#fff;font-size:14px;cursor:pointer;margin:4px 4px 0 0}
button.g{background:#34a853} button.r{background:#ea4335} button.y{background:#f9ab00}
.row{display:flex;flex-wrap:wrap;gap:6px;margin-top:8px}
.st{display:grid;grid-template-columns:1fr 1fr;gap:8px;font-size:13px}
.st div{background:#f8f9fa;padding:8px;border-radius:6px}
.st b{color:#1a73e8}
.msg{font-size:13px;min-height:18px;margin-top:8px;color:#34a853}
.smsg{display:inline-block;font-size:13px;margin-left:6px;color:#34a853;vertical-align:middle}
.smsg.bad{color:#ea4335}
.hint{font-size:11px;color:#999;margin-top:4px}
.full{grid-column:1/-1}
.four{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:8px}
.four input{padding:6px;font-size:13px}
.cityrow{display:flex;align-items:stretch;gap:6px;margin-top:0}
.cityrow input{flex:1;min-width:0;height:34px}
.cityrow button{flex:0 0 auto;height:34px;padding:0 14px;margin:0}
</style></head><body><div class="wrap">
<h1>桌面天气时钟</h1><div class="sub" id="ver">WebHubClock</div>

<div class="card"><h2>运行状态 <button onclick="refreshStatus()" style="float:right;margin:-4px 0 0 0">刷新运行状态</button></h2><div class="st" id="status">加载中…</div>
<div class="hint" id="winfo"></div><div class="hint" id="statusmsg"></div></div>

<div class="card"><h2>显示设置</h2>
<div class="grid">
<div><label>屏幕亮度 0-255（越大越亮）</label><input id="b" type="number" min="0" max="255"></div>
<div><label>显示方向</label><select id="r"><option value="0">USB朝下</option><option value="1">USB朝右</option><option value="2">USB朝上</option><option value="3">USB朝左</option></select></div>
<div><label>城市代码 9位</label><input id="c" type="number" min="101000000" max="101999999"></div>
<div><label>城市名搜索（找不到代码时用）</label><div class="cityrow"><input id="cn" placeholder="如：北京"><button onclick="searchCity()">搜索</button></div></div>
<div class="full"><label>触摸亮度 0-255（留空=屏幕亮度）</label><div class="four">
<div><label>第1组</label><input id="l0" type="number" min="0" max="255" placeholder="留空"></div>
<div><label>第2组</label><input id="l1" type="number" min="0" max="255" placeholder="留空"></div>
<div><label>第3组</label><input id="l2" type="number" min="0" max="255" placeholder="留空"></div>
<div><label>第4组</label><input id="l3" type="number" min="0" max="255" placeholder="留空"></div>
</div></div>
<div class="hint full">触摸按键每点一次依次切到第1→4组亮度并循环；留空的组在保存时按当前“屏幕亮度”写入。</div>
<div><label>天气刷新 1-60分钟</label><input id="t" type="number" min="1" max="60"></div>
<div><label>动画</label><select id="an"><option value="0">关闭</option><option value="1">太空人</option><option value="2">胡桃</option><option value="3">初音未来</option></select></div>
</div>
<details style="margin-top:10px">
<summary style="font-size:12px;color:#888;cursor:pointer">高级选项：颜色顺序（仅换屏后用）</summary>
<div class="hint" style="margin-top:8px;color:#666">
<div style="max-width:320px;margin-bottom:6px"><label>颜色顺序</label><select id="co"><option value="0">BGR（默认，当前屏幕）</option><option value="1">RGB（部分替换屏）</option></select></div>
颜色顺序决定红蓝是否对调。当前屏幕为 BGR，保持默认即可；若更换过屏幕且颜色偏色（红蓝互换），可切到 RGB。修改后需重启设备生效。
</div>
</details>
<div class="hint" id="cresult"></div>
<div class="row"><button onclick="saveCfg()">保存设置</button><span class="smsg" id="cfgmsg"></span></div>
</div>

<div class="card"><h2>定时亮度</h2>
<div class="grid">
<div><label>启用</label><select id="pf"><option value="0">关闭</option><option value="1">开启</option></select></div>
<div><label>定时亮度 0-255（越大越亮）</label><input id="pv" type="number" min="0" max="255"></div>
<div><label>开始小时 0-23</label><input id="ps" type="number" min="0" max="23"></div>
<div><label>结束小时 0-23</label><input id="pe" type="number" min="0" max="23"></div>
</div>
<div class="hint">开始大于结束即跨午夜，如 23 到 7 表示晚11点到早7点降亮度</div>
<div class="row"><button onclick="savePlan()">保存定时</button><span class="smsg" id="planmsg"></span></div>
</div>

<div class="card"><h2>快捷操作</h2>
<div class="row">
<button class="g" onclick="act('refresh')">刷新天气</button>
<button class="g" onclick="act('ntp')">校准时间</button>
<button class="y" onclick="act('dim')">切换亮度</button>
<button onclick="act('status')">刷新状态</button>
<button class="r" onclick="act('wifireset')">重置WiFi</button>
<button class="r" onclick="act('reboot')">重启设备</button>
</div>
<div class="msg" id="msg"></div>
</div>
</div>
<script>
function $(id){return document.getElementById(id)}
function fmtUptime(sec){
 sec=Number(sec)||0;
 var d=Math.floor(sec/86400),h=Math.floor(sec%86400/3600),m=Math.floor(sec%3600/60),s=sec%60;
 return d+'天'+h+'时'+m+'分'+s+'秒';
}
function fmtHeap(bytes){return ((Number(bytes)||0)/1024).toFixed(2)+' KB'}
function say(t){$('msg').textContent=t;setTimeout(function(){$('msg').textContent=''},4000)}
function load(cb){
 fetch('/api/status').then(r=>{if(!r.ok)throw new Error('HTTP '+r.status);return r.json()}).then(d=>{
  $('ver').textContent='WebHubClock '+d.version+' · IP '+d.ip;
  $('status').innerHTML=
   '<div>WiFi <b>'+d.wifi+'</b></div>'+
   '<div>运行 <b>'+fmtUptime(d.uptime)+'</b></div>'+
   '<div>空闲内存 <b>'+fmtHeap(d.heap)+'</b></div>'+
   '<div>当前亮度 <b>'+d.brightness+'</b></div>'+
   '<div>城市 <b>'+d.city+'</b></div>'+
   '<div>天气刷新 <b>'+d.interval+' 分钟</b></div>'+
   '<div>定时亮度 <b>'+(d.planflag?(d.planactive?'生效中':'已开启'):'关闭')+'</b></div>';
  $('winfo').textContent='天气：'+d.weather+' '+d.temp+'℃ 湿度 '+d.humidity+'% · 更新于 '+d.weather_time;
  $('b').value=d.brightness; $('r').value=d.rotation; $('c').value=d.citynum; $('t').value=d.interval; $('an').value=d.animation; $('co').value=d.colororder; window._coSaved=d.colororder;
  $('l0').value=d.l0; $('l1').value=d.l1; $('l2').value=d.l2; $('l3').value=d.l3;
  $('pf').value=d.planflag; $('pv').value=d.planvalue; $('ps').value=d.planstart; $('pe').value=d.planend;
  if(cb)cb(true);
 }).catch(e=>{say('状态读取失败');if(cb)cb(false)});
}
function refreshStatus(){
 $('statusmsg').textContent='正在刷新…';
 load(function(ok){
  var t=new Date();
  function p2(n){return n<10?'0'+n:''+n}
  $('statusmsg').textContent=ok?('已刷新 '+p2(t.getHours())+':'+p2(t.getMinutes())+':'+p2(t.getSeconds())):'刷新失败';
 });
}
function post(url,cb){
 fetch(url,{method:'POST'}).then(r=>{if(!r.ok)throw new Error('HTTP '+r.status);return r.text()})
  .then(t=>{say(t);if(cb)cb(t)}).catch(e=>{say('请求失败');if(cb)cb(null)});
}
function saveResult(id,ok,detail){
 var el=$(id);
 el.className=ok?'smsg':'smsg bad';
 el.textContent=ok?'保存成功':('保存失败'+(detail?'：'+detail:''));
}
function saveCfg(){
 $('cfgmsg').className='smsg'; $('cfgmsg').textContent='保存中…';
 var coChanged=(String($('co').value)!==String(window._coSaved));
 var u='/api/set?b='+$('b').value+'&r='+$('r').value+'&c='+$('c').value+'&t='+$('t').value+'&an='+$('an').value+'&co='+$('co').value;
 for(var i=0;i<4;i++) u+='&l'+i+'='+encodeURIComponent($('l'+i).value);
 post(u,function(t){
  if(t&&t.indexOf('保存成功')>=0){
   saveResult('cfgmsg',true,'');
   if(coChanged){
    var el=$('cfgmsg'); el.className='smsg bad';
    el.textContent='保存成功，颜色顺序改动需重启设备生效';
   }
  }
  else saveResult('cfgmsg',false,t&&t.indexOf('保存失败')>=0?t.split('：')[1]:'');
  load();
 });
}
function savePlan(){
 $('planmsg').className='smsg'; $('planmsg').textContent='保存中…';
 var u='/api/plan?f='+$('pf').value+'&v='+$('pv').value+'&s='+$('ps').value+'&e='+$('pe').value;
 post(u,function(t){
  if(t&&t.indexOf('已保存')>=0) saveResult('planmsg',true,'');
  else saveResult('planmsg',false,t&&t.indexOf('参数错误')>=0?'参数错误':'');
  load();
 });
}
// 城市名称搜索：按需加载中国天气网的 city.js（约 380KB），在浏览器本地匹配。
// 使用 script 标签加载可绕开跨域限制；该数据文件在浏览器带页面来源时可正常访问。
var cityDataLoaded=false, cityDataLoading=false, citySearchPending='';
function loadCityData(cb){
 if(cityDataLoaded){cb();return}
 if(cityDataLoading){citySearchPending=cb;return}
 cityDataLoading=true;
 $('cresult').textContent='正在加载城市列表…';
 var s=document.createElement('script');
 s.src='https://j.i8tq.com/weather2020/search/city.js';
 s.onload=function(){
  cityDataLoaded=true;cityDataLoading=false;cb();
  if(citySearchPending){var f=citySearchPending;citySearchPending='';f()}
 };
 s.onerror=function(){
  cityDataLoading=false;
  $('cresult').textContent='城市列表加载失败，请检查设备能否访问外网，或直接填写 9 位城市代码';
 };
 document.head.appendChild(s);
}
function collectCities(obj,parts,out){
 for(var k in obj){
  var v=obj[k];
  if(v && v.AREAID){
   var seg=[];
   for(var i=0;i<parts.length;i++){if(parts[i]!==parts[i-1])seg.push(parts[i])}
   seg.push(k);
   out.push({code:v.AREAID, name:seg.join(' · ')});
  } else if(v && typeof v==='object') collectCities(v, parts.concat(k), out);
 }
}
function searchCity(){
 var q=$('cn').value.trim();
 if(!q){$('cresult').textContent='请输入城市名称';return}
 loadCityData(function(){
  if(typeof city_data==='undefined'){$('cresult').textContent='城市数据未加载成功';return}
  var all=[];collectCities(city_data,[],all);
  var hits=all.filter(function(x){return x.name.indexOf(q)>=0 || x.code.indexOf(q)>=0});
  if(hits.length===0){$('cresult').textContent='未找到匹配的城市，试试更短的名称';return}
  var shown=hits.slice(0,12);
  var html='找到 '+hits.length+' 个结果（点击填入）：<br>';
  for(var i=0;i<shown.length;i++){
   html+='<a href="javascript:void(0)" onclick="pickCity(\''+shown[i].code+'\')">'+shown[i].name+' ('+shown[i].code+')</a><br>';
  }
  if(hits.length>shown.length) html+='… 仅显示前 12 个，请输入更精确的名称';
  $('cresult').innerHTML=html;
 });
}
function pickCity(code){$('c').value=code;$('cresult').textContent='已填入城市代码 '+code+'，点“保存设置”生效';}
function act(a){
 if(a==='wifireset'&&!confirm('重置后需重新配网，确定？'))return;
 if(a==='reboot'&&!confirm('确定重启设备？'))return;
 post('/api/act?a='+a,function(){if(a!=='reboot'&&a!=='wifireset')setTimeout(load,800)});
}
load();setInterval(load,15000);
</script></body></html>
)rawliteral";

// ---------- 工具：JSON 转义 ----------
String webJsonEscape(const String &s)
{
  String out;
  out.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++)
  {
    char c = s[i];
    if (c == '"' || c == '\\')
      out += '\\';
    out += c;
  }
  return out;
}

// ---------- 路由处理 ----------
ESP8266WebServer webServer(80);

void webHandleRoot()
{
  webServer.send_P(200, "text/html; charset=utf-8", WEB_HTML);
}

void webHandleStatus()
{
  String cityNum = cityCode;
  String json = "{";
  json += "\"version\":\"" + String(Version) + "\",";
  json += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  json += "\"wifi\":\"" + String(WiFi.status() == WL_CONNECTED ? "已连接" : "未连接") + "\",";
  json += "\"uptime\":" + String(millis() / 1000UL) + ",";
  json += "\"heap\":" + String(ESP.getFreeHeap()) + ",";
  json += "\"brightness\":" + String(webEffectiveBrightness()) + ",";
  json += "\"rotation\":" + String(LCD_Rotation) + ",";
  json += "\"colororder\":" + String(colorOrderRGB) + ",";
  json += "\"animation\":" + String(getAnimation()) + ",";
  for (size_t i = 0; i < TOUCH_LEVEL_COUNT; i++)
  {
    json += "\"l" + String(i) + "\":" + String(touchLevels[i]) + ",";
  }
  json += "\"citynum\":" + cityNum + ",";
  json += "\"city\":\"" + webJsonEscape(webWeatherCity.length() ? webWeatherCity : cityNum) + "\",";
  json += "\"interval\":" + String(weatherUpdateIntervalMinutes) + ",";
  json += "\"lunar\":1,";  // 本地农历，永久可用
  json += "\"planflag\":" + String(planLightFlag) + ",";
  json += "\"planvalue\":" + String(planLightValue) + ",";
  json += "\"planstart\":" + String(planLightStart) + ",";
  json += "\"planend\":" + String(planLightEnd) + ",";
  json += "\"planactive\":" + String(webInPlanWindow(hour()) ? 1 : 0) + ",";
  json += "\"weather\":\"" + webJsonEscape(webWeatherText) + "\",";
  json += "\"temp\":\"" + webJsonEscape(webWeatherTemp) + "\",";
  json += "\"humidity\":\"" + webJsonEscape(webWeatherHumidity) + "\",";
  json += "\"weather_time\":\"" + webJsonEscape(String(hour()) + ":" + (minute() < 10 ? "0" : "") + String(minute())) + "\"";
  json += "}";
  webServer.send(200, "application/json; charset=utf-8", json);
}

void webHandleSet()
{
  bool ok = true;
  String err = "";
  if (webServer.hasArg("b"))
  {
    int v = webServer.arg("b").toInt();
    if (sdd::isValidBrightness(v))
    {
      EEPROM.write(BL_addr, v);
      LCD_BL_PWM = v;
      // 网页明确设了基准亮度，清掉触摸临时覆盖，让新值立刻生效
      webTouchBrightness = -1;
    }
    else { ok = false; err = "亮度范围 0-255"; }
  }
  if (webServer.hasArg("r"))
  {
    int v = webServer.arg("r").toInt();
    if (sdd::isValidRotation(v))
    {
      EEPROM.write(Ro_addr, v);
      // 网页每次保存都会带上 r 参数。方向没变时绝不能清屏：数字钟是
      // 增量刷新（只在时/分/秒变化时重绘），清屏后会只剩黑屏直到重启。
      if (LCD_Rotation != v)
      {
        LCD_Rotation = v;
        tft.setRotation(LCD_Rotation);
        applyColorOrder(); // 方向变更会重写颜色位，这里恢复用户选择
        tft.fillScreen(TFT_BLACK);
      }
    }
    else { ok = false; err = "方向范围 0-3"; }
  }
  // 颜色顺序（高级选项）：0=BGR 默认，1=RGB。运行时只落盘，重启后生效。
  if (webServer.hasArg("co"))
  {
    int v = webServer.arg("co").toInt();
    if (v == 0 || v == 1)
    {
      EEPROM.write(ColorOrder_addr, static_cast<uint8_t>(v));
      EEPROM.write(ColorOrderInit_addr, COLOR_ORDER_MAGIC);
    }
    else { ok = false; err = "颜色顺序 0=BGR 或 1=RGB"; }
  }
  if (webServer.hasArg("c"))
  {
    long v = webServer.arg("c").toInt();
    if (sdd::isValidCityCode((uint32_t)v))
    {
      cityCode = String(v);
      long cc = v;
      for (int i = 0; i < 5; i++)
      {
        EEPROM.write(CC_addr + i, cc % 100);
        cc /= 100;
      }
    }
    else { ok = false; err = "城市码须 9 位"; }
  }
  if (webServer.hasArg("t"))
  {
    int v = webServer.arg("t").toInt();
    if (sdd::isValidWeatherInterval(v))
    {
      weatherUpdateIntervalMinutes = v;
      EEPROM.write(WeatherInterval_addr, v);
      updateWeatherInterval();
    }
    else { ok = false; err = "刷新间隔 1-60"; }
  }
  if (webServer.hasArg("an"))
  {
    int v = webServer.arg("an").toInt();
    if (v >= 0 && v <= 3)
    {
      EEPROM.write(Animation_addr, v);
      setAnimation(static_cast<uint8_t>(v));
      // 切换动画时清掉右下角旧帧，避免出现残影
      tft.fillRect(160, 160, 80, 80, TFT_BLACK);
    }
    else { ok = false; err = "动画选择 0-3"; }
  }
  // 触摸四档亮度：留空表示按本次保存的屏幕亮度写入
  bool touchLevelsUpdated = false;
  for (size_t i = 0; i < TOUCH_LEVEL_COUNT; i++)
  {
    const String argName = "l" + String(i);
    if (!webServer.hasArg(argName)) continue;
    touchLevelsUpdated = true;
    const String raw = webServer.arg(argName);
    const int v = raw.length() ? raw.toInt() : LCD_BL_PWM;
    if (!sdd::isValidBrightness(v))
    {
      ok = false;
      err = "触摸亮度 0-255";
      continue;
    }
    touchLevels[i] = static_cast<uint8_t>(v);
    touchLevelMask = static_cast<uint8_t>(touchLevelMask | (1U << i));
    EEPROM.write(TouchLevelBase_addr + i, touchLevels[i]);
  }
  if (touchLevelsUpdated)
  {
    EEPROM.write(TouchLevelMask_addr, touchLevelMask);
    EEPROM.write(TouchLevelInit_addr, TOUCH_LEVEL_MAGIC);
  }
  if (ok)
  {
    EEPROM.commit();
    webApplyBrightness();
    // 保存后强制完整重绘一次，避免屏幕停留在旧内容或空白
    Hour_sign = Minute_sign = Second_sign = 60;
    digitalClockDisplay(1);
    reflashBanner();
    webServer.send(200, "text/plain; charset=utf-8", "保存成功");
  }
  else
  {
    webServer.send(200, "text/plain; charset=utf-8", "保存失败：" + err);
  }
}

void webHandlePlan()
{
  bool ok = true;
  if (webServer.hasArg("f")) planLightFlag = (webServer.arg("f").toInt() == 1) ? 1 : 0;
  if (webServer.hasArg("v"))
  {
    int x = webServer.arg("v").toInt();
    if (sdd::isValidBrightness(x)) planLightValue = x; else ok = false;
  }
  if (webServer.hasArg("s"))
  {
    int x = webServer.arg("s").toInt();
    if (x >= 0 && x <= 23) planLightStart = x; else ok = false;
  }
  if (webServer.hasArg("e"))
  {
    int x = webServer.arg("e").toInt();
    if (x >= 0 && x <= 23) planLightEnd = x; else ok = false;
  }
  if (ok)
  {
    webSavePlanConfig();
    webApplyBrightness();
    webServer.send(200, "text/plain; charset=utf-8", "定时亮度已保存");
  }
  else
  {
    webServer.send(200, "text/plain; charset=utf-8", "参数错误");
  }
}

void webHandleAct()
{
  String a = webServer.hasArg("a") ? webServer.arg("a") : "";
  if (a == "status")
  {
    webServer.send(200, "text/plain; charset=utf-8", "已刷新");
  }
  else if (a == "refresh")
  {
    webServer.send(200, "text/plain; charset=utf-8", "天气刷新已触发");
    openWifi();
  }
  else if (a == "ntp")
  {
    webServer.send(200, "text/plain; charset=utf-8", "时间校准已触发");
    openWifi();
  }
  else if (a == "dim")
  {
    cycle_brightness(Button_sw1);
    webServer.send(200, "text/plain; charset=utf-8", "亮度已切换");
  }
  else if (a == "wifireset")
  {
    webServer.send(200, "text/plain; charset=utf-8", "重置中，即将重启");
    delay(200);
#if WM_EN
    wm.resetSettings();
#endif
    deletewificonfig();
    EEPROM.write(PlanFlag_addr, 0);
    EEPROM.commit();
    ESP.restart();
  }
  else if (a == "reboot")
  {
    webServer.send(200, "text/plain; charset=utf-8", "重启中");
    delay(200);
    ESP.restart();
  }
  else
  {
    webServer.send(200, "text/plain; charset=utf-8", "未知操作");
  }
}

void webAdminBegin()
{
  webLoadPlanConfig();
  webServer.on("/", webHandleRoot);
  webServer.on("/api/status", webHandleStatus);
  webServer.on("/api/set", webHandleSet);
  webServer.on("/api/plan", webHandlePlan);
  webServer.on("/api/act", webHandleAct);
  webServer.begin();
  mySerialPrintln("Web admin started on port 80");
}

void webAdminLoop()
{
  webServer.handleClient();
}

#endif
