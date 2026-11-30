# Changelog

## 2.2.1 - 2026-11-30

固件版本字符串同步为 `WebHubClock V2.2.1`。

### Added

- 网页后台「显示设置」新增折叠的「高级选项 → 颜色顺序」：可选 `BGR`（默认）或 `RGB`，写入 EEPROM，重启后生效。
- `/api/status` 新增 `colororder` 字段；`/api/set` 新增 `co` 参数（0=BGR，1=RGB）；修改后网页提示需重启设备生效。
- Windows 模拟器新增 `--color-order 0|1`，可预览两种颜色顺序的屏幕效果。

### Changed

- 固件在开机及切换显示方向后应用所选颜色顺序；默认 BGR 保持原有配色。
- 触摸亮度说明文字移到四组输入框下方。
- 优化了网页控制端的一些显示内容。

## 2.2.0 - 2026-11-30

固件版本字符串同步为 `WebHubClock V2.2.0`。

### Added

- 网页后台「显示设置」新增折叠的「高级选项 → 颜色顺序」：可选 `BGR`（默认）或 `RGB`，写入 EEPROM，重启后生效。
- `/api/status` 新增 `colororder` 字段；`/api/set` 新增 `co` 参数（0=BGR，1=RGB）；修改后网页提示需重启设备生效。
- Windows 模拟器新增 `--color-order 0|1`，可预览两种颜色顺序的屏幕效果。

### Changed

- 固件在开机及切换显示方向后应用所选颜色顺序；默认 BGR 保持原有配色。
- 触摸亮度说明文字移到四组输入框下方。

## 2.1.1 - 2026-11-30

本版本修复定时时段结束后的亮度恢复问题，并优化网页后台「显示设置」的排版。固件版本字符串同步为 `WebHubClock V2.1.1`。

### Fixed

- 修复定时时段结束后屏幕亮度未恢复为网页设定值的问题。
- 触摸按键改为**临时亮度覆盖**：只改变当前显示，不修改网页设定的屏幕亮度、不写入 EEPROM；网页后台设定的「屏幕亮度」在定时结束后与设备重启后继续生效。
- 进入或离开定时时段时自动清除临时覆盖；网页后台重新保存「屏幕亮度」时也会立即清除覆盖。
- 网页「运行状态」里的当前亮度改为读取**实际生效值**，与屏幕显示一致。

### Changed

- 触摸按键只设置临时覆盖值，背光写入统一由 `webApplyBrightness()` 处理。
- 网页后台「显示设置」重新排版：城市代码与城市名搜索并排同一行且输入框等高；四组触摸亮度集中为一个区块、四个输入框并排一行，共用标题「触摸亮度 0-255（留空=屏幕亮度）」，每组只标「第1组」至「第4组」；天气刷新与动画移至最后一行。输入框 id 与保存逻辑均未改动。
- 固件版本字符串由 `WebHubClock V2.1.0` 改为 `WebHubClock V2.1.1`；Release 产物名、tag、README 与发布说明同步。

## 2.1.0 - 2026-11-29

本版本在 2.0.0 基础上扩充网页后台、触摸交互与时钟显示细节，所有改动均已在真机本地验证后发布。固件版本字符串同步为 `WebHubClock V2.1.0`。

### Added

- 网页后台新增**城市名搜索**：输入城市名后由浏览器加载中国天气网 `city.js` 并在本地匹配，点击结果自动填入 9 位城市代码，无需另找代码表。
- 网页后台新增**动画选择**（关闭 / 太空人 / 胡桃 / 初音未来）：三套动画全部编入固件，运行时即可切换，选择写入 EEPROM，重启后保留。
- 日期滚动新增第 6 条**本机 IP**，与天气侧 6 条对齐；IP 变化会立即刷新该条，未连 WiFi 时显示 `0.0.0.0`。
- 网页后台新增**触摸亮度四组输入框**（0–255）：每点一次按键按第 1→4 组循环；某组留空时保存为当时的“屏幕亮度”。四档值存 EEPROM，断电不丢。
- 运行状态卡片新增**刷新运行状态**按钮，可随时手动重新读取状态，并显示“已刷新 时:分:秒 / 刷新失败”。
- 「保存设置」「保存定时」按钮旁新增**保存结果提示**：提交中显示“保存中…”，成功显示绿色“保存成功”，失败显示红色“保存失败：原因”。
- 精简日历字体补入小数点字形，IP 地址里的 `.` 不再显示为方框；字体字符清单同步更新。
- 长按触摸键改为**进入配网门户但保留已保存的 WiFi 配置**（写 EEPROM 请求标志后重启）；配网超时会自动用原 WiFi 恢复，只有主动保存新 WiFi 才覆盖旧配置。

### Changed

