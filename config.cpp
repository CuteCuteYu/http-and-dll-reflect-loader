/**
 * @file config.cpp
 * @brief 配置文件加载实现
 * 
 * 实现从INI格式配置文件加载配置的功能。
 * 支持注释（;和#开头）和标准INI格式。
 */

#include "config.h"
#include <windows.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

/**
 * @brief 去除字符串两端空白字符
 * 
 * 移除字符串开头和结尾的空格、制表符、回车符和换行符。
 * 
 * @param str 要处理的字符串
 * @return std::string 去除空白后的字符串
 */
std::string trim(const std::string& str) {
    // 查找第一个非空白字符的位置
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";  // 全部是空白字符
    
    // 查找最后一个非空白字符的位置
    size_t end = str.find_last_not_of(" \t\r\n");
    // 提取子字符串
    return str.substr(start, end - start + 1);
}

/**
 * @brief 字符串转小写
 * 
 * 将字符串中的所有大写字母转换为小写。
 * 用于配置项名称的比较（不区分大小写）。
 * 
 * @param str 要转换的字符串
 * @return std::string 转换后的小写字符串
 */
std::string to_lower(const std::string& str) {
    std::string result = str;
    // 使用transform将每个字符转换为小写
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

/**
 * @brief 解析布尔值
 * 
 * 将字符串解析为布尔值。
 * 接受 "true", "1", "yes" 为真，其他为假。
 * 
 * @param str 要解析的字符串
 * @return bool 解析后的布尔值
 */
bool parse_bool(const std::string& str) {
    std::string lower = to_lower(str);
    return lower == "true" || str == "1" || lower == "yes";
}

/**
 * @brief 提取等号后的值
 * 
 * 从配置行中提取等号后面的值部分。
 * 
 * @param line 配置行，如 "key = value"
 * @return std::string 等号后的值（已去除空白）
 */
std::string get_value(const std::string& line) {
    // 查找等号位置
    size_t pos = line.find('=');
    if (pos == std::string::npos) return "";  // 没有等号
    // 返回等号后的部分并去除空白
    return trim(line.substr(pos + 1));
}

/**
 * @brief 从INI文件加载配置
 * 
 * 读取INI格式的配置文件，解析其中的配置项。
 * 
 * INI文件格式示例:
 * [Server]
 * Port=8000
 * 
 * [Injector]
 * DLLUrl=http://localhost:8000/a.dll
 * ExportFunction=ShowMessageBox
 * DebugOutput=false
 * 
 * 支持的注释符: ; 和 #
 * 
 * @param filename 配置文件路径
 * @param config 配置结构体引用，用于存储解析结果
 * @return bool 成功返回true，失败返回false
 */
bool LoadConfig(const char* filename, Config& config) {
    // 打开配置文件
    std::ifstream file(filename);
    
    // 文件不存在或无法打开，返回false（使用默认值）
    if (!file.is_open()) {
        return false;
    }

    // 当前所属的节（section），如 [Server]
    std::string current_section;
    // 当前读取的行
    std::string line;

    // 逐行读取配置文件
    while (std::getline(file, line)) {
        // 去除行首尾空白
        line = trim(line);
        
        // 跳过空行和注释行
        if (line.empty() || line[0] == ';' || line[0] == '#') {
            continue;
        }

        // 检测节标签，如 [Server] 或 [Injector]
        if (line[0] == '[' && line.back() == ']') {
            // 提取节名（去掉方括号）并转为小写
            current_section = to_lower(trim(line.substr(1, line.length() - 2)));
            continue;
        }

        // 检测配置项（必须包含等号）
        if (line.find('=') == std::string::npos) {
            continue;  // 无效行，跳过
        }

        // 解析键名和值
        std::string key = to_lower(trim(line.substr(0, line.find('='))));
        std::string value = get_value(line);

        // 根据当前节和键名设置对应配置
        if (current_section == "server") {
            if (key == "port") {
                // 端口号需要转换为整数
                config.server.Port = std::stoi(value);
            }
        }
        else if (current_section == "injector") {
            if (key == "dllurl") {
                // DLL下载URL
                config.injector.DLLUrl = value;
            }
            else if (key == "exportfunction") {
                // 导出函数名
                config.injector.ExportFunction = value;
            }
            else if (key == "debugoutput") {
                // 调试输出开关
                config.injector.DebugOutput = parse_bool(value);
            }
        }
    }

    return true;
}
