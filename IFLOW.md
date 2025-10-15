# ESP32 2.8英寸TFT开发板项目指南

## 项目概述

本项目是为基于ESP32芯片和2.8英寸ILI9341 TFT显示屏的开发板（型号：ESP32-2432S028R）构建的固件。项目使用Arduino框架进行开发，并通过PlatformIO进行构建和依赖管理。

核心功能包括：
- 初始化并配置240x320像素的TFT显示屏
- 在屏幕上显示文本
- 通过I2C总线读取外接键盘模块（地址0x5F）的输入

主要技术栈：
- **平台**: Espressif ESP32
- **框架**: Arduino
- **构建工具**: PlatformIO
- **显示库**: TFT_eSPI
- **通信**: I2C (用于键盘), Serial (用于调试)

## 硬件配置

根据代码和配置文件，硬件连接如下：

- **TFT显示屏**:
  - 使用 `ILI9341_2_DRIVER` 驱动
  - 分辨率: 240x320
  - 引脚配置 (在 `.pio/libdeps/esp32dev/TFT_eSPI/User_Setup.h` 中定义):
    - `TFT_MISO`: 12
    - `TFT_MOSI`: 13
    - `TFT_SCLK`: 14
    - `TFT_CS`: 15
    - `TFT_DC`: 2
    - `TFT_RST`: -1 (连接到开发板复位)
    - `TFT_BL`: 21 (背光控制)

- **I2C键盘**:
  - I2C地址: `0x5F`
  - SDA: GPIO 22 (在`main.cpp`中通过`Wire.begin(22,27)`设置)
  - SCL: GPIO 27

- **串口调试**:
  - 波特率: 115200

## 构建与上传

本项目使用PlatformIO进行管理。确保已安装PlatformIO Core或PlatformIO IDE。

### 构建项目

```bash
pio run
```

### 上传固件到ESP32

```bash
pio run --target upload
```

### 监控串口输出

```bash
pio device monitor
```

## 代码结构

- `platformio.ini`: PlatformIO项目配置文件，定义了平台、开发板、框架和依赖库。
- `src/main.cpp`: 主程序文件，包含初始化TFT显示屏和读取I2C键盘的逻辑。
- `lib/`: 用于存放项目私有库（当前为空）。
- `include/`: 用于存放项目头文件（当前为空）。
- `doc/`: 包含开发板相关文档，如用户手册、规格书、原理图等。

## 开发说明

1. **TFT库配置**: TFT_eSPI库的配置位于 `.pio/libdeps/esp32dev/TFT_eSPI/User_Setup.h`。此文件已在项目中针对ESP32-2432S028R开发板进行了预配置。如果需要修改显示参数或引脚，请编辑此文件。

2. **添加新功能**: 新的逻辑应添加到 `src/main.cpp` 的 `loop()` 函数中。如需添加新的外设或功能，可能需要在 `setup()` 中进行初始化。

3. **依赖管理**: 项目依赖在 `platformio.ini` 的 `lib_deps` 部分声明。添加新库时，请在此处添加。

4. **调试**: 使用 `Serial.println()` 进行调试，通过 `pio device monitor` 查看输出。