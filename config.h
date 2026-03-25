/**
 * @file config.h
 * @brief 配置文件结构定义
 * 
 * 定义配置管理的数据结构，包括服务器配置和注入器配置。
 * 配置文件采用INI格式，支持运行时覆盖默认值。
 */

#pragma once  // 防止头文件重复包含

#include <string>   // 标准字符串类
#include "default_config.h"  // 默认配置值

/**
 * @brief 配置信息结构体
 * 
 * 包含应用程序的所有可配置项。
 * 支持从INI文件加载配置来覆盖默认值。
 */
struct Config {
    /**
     * @brief 服务器配置
     */
    struct Server {
        /** 服务器监听端口，默认为8000 */
        int Port = DefaultConfig::ServerPort;
    } server;

    /**
     * @brief 注入器配置
     */
    struct Injector {
        /** DLL下载URL，默认为 http://localhost:8000/a.dll */
        std::string DLLUrl = DefaultConfig::DLLUrl;
        
        /** 要调用的导出函数名，默认为 ShowMessageBox */
        std::string ExportFunction = DefaultConfig::ExportFunction;
        
        /** 是否启用调试输出，默认为 false */
        bool DebugOutput = DefaultConfig::DebugOutput;
    } injector;
};

/**
 * @brief 从INI文件加载配置
 * 
 * 读取指定INI文件，解析其中的配置项，
 * 并填充到Config结构体中。INI文件中的配置会覆盖默认值。
 * 
 * @param filename INI配置文件路径
 * @param config 配置结构体引用，用于存储解析后的配置
 * @return bool 加载成功返回true，文件不存在或解析失败返回false（使用默认值）
 */
bool LoadConfig(const char* filename, Config& config);
