

# AS_ESP32_DownloadTool

ESP32FlashDownloadTool 是一款用于烧录 ESP32 系列芯片固件的 Windows 桌面应用程序。该工具针对 AScript 发布的固件烧录脚本设计，提供图形化界面，方便用户选择固件文件夹、芯片类型和 COM 端口，并通过 esptool 实现固件烧录功能。

**注意：非 AScript 固件的其他 ESP32 芯片请勿使用本工具，以免造成损失！**

## 功能特性

- **图形化界面**：简洁直观的 MFC 对话框界面
- **串口管理**：自动检测并列出可用的 COM 端口
- **固件选择**：支持浏览选择固件文件夹
- **芯片选择**：支持多种 ESP32 芯片类型（ESP32、ESP32-S2、ESP32-S3、ESP32-C3 等）
- **实时日志**：显示烧录过程中的详细日志信息，支持不同颜色的日志类型（信息、成功、错误、警告）
- **多线程烧录**：使用独立线程执行烧录操作，避免界面卡顿
- **内置资源**：将 esptool.exe 嵌入到应用程序资源中，启动时自动释放

## 系统要求

- Windows 7 或更高版本
- Visual Studio 2017 或更高版本（开发环境）
- MFC 库

## 安装说明

### 预编译版本

1. 下载预编译的应用程序
2. 运行 `Esp32FlashDownloadTool.exe`

### 从源码编译

1. 使用 Visual Studio 打开解决方案文件 `AS_ESP32_DownloadTool.sln`
2. 编译项目生成可执行文件
3. 运行编译生成的 `Esp32FlashDownloadTool.exe`

## 使用方法

1. **选择固件文件夹**：点击"选择固件"按钮，浏览并选择包含固件文件的文件夹
2. **选择芯片类型**：在下拉框中选择目标 ESP32 芯片型号
3. **选择串口**：在下拉框中选择 ESP32 设备连接的 COM 端口
4. **开始烧录**：点击"烧录"按钮开始烧录固件
5. **查看日志**：在日志区域查看烧录进度和结果

## 项目结构

```
AS_ESP32_DownloadTool/
├── Esp32FlashDownloadTool/
│   ├── Esp32FlashDownloadTool.cpp      # 应用程序入口
│   ├── Esp32FlashDownloadTool.h      # 应用程序头文件
│   ├── Esp32FlashDownloadToolDlg.cpp # 主对话框实现
│   ├── Esp32FlashDownloadToolDlg.h   # 主对话框头文件
│   ├── Esp32FlashDownloadTool.rc    # 资源文件
│   ├── resource.h                    # 资源 ID 定义
│   └── res/                          # 资源文件夹
├── AS_ESP32_DownloadTool.sln         # Visual Studio 解决方案
└── LICENSE.txt                      # 许可证文件
```

## 技术栈

- **编程语言**：C++
- **框架**：MFC (Microsoft Foundation Classes)
- **烧录工具**：esptool

## 许可证

本项目遵循许可证文件 `LICENSE.txt` 中的条款。

## 注意事项

- 确保 ESP32 设备已正确连接到计算机的 USB 接口
- 烧录过程中请勿断开连接或关闭应用程序
- 部分 ESP32 设备可能需要按住 Boot 按钮进入下载模式