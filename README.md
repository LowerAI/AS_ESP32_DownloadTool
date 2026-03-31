

# AS_ESP32_DownloadTool

ESP32FlashDownloadTool 是一个用于烧录ESP32系列芯片固件的 Windows 桌面应用程序。该工具针对的是AScript发布的固件中的烧录脚本，提供了图形化界面，方便用户选择固件文件夹、芯片类型和 COM 端口，并通过 esptool 实现固件烧录功能。因此<span style="color: red;">**⚠️⚠️⚠️非AScript固件的其它ESP32芯片请勿使用本工具以免造成损失！！！**</span>


## 特别说明

1、起因是官方烧录脚本仅支持标准Python环境安装esptool库后才能烧录成功，而我本机的系统环境用的不是标准Python环境，所以每次都需要手动修改官方脚本才能烧录，然后下次下载新固件在磁盘中替换旧固件时又会忘记保留上次修改好的脚本，经常一起删掉了弄得又要重新改脚本。所以编写了这个GUI来彻底摆脱Python环境，直接使用esptool.exe执行命令来实现相同功能。

2、esptool.exe来自从github的[esptool发布页](https://github.com/espressif/esptool/releases)，已集成到本项目Relaese的exe中，因此删除同目录中的esptool.exe也不要惊慌，重启主程序即会自动释放内置的esptool.exe到同目录。

3、由于我的板子是esp32-s3，所以仅测试了该型号，其他3个型号的板子请有需要的朋友测试后帮忙反馈，在力所能及的情况下全力优化改进。

<p align="center">
  <img src="./烧录界面.png" width="600">
</p>

## 功能特性

- **图形化界面**：简洁直观的 MFC 对话框界面
- **串口管理**：自动检测并列出可用的 COM 端口
- **固件选择**：支持浏览选择固件文件夹
- **芯片选择**：支持多种 ESP32 芯片类型
- **实时日志**：显示烧录过程中的详细日志信息，支持不同颜色的日志类型（信息、成功、错误、警告）
- **多线程烧录**：使用独立线程执行烧录操作，避免界面卡顿
- **内置资源**：将 esptool.exe 嵌入到应用程序资源中

## 系统要求

- Windows 7 或更高版本
- Visual Studio 2017 或更高版本（开发环境）
- MFC 库

## 安装说明

1. 下载预编译的应用程序或使用 Visual Studio 打开解决方案文件 `AS_ESP32_DownloadTool.sln`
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
│   ├── Esp32FlashDownloadTool.cpp     # 应用程序入口
│   ├── Esp32FlashDownloadTool.h       # 应用程序头文件
│   ├── Esp32FlashDownloadToolDlg.cpp  # 主对话框实现
│   ├── Esp32FlashDownloadToolDlg.h    # 主对话框头文件
│   ├── Esp32FlashDownloadTool.rc      # 资源文件
│   ├── resource.h                     # 资源 ID 定义
│   └── res/                           # 资源文件夹
├── AS_ESP32_DownloadTool.sln          # Visual Studio 解决方案
└── LICENSE.txt                        # 许可证文件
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