- 按钮长按判定由库默认 200 毫秒改为 **2 秒**，正常触摸不再误触发重置。
- 触摸亮度由固定 6 档改为网页可配的 **4 组循环**；首次刷机默认 5 / 55 / 105 / 155。
- 时钟小时两位整体左移 5px（x 20/60 → 15/55），小时末位与分钟首位之间的间距由 5px 变为 **10px**；分钟（101/141）与秒（182/202）坐标不变。
- 固件内版本字符串由 `SDD V2.0.0` 改为 `WebHubClock V2.1.0`，屏幕与网页状态页同步。
- 仓库更名为 `SmallDesktopDisplay_WebHubClock`，Release 固件文件名改为 `WebHubClock_V2.1.0_web-admin-city-search_0x0.bin`，README 与 CHANGELOG 链接同步。
- GitHub Actions Release 产物、tag、README 与字体覆盖测试常量统一到 2.1.0；固件体积约 893 KB Flash / 53.1% RAM。

### Fixed

- 修复城市搜索结果链接的 JavaScript 转义错误：该错误会让整段后台脚本报语法错，导致状态读不到、所有按钮无反应。
- 修复连续触摸误触发长按重置、清掉 WiFi 配置的问题。
- 修复 IP 地址小数点显示为方框、刷机后版本号仍显示 2.0.0 的问题。
- 修复 SmartConfig 编译模式下长按配网代码引用 WiFiManager 专有函数导致的编译失败（默认 WiFiManager 构建不受影响）。

## 2.0.0 - 2026-11-29

本版本为本地定制分支的首个正式发布版本，功能基线继承自上游 1.5.3。

### Added

- 新增常驻网页管理后台（运行状态、显示设置、定时亮度、快捷操作），WiFi 保持常连，可随时通过设备 IP 访问。
- 新增定时亮度，支持跨午夜时段（如 23 点到 7 点自动降亮度）。
- 新增本地农历计算（1901-2099 年），农历年月日、干支、生肖、节气不再依赖 TianAPI 和 API key。
- 新增 GitHub Actions 云端编译并自动发布固件到 Release，附带 SHA256SUMS.txt。

### Changed

- 亮度范围由 0-100 改为 0-255（数值越大越亮），旧设置首次启动自动按比例换算；按钮档位同步改为 64/128/191/255。
- 默认动画由初音未来改为太空人（`ANIMATION_CHOICE=1`）。
- 修复保存设置后屏幕文字消失、网页天气湿度双百分号的问题。

### Removed

- 移除 TianAPI 网络请求、TLS 证书链、API key 界面与相关编译选项。

## Unreleased

### Added

- 新增 Windows x64 原生界面模拟器，直接复用固件的 RGB565 显示逻辑、字体、天气图标、温湿度图标和三套动画资源。
- 新增交互式天气/DHT/AQI/亮度/旋转/动画控制、无窗口截图与内置自检。
- 新增固定场景渲染哈希、资源解码和边界测试，以及独立 Windows CI 构建与便携 ZIP 打包。
- 新增 PowerShell 一键构建、测试、打包脚本和中文安装使用说明；模拟器明确不替代网络、外设时序与真机验收。

### Fixed

- 修复 Windows 模拟器颜色与真机不一致：240 × 240 ST7789 在 TFT_eSPI 下使用 BGR 子像素顺序，模拟器原先按 RGB 输出，红蓝通道对调。
- 模拟器小时数字坐标与固件对齐为 15/55，分钟与秒坐标不变；两个固定场景的渲染哈希同步更新。

## 1.5.3 - 2026-08-04

### Changed

- Reduced the calendar VLW font from 245 to the exact 100-glyph runtime manifest while preserving every retained metric, bitmap, footer byte, spacing metric, and replacement glyph. The font payload fell from 69,384 B to 32,900 B.
- Replaced dynamically constructed clock line atoms with byte-identical POD tables in `PROGMEM`; all 1,333 drawing triples are protected by a canonical SHA-256 regression test.
- Pinned an array-only TJpg_Decoder 1.1.0 variant. The Tiny JPEG core is byte-identical to upstream, while unused LittleFS/SPIFFS/SD members, overloads, and dependencies are no longer linked.
- Stopped forcing unused newlib float `printf`/`scanf` implementations into the image; actual references would still be resolved normally.
- Removed dead lunar snapshot strings, duplicate JSON helper implementations, duplicate JPEG setup calls, unused banner state, and repeated serial log-prefix template bodies.

### Added

- Added strict VLW parser limits matching TFT_eSPI, an explicit calendar glyph manifest, exact font/clock asset checks, and validation for all 71 bundled JPEG frames.
- Added compile targets for the astronaut and Hu Tao animation variants and a 925,000 B default `firmware.bin` CI budget.

### Validation

- Default ESP8266 build changed from 983,012 B Flash / 47,624 B RAM to 907,464 B Flash / 41,760 B RAM: 75,548 B less Flash and 5,864 B less static RAM, with EEPROM, display, network, TLS, serial, button, and feature semantics unchanged.

## 1.5.2 - 2026-08-03

### Fixed

