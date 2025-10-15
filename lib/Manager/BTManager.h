/**
 * @file BTManager.h
 * @brief 蓝牙功能调度器 - 函数式轻量实现
 * @date 2025-10-04
 * 设计原则：一个功能，一个函数，内部完成初始化和清理。
 */

#ifndef BTMANAGER_H
#define BTMANAGER_H

#include "MainInclude.h"

// 注意：各模式状态（如inMouseMode）现由各自功能函数管理，不设为全局变量。

// ===== 蓝牙全局配置参数结构体 =====
struct BluetoothConfig
{
    String deviceName = "ESP32-BluetoothDevice"; // 默认设备名称
    String pinCode = "123456";                   // 默认配对码
    // 可根据需要添加更多参数，如广播间隔、功耗等
};

extern BluetoothConfig btConfig; // 声明全局配置实例

// ===== 核心功能函数 =====
// 设置
void bluetooth_global_setup(); // 现在此函数将配置btConfig

// 模拟：鼠标
void mouse_keyboard_control(); // 【核心】键控鼠标功能（阻塞式，含完整初始化和清理）

// 模拟：音频（预留）
void audio_source_setup();
void audio_sink_setup();

// 模拟：键盘（预留）
void keyboard_keyboard_control();
void keyboard_touch_control();

// 模拟：手柄（预留）
void joystick_setup();

// 调度器
void BT_setting(); // 主交互菜单

#endif // BTMANAGER_H