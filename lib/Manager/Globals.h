#ifndef GLOBALS_H
#define GLOBALS_H

#include "MainInclude.h"

// 硬件引脚定义
#define CS 5
#define Keyboardaddress 0x5F

// 全局对象声明
extern TFT_eSPI tft;

// 全局变量声明
extern const uint8_t MAC[6];
extern String check_code;
extern String ssid;
extern String password;
extern int8_t channel;
extern int8_t ssid_hidden;
extern int8_t max_connection;

// 函数声明
bool check_self();
void scheduler(String command);

#endif