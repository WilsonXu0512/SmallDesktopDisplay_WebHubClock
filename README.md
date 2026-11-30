# SmallDesktopDisplay_WebHubClock

基于 ESP8266 NodeMCU 与 240 × 240 ST7789 彩屏的桌面天气时钟固件。当前版本为 **WebHubClock 2.1.2（个人定制版）**，使用 Arduino 框架和 PlatformIO 构建。

本项目最初基于 [chuxin520922/SmallDesktopDisplay](https://github.com/chuxin520922/SmallDesktopDisplay) 与 [SmallDesktopDisplay_PIO](https://github.com/KittenCN/SmallDesktopDisplay_PIO) 修改，并保留了原作者及历次贡献者署名。当前仓库为 [WilsonXu0512/SmallDesktopDisplay_WebHubClock](https://github.com/WilsonXu0512/SmallDesktopDisplay_WebHubClock)。

## 声明

- 本项目主要由 **AI 自动编程** 协助完成。虽然已做本地编译、自动化测试与真机验证，但**不保证没有 Bug**。发现问题欢迎反馈，但不提供稳定性承诺。
- 本固件以 **作者自用** 为主要目的，功能取舍围绕个人使用习惯展开，**不保证适合所有人和所有设备**。请按需评估后再决定是否刷机。
- 固件依赖第三方公开接口获取天气和时间，接口变更或网络环境差异都可能影响显示效果；上游接口不可用时设备会离线运行。
- 刷机有风险。请自行备份配置，尤其是 Wi-Fi 与亮度设置；作者不对因使用本固件造成的设备损坏或配置丢失负责。

## 内容来源说明

本 README 按来源标注，方便区分原作者成果与本项目改动：

- **`[上游]`**：来自 chuxin520922 / KittenCN 原项目的设计、代码、资源与说明，版权归原作者及历次贡献者所有。
- **`[本项目新增]`**：本项目在开源版本基础上新写的功能与文档。
- **`[本项目修改]`**：上游已有、但本项目改过行为或实现的部分。
- **`[本项目扩展]`**：保留上游机制，本项目追加了字段或内容。
- 未单独标注的通用操作说明（如编译命令、串口速率）同时适用于上游与本项目。

| 模块 | 来源 | 说明 |
| --- | --- | --- |
| 天气时钟主体、ST7789 屏幕驱动、硬件接线 | `[上游]` | 沿用原项目的显示框架与引脚定义 |
| 天气接口、AQI 分级、天气图标、JPEG 动画素材 | `[上游]` | 数据源与资源沿用原项目 |
| 串口命令体系、DHT11 可选功能 | `[上游]` | 保留原命令，参数边界另做校验 |
| WiFiManager 配网 | `[上游]` + `[本项目修改]` | 改为 Wi-Fi 常连；长按 2 秒进配网且不清配置 |
| 农历 | `[本项目新增]` | 移除原 TianAPI 网络接口与 key，改为本地算法 |
| 网页管理后台 | `[本项目新增]` | 状态、设置、定时亮度、快捷操作、城市名搜索 |
| 亮度体系 | `[本项目修改]` | 范围 0–255；触摸由固定 6 档改为网页可配 4 组；触摸为临时覆盖，不改基准亮度 |
| IP 横幅、状态刷新按钮、保存结果提示 | `[本项目新增]` | 围绕自用体验补充 |
| CI、云端 Release、测试与模拟器工具 | `[本项目新增]` | 本项目自建的验证与发布链路 |

以下为本项目在开源版本基础上做的定制（均为 `[本项目新增]` 或 `[本项目修改]`）：

- **加入网页管理后台**：浏览器直接改亮度、方向、城市、刷新间隔、定时亮度、动画和四组触摸亮度；支持按城市名搜索、手动刷新状态、保存结果反馈与快捷操作
- **WiFi 常连**：不再在请求结束后关闭射频，后台随时可访问
- **定时亮度**：可设置时段自动降低亮度，支持跨午夜
- **亮度范围 0–255**：数值越大越亮，旧设置启动时自动换算；触摸按键为网页可配的四组循环，且只临时改变当前亮度，定时结束或重启后仍回到网页后台设定的基准亮度
- **本地农历**：农历年月日、干支、生肖、节气全部本地计算，不需要任何 API key
- **动画可选**：太空人、胡桃、初音未来三套动画全部编入固件，网页后台即时切换并持久化；
- **日期横幅显示本机 IP**：与天气横幅条数对齐，IP 变化即时刷新
- **长按 2 秒进配网但不清 WiFi**：避免误触丢配置，配网超时自动用原 WiFi 恢复

## 功能

- `[上游]` 24 小时时钟、分钟与秒钟显示；NTP 成功后显示公历日期和星期。
- `[上游]` 自动或手动城市代码，显示实时天气、温度、湿度、风向风力、当日高低温和天气图标。
- `[上游]` 按中国 AQI 指数的六级边界显示空气质量；AQI 缺失时明确显示“未知”。
- `[本项目新增]` **本地农历**：农历年月日、天干地支、生肖和节气由固件自行推算（1901–2099 年），无需联网、无需 key、永不过期。NTP 未校时成功时显示“农历未存”，不会显示错误日期。
- `[上游]` + `[本项目修改]` 右下角 JPEG 帧动画，内置太空人、胡桃和初音未来三套资源，默认太空人，可在网页后台随时切换或完全关闭。
- `[上游]` 可选 DHT11 室内温湿度显示；读数无效时保留上一帧而不绘制 `NaN`。(此功能因开发者无相关功能硬件，未进行实机测试，请注意存在的风险)
- `[上游]` + `[本项目修改]` WiFiManager Web 配网，连接失败时开启限时配置门户；也可编译为 SmartConfig 模式。Wi-Fi 改为常连，长按 2 秒进配网但不清配置。
- `[本项目新增]` **常驻网页管理后台**：运行状态（可手动刷新）、显示设置（含城市名搜索、动画选择、四组触摸亮度）、定时亮度、快捷操作（刷新天气 / 校准时间 / 切换亮度 / 刷新状态 / 重置 WiFi / 重启设备），保存后即时显示成功或失败。
- `[上游]` + `[本项目扩展]` 配置持久化：亮度基准、旋转、天气间隔、城市、DHT 开关、Wi-Fi 凭据、定时亮度参数、动画选择、四组触摸档位值（触摸时的临时亮度不持久化）。
- `[上游]` 串口配置与诊断：状态、空闲堆、最大连续堆块、碎片率、亮度、城市、方向、刷新周期、立即刷新与重启。
- `[上游]` + `[本项目新增]` 重连、HTTP 和 NTP 均有明确超时；后台页面每 15 秒自动刷新状态，也可随时点按钮手动刷新。
- `[上游]` + `[本项目修改]` 天气与日期横幅按实际字体宽度分段横移；上游返回字库未覆盖字符时显示 `-`，不会静默吞字或裁掉整段尾部。日期侧新增本机 IP 一栏。

## 硬件与接线

> **来源**：`[上游]` 屏幕驱动、引脚定义与接线；按钮行为为 `[本项目修改]`（单击四组亮度、长按 2 秒进配网且不清配置）。

默认目标板是 `nodemcuv2`（ESP-12E），屏幕驱动及引脚已经写在 `platformio.ini`，不需要修改下载到 `.pio` 中的 TFT_eSPI 文件。

| 功能 | NodeMCU | GPIO |
| --- | --- | ---: |
| TFT SCK | D5 | 14 |
| TFT MOSI | D7 | 13 |
| TFT CS | D8 | 15 |
| TFT DC | D3 | 0 |
| TFT RST | D4 | 2 |
| TFT 背光 | D1 | 5 |
| 按钮 | D2 | 4 |
| DHT11（可选） | D6 | 12 |

屏幕配置为 ST7789_2、240 × 240、27 MHz SPI。按钮单击按网页后台配置的**四组亮度**循环（首次刷机默认 5 / 55 / 105 / 155）；长按 **2 秒**进入配网门户但**不清 Wi-Fi 配置**，配网超时后自动用原 WiFi 恢复。真正清除 WiFi 配置的操作在网页后台「重置 WiFi」按钮。

## 首次启动、配网与网页后台

> **来源**：`[上游]` EEPROM 配置校验、配网流程与 NTP 同步；`[本项目新增]` Wi-Fi 常连、网页后台、城市名搜索；`[本项目修改]` 长按配网不清配置。

1. 固件先读取经过边界校验的 EEPROM 配置。Wi-Fi 数据使用版本号和 CRC16 检查；旧版 32 + 64 字节布局仍可读取，并在下次成功连接后迁移。
2. 设备尝试连接已保存的网络。默认 Web 配网模式下，失败后开启 `SmallDisplay-<芯片ID>` 配置热点。
3. 配置门户最多开放 180 秒，可设置城市代码、亮度、天气刷新间隔、屏幕方向和可选 DHT11。
4. 联网后同步 NTP 和天气；NTP 校时成功后本地计算农历。Wi-Fi 保持常连，方便随时打开后台。
5. 城市代码填 `0` 时通过 IP 自动识别（设备在局域网时可能无效）；也可填写 `101xxxxxx` 格式的 9 位 weather.com.cn 城市代码，或在网页后台直接输入城市名搜索并点击填入。
6. 若误按长按键进入配网，不改动 WiFi 直接等待 180 秒超时，设备会用已保存的 WiFi 自动恢复。

配置门户超时或上游不可用时，设备继续以离线界面运行，不会无限卡在主循环中。

### 网页管理后台

> **来源**：`[本项目新增]` 整套常驻后台页面与接口，上游固件没有网页管理后台。

连上同一个网络后，在浏览器输入设备 IP（配网成功后串口会打印）即可打开后台，无需密码。

| 区域 | 内容 |
| --- | --- |
| 运行状态 | WiFi、运行时间、空闲内存、当前亮度、城市、天气刷新间隔、定时亮度状态、天气快照；右上角「刷新运行状态」可随时手动刷新 |
| 显示设置 | 屏幕亮度 0–255（定时结束与重启后恢复的基准）、显示方向 0–3、9 位城市代码（支持按城市名搜索）、天气刷新 1–60 分钟、动画选择、四组触摸亮度；保存后立即完整重绘屏幕。底部折叠的「高级选项」可切换颜色顺序 BGR/RGB，仅在更换屏幕且颜色偏色时使用 |
| 定时亮度 | 开关、亮度 0–255、开始小时、结束小时；**开始小时大于结束小时即跨午夜**，例如 23 到 7 表示晚 11 点到早 7 点降亮度 |
| 快捷操作 | 刷新天气、校准时间、切换亮度、刷新状态、重置 WiFi、重启设备（后两项有二次确认） |

「保存设置」和「保存定时」按钮旁会即时显示结果：绿色「保存成功」，或红色「保存失败：原因」。触摸亮度四组中某组留空时，保存时按本次的屏幕亮度写入。触摸按键只临时改变当前亮度，不修改网页设定的屏幕亮度；进入或离开定时时段、重新保存亮度或设备重启后，都会回到网页设定的亮度。

> **颜色顺序（高级选项）**：默认 `BGR`，与当前 240×240 ST7789 屏匹配，保持原有配色不变。只有更换过屏幕、且颜色出现红蓝对调时才需要切到 `RGB`；切换后需重启设备生效，网页会即时提示。当前屏幕请勿改动此项，否则颜色会变反。

页面每 15 秒自动刷新状态，也可手动点「刷新运行状态」。后端路由为 `/`、`/api/status`、`/api/set`、`/api/plan`、`/api/act`。城市名搜索使用浏览器加载中国天气网 `city.js` 后在本地匹配，不经过设备，也不需要额外 API key。

#### 界面截图

以下为真机浏览器实际访问的后台页面。截图时设备仍是旧固件（页面顶部显示 `SDD V2.1.0`），主要布局和操作项与 WebHubClock 2.1.2 一致；2.1.2 在「显示设置」底部额外增加了折叠的高级选项。

![网页管理后台完整页面](docs/screenshots/web-admin-full.png)

运行状态（可手动刷新）：

![运行状态](docs/screenshots/web-admin-status.png)

显示设置（含城市名搜索、动画选择、四组触摸亮度）：

![显示设置](docs/screenshots/web-admin-settings.png)

定时亮度（支持跨午夜）：

![定时亮度](docs/screenshots/web-admin-schedule.png)

快捷操作：

![快捷操作](docs/screenshots/web-admin-actions.png)

亮度范围统一为 **0–255，数值越大越亮**。从旧版 0–100 升级时，首次启动会自动按比例换算（例如 50 → 128），定时亮度的旧设置同样换算；刷机后无需手动重设。

## 数据源与安全边界

> **来源**：`[上游]` NTP 与天气接口、Wi-Fi 凭据存储说明；`[本项目修改]` 农历改为本地计算、移除 TianAPI key，后台页面与配网热点边界由本项目补充。

- 时间：`ntp.aliyun.com`、`ntp.tencent.com`、`pool.ntp.org`。固件验证响应来源、NTP 模式、stratum、时间范围和请求 cookie，不再接受明文 HTTP 时间降级。
- 天气与城市：weather.com.cn 的 HTTP 接口。该接口不提供 TLS，因此天气数据没有传输完整性保证；失败或格式变化时保留已有画面。
- 农历：**完全本地计算**。万年历数据表来自 MIT 许可的 `lib/Nongli`（JADE-Jerry/nongli），干支与节气算法由本项目实现并用 `cnlunar` 交叉校验；支持 1901–2099 年。已移除原 TianAPI 网络请求、TLS 证书和 key 依赖。
- Wi-Fi 密码存储于 ESP8266 EEPROM 模拟区，未做静态加密；具备芯片物理访问能力的人员仍可能读取。串口日志不会输出密码。**农历已不再需要 API key。**
- 配网热点当前不设密码，但使用设备唯一 SSID 且仅在连接失败时限时开放；网页后台绑定在已连接的局域网内。请在可信环境中完成首次配置。

## 固件下载（GitHub Release）

> **来源**：`[本项目新增]` GitHub Actions 云端编译、Release 发布与 `SHA256SUMS.txt` 校验流程。

云端编译的固件发布在：

**https://github.com/WilsonXu0512/SmallDesktopDisplay_WebHubClock/releases/tag/2.1.2**

- 文件名：`WebHubClock_V2.1.2.bin`
- 附带 `SHA256SUMS.txt`，下载后可核对完整性
- 每次推送 `main` 或打 `v*` 标签时，GitHub Actions 自动重新编译并更新该 Release；也可在 Actions 页面手动触发
- 2.1.2 的新增内容见 [`CHANGELOG.md`](CHANGELOG.md) 的 2.1.2 章节；2.1.1 的修复见 2.1.1 章节，2.1.0 相对 2.0.0 的新增与修复见 2.1.0 章节
- 烧录到 **0x0** 地址，**不要勾选“全片擦除”**，否则 WiFi 配置和定时亮度设置会丢失；无需重新配网

## 构建、上传与串口

安装 [PlatformIO](https://platformio.org/) 后在仓库根目录执行：

```powershell
pio run -e esp12e
pio run -e esp12e -t upload
pio device monitor -b 115200
```

所有直接依赖均在 `platformio.ini` 精确锁定。正常构建会生成：

- `.pio/build/esp12e/firmware.bin`：常规 ESP8266 上传镜像；
- `.pio/build/esp12e/firmware.elf`：符号和调试信息；
- `.pio/build/esp12e/firmware.hex`：由 `extra_script.py` 额外生成，供需要 Intel HEX 的烧录流程使用。

当前默认构建使用 43,552 B RAM（53.2%）和 893,212 B 应用 Flash（85.5%），`firmware.bin` 为 897,360 B。2.1.0 把三套动画全部编入固件并加入城市搜索与小数点字形，2.1.1 只改亮度状态机、体积基本不变，仍低于 CI 的 925,000 B 上限；新增图片、字体或依赖前仍须重新检查容量。

固件内的 JPEG 全部来自 `PROGMEM` 数组，因此项目固定使用 `lib/TJpg_Decoder_ArrayOnly`：Tiny JPEG 解码核心与上游 1.1.0 字节一致，只移除了从未使用的 LittleFS/SPIFFS/SD 文件接口。离线文件系统并不是本项目的固件功能。

## macOS 开发环境

Apple Silicon Mac 可使用 VS Code + PlatformIO IDE 编译固件，并使用 Xcode Command Line Tools 运行原生逻辑测试。

1. 安装 VS Code、`platformio.platformio-ide` 和 Microsoft C/C++ 插件。PlatformIO IDE 自带隔离的 Core/Python，不需要再用系统 pip 安装 PlatformIO。
2. 如果尚未安装 Apple 编译工具，运行 `xcode-select --install`。
3. 用 VS Code 打开仓库根目录，等待 PlatformIO 完成依赖初始化。
4. 在 PlatformIO 终端运行以下验证；普通终端也可使用 `~/.platformio/penv/bin/pio`。

```sh
pio run -e esp12e
pio test -e native_test
```

上传前先通过 `pio device list` 确认 USB 串口，再运行 `pio run -e esp12e -t upload`。串口监视波特率为 115200；不要复制 Windows 的 COM 端口配置到 Mac。未出现 USB 串口时，先检查数据线和开发板 USB 芯片，再根据芯片厂商说明处理驱动。

`.pio/` 和自动生成的 `.vscode/c_cpp_properties.json` 包含本机工具路径，不应跨电脑复制或提交。CMake 的自动配置建议关闭；本仓库的界面模拟器依赖 Windows GDI+ 和 MSVC，目前不能在 macOS 原生构建。

## Windows 原生界面模拟器

仓库提供可交互的 Windows x64 原生模拟器，无需连接 ESP8266 即可预览 240 × 240 屏幕。模拟器直接复用固件中的天气/温湿度 JPEG、三套动画、LineAtom 数字字模、VLW 中文字体以及 AQI/温湿度边界逻辑；右侧控制面板可切换预置天气、亮度、旋转、动画、DHT、温度、湿度和 AQI。

已安装 Visual Studio 的“使用 C++ 的桌面开发”工作负载后，在仓库根目录执行：

```powershell
.\tools\build_simulator.ps1 -Clean -Run
.\tools\test_simulator.ps1 -SkipBuild
.\tools\package_simulator.ps1 -SkipBuild
```

可执行文件位于 `build\simulator\bin\Release`，便携 ZIP 位于 `build\packages`。解压便携包后双击 `SmallDesktopDisplaySimulator.exe` 即可；`SDL3.dll` 需与 EXE 保持在同一目录。完整按键、命令行和模拟边界见 [`simulator/README.md`](simulator/README.md)。

模拟器用于界面与资源回归，不模拟真实 Wi-Fi、网页后台、HTTP、NTP、EEPROM/SPI/DHT 时序、背光 PWM 或 ESP8266 内存压力，因此不能替代真机验收。

## 编译选项

> **来源**：`[上游]` 配网与 DHT 编译开关；`[本项目修改]` `ANIMATION_CHOICE` 改为运行时可选、默认值仅作首次刷机兜底。

编辑 `src/config.h`：

| 选项 | 默认值 | 含义 |
| --- | ---: | --- |
| `ANIMATION_CHOICE` | `1` | 开机默认动画，`0` 关闭，`1` 太空人，`2` 胡桃，`3` 初音未来；运行时以网页后台选择为准 |
| `WEB_CONFIG_ENABLED` | `1` | `1` 使用 WiFiManager，`0` 使用 SmartConfig |
| `DHT_ENABLED` | `0` | 是否编译 DHT11 室内温湿度功能 |
| `DEFAULT_WEATHER_INTERVAL_MINUTES` | `10` | EEPROM 尚无有效值时的更新周期 |

网页管理后台随固件常驻开启，无单独编译开关。

## 串口命令

> **来源**：`[上游]` 命令体系与编号；`[本项目修改]` 亮度范围 0–255、参数边界校验，`0x06` 的 TianAPI key 已失效但保留兼容。

串口速率为 115200。设置类命令既支持交互式两步输入，也支持单行 `命令 参数`、`命令=参数` 或 `命令:参数`。

| 命令 | 参数/行为 |
| --- | --- |
| `0x00` | 输出版本、运行时间、空闲堆、Wi-Fi、城市和配置摘要 |
| `0x01 128` | 亮度 `0-255`（越大越亮） |
| `0x02 101020200` | 城市代码；`0` 为自动识别 |
| `0x03 0` | 屏幕方向 `0-3` |
| `0x04 10` | 天气刷新间隔 `1-60` 分钟，并持久化 |
| `0x05` | 清除 Wi-Fi 配置并重启 |
| `0x06 <key>` | 保留兼容的 TianAPI key 设置项；农历已改为本地计算，**此 key 不再生效** |
| `0x07` | 立即执行 NTP 同步 |
| `0x08` | 立即调度天气和 NTP 刷新 |
| `0x99` | 重启设备 |

无效数字、越界值和附带垃圾字符的参数都会被拒绝；例如 `abc` 不会再被当成合法的 `0`。

## 测试与验证

> **来源**：`[上游]` 固件逻辑测试基础；`[本项目新增]` 字体转换测试、农历基准校验、Windows 模拟器与 CI 编译矩阵。

执行 Python 工具测试：

```powershell
python -B -m unittest discover -s tools/font_translate/tests -v
python -B -m unittest discover -s test/host -v
```

安装了本机 C++ 编译器时，可实际执行不依赖硬件的显示逻辑断言：

```powershell
pio test -e native_test
```

农历算法用 `cnlunar` 作为基准交叉校验，测试向量和脚本在 `tools/lunar_check/`：

```powershell
python tools/lunar_check/verify.py
```

Windows 模拟器还提供 MSVC `/W4 /WX` 构建、真实 JPEG 解码、固定场景 RGB565 哈希和便携包自检：

```powershell
.\tools\test_simulator.ps1
```

在没有连接开发板时，编译 Unity 测试固件但不上传、不等待串口：

```powershell
pio test -e esp12e_test --without-uploading --without-testing
```

编译可选功能矩阵：

```powershell
pio run -e esp12e_smartconfig
pio run -e esp12e_dht
pio run -e esp12e_no_animation
pio run -e esp12e_astronaut
pio run -e esp12e_hutao
```

连接硬件后可去掉 `--without-testing` 并指定上传/测试串口，以实际执行 Unity 断言。发布前还应在真机检查屏幕颜色和旋转、背光、配网/重置、网页后台各项操作、定时亮度跨午夜、天气和 NTP 失败恢复、DHT、按钮，以及至少 24 小时的空闲堆和重连稳定性。本仓库的自动验证只能证明编译、纯逻辑边界和工具行为，不能替代真机验收。

## 字体与动画工具

- [`tools/font_translate`](tools/font_translate/README.md)：安全解析 C 字节数组、提取字模、按字符清单无损精简 VLW/HZK 字体及字符去重。
- [`src/Animate`](src/Animate/README.md)：从 GIF 确定性生成 JPEG 帧头文件；帧数和尺寸表由代码自动校验。

## 目录

```text
src/SmallDesktopDisplay.cpp  主程序、显示、网络与配置流程
src/web_admin.h              网页管理后台与定时亮度逻辑
src/core/                    可独立测试的边界、显示逻辑与本地农历算法
src/Animate/                 动画播放器、资源和生成工具
src/weatherNum/              天气代码到图标的映射
src/font/                    自定义字体资源
lib/TJpg_Decoder_ArrayOnly/  固定版本的 PROGMEM 数组 JPEG 解码器
lib/Nongli/                  MIT 许可的万年历数据表（1901-2099）
simulator/                    Windows 原生界面模拟器、场景与确定性测试
test/test_display_logic/     Unity 边界测试
test/host/                    固件静态资源完整性测试
tools/font_translate/        字体转换工具及 Python 单元测试
tools/lunar_check/            农历算法交叉校验向量与脚本
tools/*_simulator.ps1         Windows 模拟器构建、测试与便携打包脚本
.github/workflows/            CI 与云端编译发布 Release
```

## 许可证

本项目使用 [GNU Affero General Public License v3](LICENSE)。`lib/Nongli` 中的万年历数据表单独使用 MIT 许可，版权归 JADE Software Co., Ltd. 所有，详见该目录内的 `LICENSE` 文件。