- Accepted decimal live temperatures returned by weather.com.cn (for example `33.9`) instead of rejecting the complete weather snapshot and leaving the top, temperature, and humidity areas blank.
- Made live weather text, weather code, city name, wind, and AQI resilient to optional-field variation while retaining strict validation for required numeric data.
- Replaced the disabled-by-default TianAPI TLS path with validation against the bundled DigiCert Global Root G2 and explicitly supplied the synchronized TimeLib UTC time to BearSSL; an explicitly configured leaf fingerprint still overrides the trust anchor.
- Removed the misleading `TLS未开` display state. A configured API key now attempts secure root-validated TLS and preserves the previous snapshot on failure.
- Accepted both padded Gregorian dates and TianAPI's documented non-padded lunar `YYYY-M-D` dates without weakening calendar-day validation.

### Added

- Added native decimal-temperature regression coverage and a SHA-256 integrity test for the bundled official TLS root certificate.
- Added field-specific serial diagnostics for rejected weather responses.
- Added a font-verified `WEATHER WAIT` first-start banner and detailed HTTPS failure diagnostics.

## 1.5.1 - 2026-08-03

### Fixed

- Fixed blank calendar frames after the lunar summary by selecting only non-empty carousel pages; the weather carousel now uses the same bounded state machine.
- Added width-aware horizontal paging for calendar and weather banners so valid long text is no longer clipped by the 150-pixel viewport.
- Rejected partial or incorrectly typed TianAPI results before updating any lunar display field, while keeping `jieqi` optional as documented by the provider.
- Preserved the last complete lunar snapshot across network, JSON, business-code, and date-format failures.
- Reported distinct unconfigured-key, unconfigured-TLS, and temporarily unavailable lunar states using only glyphs present in the compact calendar font.
- Rendered lunar months numerically, with `L` for leap months, avoiding missing 正/腊/闰 glyphs in the compact font.
- Rejected malformed weather values and missing/incorrectly typed required weather fields before drawing; wind remains an optional all-or-nothing page.
- Replaced unsupported dynamic weather glyphs with a visible marker instead of silently dropping them.
- Fetched lunar data during the first connected startup cycle instead of waiting for the next periodic refresh.
- Handled every TFT sprite allocation failure without drawing through a null buffer; banner failures also preserve carousel state.

### Changed

- Replaced rapid TianAPI retry behavior with bounded exponential backoff from 1 to 16 minutes.
- Split periodic NTP, weather, and lunar work into cooperative stages so UI tasks get control between blocking network operations.
- Rebuild calendar `String` pages only when the date, time status, or lunar snapshot changes; replaced the per-refresh weekday `String` array with static text.
- Released the DHT smooth font after each completed sensor frame to reduce retained heap pressure.
- Added maximum-heap-block and heap-fragmentation diagnostics to serial status output.
- Added executable native display-logic tests plus carousel, marquee, weather-range, and VLW glyph-coverage cases.
- Updated the official checkout and Python setup CI actions to their Node 24 releases.

## 1.5.0 - 2026-08-02

### Added

- Device status (`0x00`) and immediate network refresh (`0x08`) serial commands.
- Persistent weather interval and safe one-line forms for every parameterized serial command.
- CRC16/version validation for the legacy-compatible Wi-Fi EEPROM layout.
- Compile-only Unity tests for display/configuration boundary logic and a feature build matrix.
- GitHub Actions coverage for clean Linux builds, feature variants, tests, and repository hygiene.
- Deterministic, current-Pillow animation generator and strict font conversion test suite.

### Fixed

- Declared and pinned every direct PlatformIO dependency and moved the complete TFT setup into project build flags.
- Bounded Wi-Fi, HTTP, configuration portal, and NTP waits; unified periodic network ownership and radio sleep cleanup.
- Removed plaintext Wi-Fi password/API-key logs and insecure HTTP time fallback.
- Replaced hand-written HTTPS response parsing with `HTTPClient`; TianAPI now fails closed unless a TLS fingerprint is configured.
- Validated NTP source, mode, stratum, timestamp range, and request cookie.
- Rejected incomplete weather responses before drawing; fixed 100% humidity, negative temperature bars, three-digit weather codes, and AQI thresholds.
- Made brightness endpoints persistent, validated every Web/serial setting, and repaired immediate city switching.
- Made Web-disabled, DHT-enabled, and animation-disabled builds compile again.
- Fixed animation PROGMEM access, frame-count drift, and two out-of-bounds astronaut frame lengths.
- Fixed Linux case-sensitive `weatherNum.h` include.

### Changed

- Button click now cycles brightness instead of rebooting; long click still resets Wi-Fi.
- Default weather interval is 10 minutes and is restored from EEPROM when valid.
- Removed obsolete test sketches, empty Wi-Fi module, broken Wokwi placeholders, downloaded dependencies, CMake scratch trees, and machine-specific editor files.
- Repository-generated dependencies and build products are ignored rather than committed.
