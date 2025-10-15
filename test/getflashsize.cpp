#include <Arduino.h>

void setup()
{
    Serial.begin(115200);

    // 获取并打印Flash大小
    uint32_t flashSize = ESP.getFlashChipSize();
    Serial.printf("Flash 总大小: %u 字节 (约 %.2f MB)\n", flashSize, (float)flashSize / (1024 * 1024));
}

void loop()
{
    // 空循环
}