/**
 * @file SDManager.cpp
 * @brief SD卡文件管理器类实现
 * @date 2025-10-03
 * 现在要注意, 本文件所有内容全部都是为了配合SD的功能而开发
 * 目前需要实现的是:
 * 打印指定目录下的文件(不包含子目录所以简单很多) √
 * 删除文件, 新建文件 √
 * 读取文件, 写入文件 √
 *
 * 按理来说, 这些功能都可以直接调用SD库的函数来实现
 * 但是为了代码的整洁性, 还是需要把这些功能封装到一个类里面
 * 这样的话, 以后如果需要更换SD库, 只需要修改这个类的实现即可
 * 而不需要修改其他代码
 * 为了防止文件繁杂, 我将会限制TF卡的文件树根目录包含以下四个文件夹:
 * ├─scripts
 * ├─docs
 * ├─data
 * └─musics
 * 并且文件夹中不会有嵌套文件夹
 * 也就是说, 只能在根目录这四个文件夹中进行读取写入新建删除操作
 * 这样的话, 代码会简单很多
 * 当然, 以后如果需要更复杂的文件结构, 也可以通过修改此文件树和类来实现
 *
 */
#include "MainInclude.h"

// 预设目录名称数组
const char *SDManager::getPathName(ValidPath pathType)
{
    static const char *paths[] = {"scripts", "docs", "data", "musics"};
    return paths[static_cast<int>(pathType)];
}

// SD卡初始化
bool SDManager::SDinit(int csPin)
{
    _csPin = csPin;
    Serial.println("正在进行TF卡自检...");

    if (!SD.begin(csPin))
    {
        Serial.println("TF卡自检失败! 请检查连接!");
        return false;
    }

    // 打印SD卡类型信息
    uint8_t cardType = SD.cardType();
    Serial.print("SD卡类型: ");
    switch (cardType)
    {
    case CARD_MMC:
        Serial.println("MMC");
        break;
    case CARD_SD:
        Serial.println("SDSC");
        break;
    case CARD_SDHC:
        Serial.println("SDHC");
        break;
    case CARD_NONE:
        Serial.println("未检测到卡");
        return false;
    default:
        Serial.println("未知类型");
        break;
    }

    // 更新并显示存储空间信息
    if (updateStorageInfo())
    {
        Serial.printf("SD卡总空间: %lldMB\n", totalsize / (1024 * 1024));
        Serial.printf("SD卡可用空间: %lldMB\n", freesize / (1024 * 1024));
    }

    Serial.println("TF卡自检通过!");
    return true;
}

// 路径验证
bool SDManager::isValidPath(const String &path)
{
    for (int i = 0; i < static_cast<int>(ValidPath::COUNT); i++)
    {
        if (path == getPathName(static_cast<ValidPath>(i)))
        {
            return true;
        }
    }
    return false;
}

// 获取完整路径
String SDManager::getFullPath(const String &relativePath, ValidPath pathType)
{
    return "/" + String(getPathName(pathType)) + "/" + relativePath;
}

// 打印目录树
void SDManager::printtree(const String &path)
{
    if (path.isEmpty())
    {
        // 列出所有预设目录
        Serial.println("正在打印所有预设目录的文件列表...");
        for (int i = 0; i < static_cast<int>(ValidPath::COUNT); i++)
        {
            printFilesInDirectory("/" + String(getPathName(static_cast<ValidPath>(i))));
        }
    }
    else
    {
        // 检查路径有效性
        if (!isValidPath(path))
        {
            Serial.println("错误：目录 '" + path + "' 无效。");
            Serial.println("请使用: scripts, docs, data, musics");
            return;
        }
        printFilesInDirectory("/" + path);
    }
}

// 内部实现：打印指定目录下的文件
void SDManager::printFilesInDirectory(const String &fullPath)
{
    File dir = SD.open(fullPath);

    if (!dir)
    {
        Serial.println("  无法打开目录: " + fullPath);
        return;
    }

    if (!dir.isDirectory())
    {
        Serial.println("  错误: " + fullPath + " 不是一个目录。");
        dir.close();
        return;
    }

    Serial.println("目录 " + fullPath + " 中的文件:");
    bool hasFiles = false;

    File entry;
    while (entry = dir.openNextFile())
    {
        String entryName = entry.name();
        int lastSlash = entryName.lastIndexOf('/');
        if (lastSlash != -1)
        {
            entryName = entryName.substring(lastSlash + 1);
        }

        if (entryName != "." && entryName != ".." && !entry.isDirectory())
        {
            Serial.print("  ");
            Serial.print(entryName);
            Serial.print(" (");
            Serial.print(entry.size());
            Serial.println(" 字节)");
            hasFiles = true;
        }
        entry.close();
    }

    if (!hasFiles)
    {
        Serial.println("  [空目录]");
    }
    dir.close();
}

// 更新存储空间信息
bool SDManager::updateStorageInfo()
{
    totalsize = SD.cardSize();
    freesize = SD.totalBytes() - SD.usedBytes();
    return (totalsize > 0);
}

// 文件操作函数实现
bool SDManager::deleteFile(const String &filepath)
{
    return SD.remove(filepath);
}

