#include "MainInclude.h"

String Getinput_blocking(bool display)
{
    String inputString = "";
    bool stringComplete = false;

    while (!stringComplete)
    {
        if (Wire.requestFrom(Keyboardaddress, 1) > 0)
        {
            while (Wire.available())
            {
                char getone = Wire.read();

                // 处理退格键
                if (getone == 0x08)
                {
                    if (inputString.length() > 0)
                    {
                        inputString.remove(inputString.length() - 1);
                        if (display)
                            Serial.print("\b \b");
                    }
                    continue;
                }

                // 处理正常字符
                if (getone != '\r' && getone != 0x00)
                {
                    inputString += getone;
                    if (display)
                        Serial.print(getone);
                }

                // 处理回车键
                if (getone == '\r')
                {
                    stringComplete = true;
                    if (display)
                        Serial.println();
                }
            }
        }
        delay(10);
    }
    return inputString;
}

String Getinput_quick(bool display, int8_t end_char, const String &exit_word)
{
    String inputString = "";     // 存储输入字符串
    bool stringComplete = false; // 退出标志

    while (!stringComplete)
    {
        // 请求1字节数据 from keyboard at address 0x5F
        if (Wire.requestFrom(Keyboardaddress, 1) > 0)
        {
            while (Wire.available())
            {
                char c = Wire.read(); // 读取字符

                // 忽略空字符和回车符（快速输入模式下不需回车终止）
                if (c == 0x00 || c == '\r')
                {
                    continue;
                }
                // 处理退格键 (0x08)
                if (c == 0x08)
                {
                    if (inputString.length() > 0)
                    {
                        inputString.remove(inputString.length() - 1);
                        if (display)
                        {
                            Serial.print("\b \b"); // 回显退格效果
                        }
                    }
                    continue; // 退格处理完后继续循环
                }
                // 处理正常字符
                inputString += c;
                if (display)
                {
                    Serial.print(c); // 回显
                }
                // 检查退出条件
                // 1. 单个字符退出检查
                if (c == end_char)
                {
                    stringComplete = true;
                    if (display)
                        Serial.println(); // 退出时换行
                    break;
                }
                // 2. 字符串退出词汇检查（仅当exit_word非空时）
                if (exit_word.length() > 0 && inputString.endsWith(exit_word))
                {
                    stringComplete = true;
                    if (display)
                        Serial.println(); // 退出时换行
                    break;
                }
            }
        }
        delay(1); // 短暂延迟避免CPU过载
    }
    return inputString;
}