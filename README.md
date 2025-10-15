# ESP32 学习工程（代码可复用）

本项目是一个用于学习和实验的 ESP32 平台工程。作者已停止继续更新：保留当前代码、接口和未完成的功能，允许他人复制、修改并复用于新设备或二次开发。本 README 致力于说明项目目的、已实现功能、未完成功能（标记并定位到源码），以及如何复用/构建/烧录。

## 一、项目目的

- 快速搭建基于 ESP32 + TFT + TF 卡 + 采集键盘输入的学习平台。
- 实现一个交互式命令行（通过串口）用于执行自检、TF 卡浏览、WiFi 配置等基本功能。
- 提供可复用的模块（SD 管理、WIFI 管理、蓝牙/ESPNOW/设备管理等）作为后续设备适配的基础。

> 注意：本项目旨在教学/示例用途，flash 空间已超过板子容量（见源码注释），因此某些显示/功能在开发板上无法完全启用或已被弃用。

## 二、当前总体状态（摘自源码）

- 开发框架：PlatformIO + Arduino (espressif32)
- 主文件：`src/main.cpp`
- 关键库目录：`lib/Manager/`（包含 BTManager、WIFIManager、SDManager、ESPNOWManager 等实现）
- 平台配置：`platformio.ini`（使用 `esp32dev`，分区表 `max_flash.csv`）

## 三、已实现（Done）功能清单

以下功能在当前代码中可找到并已实现（至少在源码层实现并可调用）：

- 串口交互命令行（通过 `Serial`）：在 `src/main.cpp` 中的 `scheduler()` 和 `loop()`。
  - 常用命令：`help`、`cls`、`check`、`rst`、`wifi`、`tf`（输入后会调用对应模块或打印提示）。
  - 功能入口：`Getinput_blocking()` 用于阻塞式读取用户输入。

- 自检流程（check）：函数 `check_self()` 在 `src/main.cpp`，会进行键盘（I2C）自检与 TF 卡初始化，并打印 TF 卡文件树（`TFCard.printtree("")`）。

- TF 卡（SD）基本初始化与文件树打印：实现见 `lib/Manager/SDManager.*`，在 `main.cpp` 中通过 `TFCard.SDinit(CS)` 和 `TFCard.SD_setting()` 调用。

- WiFi 初始化（AP+STA 模式）与基础设置入口：在 `main.cpp` 的 `setup()` 中初始化 WiFi（`WiFi.softAP(...)`、`WiFi.setSleep(false)`），并提供 `WIFI_setting()` 命令入口（实际逻辑在 `lib/Manager/WIFIManager.*`）。

- 全局硬件/引脚定义与共享变量：在 `lib/Manager/Globals.h` 声明（如 `CS`, `Keyboardaddress`, `TFT_eSPI tft` 等）。

以上功能在源码中可定位。它们的目的主要是提供交互式基础与外设抽象，便于移植与扩展。

## 四、未完成 / 占位（TODO）功能（Marked TODO）

代码中有很多明确的 TODO 注释与占位入口，下面列出这些未完成的功能、源码定位与建议优先级：

1. 文件管理（File operations） — 部分实现

    - 位置：`lib/Manager/SDManager.*`、`main.cpp` 中的 TF 卡调用处

    - 状态：当前只能用于获取文件数量与打印文件树，文件读写、重命名、删除、目录操作等未完全实现。

    - 建议：完善 SDManager 的文件 API（read, write, mkdir, remove, rename），并在 `tf` 命令中添加交互子命令。

2. 显示器功能（Display） — 未能在当前板子上正常工作

    - 位置：`TFT_eSPI` 配置（可能在 `User_Setup.h` 或 `lib` 的配置中），以及项目中对 `tft` 的调用点。

    - 状态：作者在注释中说明屏幕损坏或驱动异常，许多显示相关功能被禁用或放弃。

    - 建议：先修复硬件或使用支持的显示屏与 `TFT_eSPI` 配置，再恢复 UI/游戏/图片显示功能。

3. 远程控制（RC / Remote control） — 未实现

    - 位置：`main.cpp` 的 `scheduler()` 中有 `rc` 命令占位

    - 建议：如果需要，可实现基于 WiFi TCP/UDP 或 ESP-NOW 的远程控制逻辑。

4. 音乐播放（music） — 未实现

    - 位置：`scheduler()` 的 `music` 命令处

    - 建议：添加软/硬件音频播放模块（I2S、DAC 或外部解码芯片），并集成到 SD 管理中读取音频文件。

5. 脚本引擎（script） — 未实现

    - 位置：`scheduler()` 的 `script` 命令处

    - 建议：可引入简易脚本解释器（基于 TinyJS、lua 或自实现），用于批量执行 SD 上的脚本命令。

6. 游戏框架（game） — 未实现（与显示器相关）

    - 位置：`scheduler()` 的 `game` 占位

    - 建议：依赖显示功能，完成屏幕后实现小游戏或示例框架。

7. 文档查看器（doc） — 未实现（仅为占位）

    - 位置：`scheduler()` 的 `doc` 占位

    - 建议：实现 TF 卡中文件浏览 + 简易文本查看器（显示受屏幕功能限制）。