bool SDManager::createFile(const String &filepath)
{
    File file = SD.open(filepath, FILE_WRITE);
    if (file)
    {
        file.close();
        return true;
    }
    return false;
}

String SDManager::readFile(const String &filepath)
{
    File file = SD.open(filepath, FILE_READ);
    if (!file)
        return "";

    String content;
    while (file.available())
    {
        content += (char)file.read();
    }
    file.close();
    return content;
}

bool SDManager::writeFile(const String &filepath, const String &content)
{
    File file = SD.open(filepath, FILE_WRITE);
    if (!file)
        return false;

    file.print(content);
    file.close();
    return true;
}

void SDManager::SD_setting()
{
    bool inSDSetting = true;
    while (inSDSetting)
    {
        Serial.println("\n=== SD卡设置菜单 ===");
        Serial.println("1. 查看SD卡状态");
        Serial.println("2. 浏览文件系统");
        Serial.println("3. 文件操作");
        Serial.println("4. 重新初始化SD卡");
        Serial.println("5. 返回主菜单");
        Serial.print("请选择操作 (1-5): ");

        String choice = Getinput_blocking();
        choice.trim();
        if (choice == "1")
        {
            // 查看SD卡状态
            Serial.println("\n=== SD卡状态信息 ===");
            Serial.printf("SD卡类型: %s\n",
                        (SD.cardType() == CARD_MMC) ? "MMC" : (SD.cardType() == CARD_SD)  ? "SDSC"
                                                            : (SD.cardType() == CARD_SDHC)  ? "SDHC"
                                                                                            : "未知");
            if (updateStorageInfo())
            {
                Serial.printf("总容量: %.2f MB\n", totalsize / (1024.0 * 1024.0));
                Serial.printf("可用空间: %.2f MB\n", freesize / (1024.0 * 1024.0));
                Serial.printf("已用空间: %.2f MB\n", (totalsize - freesize) / (1024.0 * 1024.0));
            }
            else
            {
                Serial.println("无法获取存储空间信息");
            }
        }
        else if (choice == "2")
        {
            // 浏览文件系统
            Serial.println("\n=== 文件浏览器 ===");
            Serial.println("请输入目录名 (scripts, docs, data, musics)");
            Serial.println("或直接按回车查看所有预设目录");
            String path = Getinput_blocking();
            path.trim();
            printtree(path);
        }
        else if (choice == "3")
        {
            // 文件操作子菜单
            bool inFileOps = true;
            while (inFileOps)
            {
                Serial.println("\n=== 文件操作 ===");
                Serial.println("1. 删除文件");
                Serial.println("2. 创建文件");
                Serial.println("3. 读取文件");
                Serial.println("4. 写入文件");
                Serial.println("5. 返回上一级");
                Serial.print("请选择操作 (1-5): ");

                String fileOp = Getinput_blocking();
                fileOp.trim();

                if (fileOp == "1")
                {
                    // 删除文件
                    Serial.print("请输入要删除的文件完整路径: ");
                    String filepath = Getinput_blocking();
                    if (deleteFile(filepath))
                    {
                        Serial.println("文件删除成功!");
                    }
                    else
                    {
                        Serial.println("文件删除失败!");
                    }
                }
                else if (fileOp == "2")
                {
                    // 创建文件
                    Serial.print("请输入要创建的文件完整路径: ");
                    String filepath = Getinput_blocking();
                    if (createFile(filepath))
                    {
                        Serial.println("文件创建成功!");
                    }
                    else
                    {
                        Serial.println("文件创建失败!");
                    }
                }
                else if (fileOp == "3")
                {
                    // 读取文件
                    Serial.print("请输入要读取的文件完整路径: ");
                    String filepath = Getinput_blocking();
                    String content = readFile(filepath);
                    if (content.length() > 0)
                    {
                        Serial.println("\n=== 文件内容 ===");
                        Serial.println(content);
                        Serial.println("=================");
                    }
                    else
                    {
                        Serial.println("文件读取失败或文件为空!");
                    }
                }
                else if (fileOp == "4")
                {
                    // 写入文件
                    Serial.print("请输入要写入的文件完整路径: ");
                    String filepath = Getinput_blocking();
                    Serial.print("请输入文件内容 (输入空行结束):\n");
                    String content = "";
                    String line = Getinput_blocking();
                    while (!line.isEmpty())
                    {
                        content += line + "\n";
                        line = Getinput_blocking();
                    }
                    if (writeFile(filepath, content))
                    {
                        Serial.println("文件写入成功!");
                    }
                    else
                    {
                        Serial.println("文件写入失败!");
                    }
                }
                else if (fileOp == "5")
                {
                    inFileOps = false;
                }
                else
                {
                    Serial.println("无效选择，请重新输入!");
                }
            }
        }
        else if (choice == "4")
        {
            // 重新初始化SD卡
            Serial.println("重新初始化SD卡...");
            if (SDinit(_csPin))
            {
                Serial.println("SD卡重新初始化成功!");
            }
            else
            {
                Serial.println("SD卡重新初始化失败!");
            }
        }
        else if (choice == "5")
        {
            inSDSetting = false;
            Serial.println("返回主菜单");
        }
        else
        {
            Serial.println("无效选择，请重新输入!");
        }
    }
}
