#ifndef OUTPUT_H
#define OUTPUT_H

/**
 *  @file output.h
 *
 *  本头文件旨在创建需要的显示功能
 *  但是需要注意, 所有的显示需求均要根据串口和屏幕适配, 几乎无法套用
 *  基于滚动:
 *      cls:
 *          屏幕 - 清屏, 真正意义上的
 *          串口 - 清屏, 默认滚动
 *      print:
 *          屏幕 - 长字符累加
 *          串口 - 滚动累加
 *      println:
 *          屏幕 - 自动长字符换行累加
 *          串口 - 自动滚动累加
 *  基于屏幕:
 *      待
 *  基于串口:
 *      待
 *
 *  为了实现多数据适配以及更加方便的排版, 本程序会重写很多函数, 注意使用方案, 后续开发需要注意重写内容
 */
#include "MainInclude.h"

/*
程序应该基于类编写, 提供更加方便的控制, 故此, tft和lvgl的部分功能将会由本程序接管
*/

enum class outputok
{ // 没啥用, 但是先设着
    TFT_OK
        SERIAL_OK
}

class output
{
public:
    // 0- 所有输出 1- 仅屏幕 2- 仅串口 返回值为成功与否
    // 第一部分, 符合基本需求
    bool cls(int8_t mode = 0);
    bool println(String text, int8_t mode = 0);
    bool print(String text, int8_t mode = 0);

    // 第二部分, 重写符合需求
    bool println();
    bool print();

private:
}

extern output OUTutils;

#endif