
/**
 * @file SDManager.h
 * @brief SD卡文件管理器类声明
 * @date 2025-10-03
 *
 * 功能概述：
 * - 封装SD卡基本操作（初始化、文件列表、读写删除等）
 * - 限制文件操作在预设的四个目录内（scripts, docs, data, musics）
 * - 提供存储空间信息查询
 *
 * 设计原则：
 * - 接口简洁，实现与声明分离
 * - 错误处理完善，资源管理安全
 * - 便于后续维护和功能扩展
 */

#ifndef SDMANAGER_H
#define SDMANAGER_H

#include "MainInclude.h"

class SDManager

{
public:
    // 存储空间信息（单位：字节）
    int64_t freesize;
    int64_t totalsize;

    // 预设合法目录枚举
    enum class ValidPath
    {
        SCRIPTS = 0,
        DOCS,
        DATA,
        MUSICS,
        COUNT // 路径数量，用于迭代
    };

    // SD卡初始化
    bool SDinit(int csPin);

    // 打印目录树
    void printtree(const String &path);

    // 文件操作函数
    bool deleteFile(const String &filepath);
    bool createFile(const String &filepath);
    String readFile(const String &filepath);
    bool writeFile(const String &filepath, const String &content);

    // 存储空间查询（静态方法，无需实例化）
    bool updateStorageInfo();

    // 路径验证辅助函数
    bool isValidPath(const String &path);
    String getFullPath(const String &relativePath, ValidPath pathType);

    // 交互策略函数
    void SD_setting();

private:
    // 内部私有变量
    int _csPin;
    // 内部实现函数
    void printFilesInDirectory(const String &fullPath);
    const char *getPathName(ValidPath pathType);
};

extern SDManager TFCard;

#endif // SDFILEMANAGER_H