8. 设备管理（device） — 未实现

    - 位置：`scheduler()` 的 `device` 占位

    - 建议：实现设备信息展示、固件升级入口、硬件配置保存/恢复等。

9. 蓝牙（bt）与 ESP-NOW — 部分/占位

    - 位置：`lib/Manager/BTManager.*`、`ESPNOWManager.*`、`main.cpp` 中有 `esp_now_init()` 以及 `bt` 命令位置

    - 状态：ESPNOW 初始化调用存在，但完整逻辑可能未完善；蓝牙命令被注释或占位。

    - 建议：查看并完善 `lib/Manager/ESPNOWManager.*`、`BTManager.*` 的具体实现与示例。

10. FTP、USB MSC、远程更新（FTP / USB MSC / OTA） — 未实现或弃用

    - 位置：源码中有 TODO 注释提及 FTP、USB MSC 功能

    - 建议：根据需求选择实现（例如 OTA via HTTP/FTP，或实现 USB MSC 需支持底层 USB 主机/设备规范，复杂度高）。

11. 脚本/自动化与指令增强（例如非阻塞指令、多任务脚本）

    - 位置：核心调度器（`scheduler`）当前为同步阻塞模型；注释中提及“阻塞类/非阻塞类命令”设计。

    - 建议：重构指令调度，支持任务队列、优先级与回调以允许并发/非阻塞命令运行。

优先级建议（短期到长期）：修复 TF 文件操作 -> 修复或替换显示屏 -> 完善 WiFi/远程控制/ESPNOW -> 添加音频/脚本/游戏。

## 五、关键源码文件与简单说明

- `src/main.cpp`：程序入口；串口命令调度；自检逻辑；WiFi/ESP-NOW 初始化。
- `platformio.ini`：PlatformIO 配置，使用 `esp32dev` 与 `max_flash.csv` 分区（注意 flash 空间限制）。
- `lib/Manager/SDManager.*`：TF/SD 卡管理（初始化、文件树打印等）。
- `lib/Manager/WIFIManager.*`：WiFi 设置与管理（`WIFI_setting()` 的实现处）。
- `lib/Manager/BTManager.*`、`ESPNOWManager.*`：蓝牙与 ESP-NOW 管理（部分实现/占位）。
- `lib/Manager/Globals.h`：全局常量、外设引脚声明与全局对象声明（如 `tft`、`MAC` 等）。
- `include/`：放置公共头文件（`MainInclude.h` 等可能位于此处或 `lib/Manager` 目录中）。

（如果需要，我可以进一步逐个打开这些文件并把每个函数/类的职责写清楚。）

## 六、如何把本项目复用到新设备（快速指南）

1. 准备硬件：确保目标板的 flash/psram 与外设（TFT、SD 卡、键盘、音频）匹配。
2. 修改引脚定义：在 `lib/Manager/Globals.h` 或 `MainInclude.h` 中调整 `CS`、`SCK/MISO/MOSI`、I2C 引脚等。
3. 检查 `platformio.ini`：根据目标板修改 `board`、`board_build.flash_size`、`board_build.psram_size` 与 `partition`。
4. 编译并烧录：使用 PlatformIO（见下文命令）。
5. 测试自检：通过串口输入 `check` 验证键盘与 TF 卡是否可用。

## 七、构建与运行（PlatformIO）

在项目根目录（含 `platformio.ini`）下，使用 PlatformIO 命令：

（适用于 Windows PowerShell）

```powershell
pio run
pio run -t upload
pio device monitor -b 115200
```

如果使用 VS Code 的 PlatformIO 插件，也可以直接点击 Build / Upload / Monitor。

注意：由于分区与 flash 空间限制，某些功能或库可能导致闪存溢出（源码注释中已出现“Flash 用尽”的提示）。如果遇到 flash 溢出：

- 移除不必要的库或功能（例如图片/显示/音频相关大资源）。
- 使用合适的 partition 表或更大 flash 的板子。

## 八、快速上手（Try it）

1. 连接开发板，打开串口终端（115200 速率）。
2. 重启设备，查看串口自检输出，或在提示符下输入 `help` 获取命令列表。
3. 运行 `check` 来进行自检，`tf` 来进入 TF 卡设置（查看/格式化等需要在 SDManager 中补充）。

## 九、下一步建议（可选，优先级）

1. 完善 SD 文件操作（高优先级）。
2. 修复或替换 TFT 驱动并恢复显示功能（中优先级，影响游戏/图片显示）。
3. 为 `scheduler` 添加非阻塞任务队列与脚本/批处理支持（中高优先级）。
4. 视需求实现远程控制（WiFi/ESP-NOW）与音频播放模块（低中优先级）。

## 十、版权与许可

此仓库为个人学习项目。复制与二次开发请遵循原作者在仓库中可能声明的许可（若无声明，默认请联系原作者或在复用时注明来源与作者）。

本项目遵循MIT协议, 大量的垃圾注释尽管没有什么用处, 但是也可以用来学习
本项目使用了两个设备, 一个是M5stack 的小键盘, 一个是CYD开发板