/**
 * @file default_config.h
 * @brief 默认配置值定义
 * 
 * 定义应用程序的默认配置值。
 * 这些值可以在编译时修改，也可以通过INI文件在运行时覆盖。
 */

#pragma once  // 防止头文件重复包含

/**
 * @brief 默认配置值结构体
 * 
 * 包含所有配置项的默认值。
 * 使用constexpr确保编译时常量。
 */
struct DefaultConfig {
    /** 服务器默认监听端口 */
    static constexpr int ServerPort = 8000;
    
    /** DLL下载URL默认值 */
    static constexpr const char* DLLUrl = "http://localhost:8000/a.dll";
    
    /** 默认调用的导出函数名 */
    static constexpr const char* ExportFunction = "ShowMessageBox";
    
    /** 默认关闭调试输出 */
    static constexpr bool DebugOutput = false;
};
