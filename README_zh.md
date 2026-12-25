[![English](https://img.shields.io/badge/README-English-2ea44f?style=for-the-badge)](README.md)
[![中文](https://img.shields.io/badge/README-中文-ffb703?style=for-the-badge)](README_zh.md)

# Radio Professional Receiver

基于 Qt 6.12、C++17 和 QML 构建的专业对讲机模拟应用原型。项目采用 C++ 与 QML 分层架构，结合 Qt Quick 响应式界面、Qt Multimedia 音效、SQLite 本地存储和 Qt Linguist 多语言支持，为用户提供信道管理、PTT 发射、自动扫描、音量及静噪调节、功率配置、电池与温度模拟、设备状态显示、界面背光、开机密码和基础设备设置等完整的对讲机操作与管理体验。

## 功能

- PTT 按下发射模拟
- 电池消耗与温升保护
- 信号强度模拟
- 信道切换、滑动切换与自动扫描
- 添加、编辑、删除信道
- 每个信道保存频率、功率、带宽和分组
- 音量、静噪、屏幕亮度设置
- 中英文界面切换
- 按键音效
- 启动密码与 salted hash 验证
- 使用 SQLite 持久化设置与信道
- 设备锁定、低电量和高温保护提示

## 技术栈

- C++ 17
- Qt 6.8+
- Qt Quick / QML
- Qt Multimedia
- Qt SQL / SQLite
- Qt Linguist
- CMake 3.16+

## 构建

使用 Qt 安装环境打开项目根目录，或执行：

```shell
cmake --build "builds/qt612-6.12.1-mingw_64-x86_64/Debug" --config Debug --target all
."builds//qt612-6.12.1-mingw_64-x86_64//Debug//RadioDemoApp.exe"
```

运行生成的 RadioDemoApp 可执行文件。

Windows 使用 MinGW 或其他兼容的 C++ 编译器时，应确保 CMake 能找到 Qt 6：

## 数据存储

信道和设置自动保存在操作系统的应用数据目录中：

```shell
radio-demo.sqlite
```

## 项目结构

```shell
main.cpp：应用初始化、翻译加载和 QML 引擎
cpp/controllers/：无线电状态、扫描、持久化和密码逻辑
cpp/models/：信道列表模型
qml/pages/：首页、电台、信道和设置页面
qml/components/：显示屏、PTT、扫描和状态组件
translations/：界面翻译
sounds/：界面音效资源
```

## 第三方组件

本项目使用 Qt 6。Qt 组件受其自身许可证约束，不属于本项目的 Apache-2.0 授权范围。分发程序时，必须同时遵守所使用 Qt 构建版本的许可证和组件要求。

音频资源的来源与许可证应在此处列明。

## 许可协议

本项目为开源项目，遵循 **Apache 2.0** 许可协议。

## 作者与致谢

Author: Junliang Li  
Email: 940747544@qq.com
