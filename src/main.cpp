/** 以下代码用以创建命令行程序
 *  1. 通过I2C协议与键盘通信
 *  2. 获取键盘输入并打印到串口监视器
 *  3. 主要关注类cmd的界面吧
 *  4. 实现命令记录, 命令反馈, 目前屏幕用不了, 只能用串口监视器
 *  5. 考虑程序结构, 使用函数辅助完成
 *  6. 指令结构分两类, 阻塞类和非阻塞类
 *      阻塞类: 需要等待指令执行完毕, 才能进行下一步操作
 *      非阻塞类: 附加执行, 不等待指令执行完毕
 *  7. 优先考虑阻塞类指令
 *  8. 程序流程如下:
 *      初始化, 自检(键盘, TF卡), 进入主循环
 *      调度器进行指令解析, 实现指令功能
 *  9. 目前实现的指令有:
 *      help: 打印帮助信息
 *      cls: 清屏
 *      check: 重新进行自检
 *      rst: 重启设备
 *      wifi: wifi联网热点控制
 *  10. 设备的flash太小了, 这点空间根本无法完成所有需求的工作, 我现在可能需要优先实现
 *
 *  --------以下为现阶段需实现的功能--------
 *  键盘输入可控 √
 *  键盘设备基本检查 √
 *  TF卡基本检查 √
 *  TODO:文件处理  1/2 主要是目前只能用于获取文件数量, 还有文件处理没有实现
 *  选择性联网 √
 *  TODO:远程控制
 *  TODO:音乐播放
 *  TODO:脚本运行
 *  TODO:游戏运行 针对屏幕的游戏开发, 屏幕损坏目前无法实现
 *  TODO:文档查看 不是文件查看, 是针对屏幕的阅读器优化, 以及多种文件解码, 屏幕损坏目前无法实现
 *  TODO:设备管理
 *  TODO:连接蓝牙
 *  //USB MSC功能实现 注意 这个功能在本开发板无法实现, 放弃了
 *  TODO:显示器功能实现 (目前屏幕坏了)
 *  TODO:ESPNOW
 *  TODO:FTP
 * Flash: [===***=======]  125.9% (used 1650721 bytes from 1310720 bytes) 
 * 啊啊啊flash用完了, 我他娘的i2c来实现蓝牙鼠标的功能都没实现啊, 鼠标键盘手柄的库都不一样, 怎么可能复用啊
 * ok 我现在想实现tf模拟flash的功能, 不行就买flash颗粒焊接上去
 */

#include "MainInclude.h"

// 全局变量定义
TFT_eSPI tft = TFT_eSPI();
SDManager TFCard;
const uint8_t MAC[6] = {0xEC, 0xE3, 0x34, 0xDB, 0x22, 0xFD};
String check_code = "<Es";
String ssid = check_code;
String password = check_code;
int8_t channel = 1;
int8_t ssid_hidden = 0;
int8_t max_connection = 4;



// 自检过程
bool check_self()
{
    // 键盘自检
    Serial.println("正在进行键盘自检, 请输入以下自检码: " + check_code);
    String check_result = Getinput_blocking();
    if (check_result.indexOf(check_code) != -1) // 自检码正确
    {
        Serial.println("键盘自检通过!");
    }
    else
    {
        Serial.println("键盘自检失败! 请检查连接! 输入数据为: " + check_result);
        return false;
    }
    // TF卡自检
    if (TFCard.SDinit(CS)) // 调用自检
    {
        TFCard.printtree(""); // 打印文件树
        Serial.println("TF卡自检通过!");
        return true;
    }
    else
    {
        Serial.println("TF卡自检失败! 请检查连接!");
        return false;
    };
}

void scheduler(String command)
{
    if (command == "help")
    {
        Serial.println("可用指令:");
        Serial.println(" help - 打印帮助信息");
        Serial.println(" cls  - 清屏");
        Serial.println(" check - 重新进行自检");
        Serial.println(" rst - 重启设备");
        Serial.println(" wifi - 进入WiFi设置");
        Serial.println(" tf - 进入TF卡文件管理");
        Serial.println(" music - 进入音乐管理器");
        Serial.println(" script - 进入脚本管理器");
        Serial.println(" game - 进入游戏管理器");
        Serial.println(" doc - 进入文档管理器");
        Serial.println(" device - 进入设备管理器");
        Serial.println(" rc - 进入远程控制");
        Serial.println(" bt - 进入蓝牙设置");
    }
    else if (command == "cls")
    {
        // 清屏
        /*
        for (int i = 0; i < 50; i++)// 这个代码说实话效率有点低了, 但是目前屏幕坏了只能用串口, 就先这样吧
        {
            Serial.println();// 50行空行清屏

        }
        */
        // 或者输出五十个/n, 我真是天才哈哈哈哈哈
        Serial.print("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }
    else if (command == "check")
    {
        // 重新自检
        if (check_self())
        {
            Serial.println("所有设备自检通过!");
        }
        else
        {
            Serial.println("自检失败! 请检查设备连接!");
        }
    }
    else if (command == "rst")
    {
        // 重启
        ESP.restart();
    }
    else if (command == "wifi")
    {
        WIFI_setting();
        Serial.println("WIFI设置结束");
    }
    else if (command == "tf")
    {
        TFCard.SD_setting();
        Serial.println("SD设置结束");
    }
    else if (command == "music")
    {
        Serial.println("音乐管理器尚未实现!");
    }
    else if (command == "script")
    {
        Serial.println("脚本管理器尚未实现!");
    }
    else if (command == "game")
    {
        Serial.println("游戏管理器尚未实现!");
    }
    else if (command == "doc")
    {
        Serial.println("文档管理器尚未实现!");
    }
    else if (command == "device")
    {
        Serial.println("设备管理器尚未实现!");
    }
    else if (command == "rc")
    {
        Serial.println("远程控制尚未实现!");
    }
    else if (command == "bt")
    {
        //BT_setting();
    }
    else
    {
        Serial.println("未知指令: " + command + " , 输入 help 获取帮助");
    }
}

void setup()
{
    Serial.begin(115200);
    Wire.begin(22, 27);
    SPI.begin(SCK, MISO, MOSI, CS);
    WiFi.mode(WIFI_AP_STA); // 设置为AP+STA模式, 可能用不到AP或者STA, 但总之先开着
    WiFi.disconnect();      // 断开可能的连接
    WiFi.softAP(ssid.c_str(), password.c_str());
    WiFi.setSleep(false);
    esp_now_init();
    esp_now_get_version();
    check_self(); // 调用自检
    Serial.println("请注意, 以上所有自检不会自动重试, 如果失败请手动重试! 重试方式包括重启以及check指令");
}

void loop()
{
    Serial.println("请输入命令(输入help获取帮助): ");
    String command = Getinput_blocking();
    command.trim(); // 去除首尾空格
    // 数据交给调度器
    scheduler(command);
}