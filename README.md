# ROCK 5 ITX Qt Control Panel

一个运行在 Radxa ROCK 5 ITX 上的 Qt 触摸屏控制面板项目。

本项目主要用于学习嵌入式 Linux 图形界面开发、Qt Widgets、CMake 工程组织，以及 Linux 系统状态读取。当前版本是基础 MVP，已经实现系统状态显示和简单界面刷新。

## 项目目标

使用 ROCK 5 ITX + 触摸屏构建一个本地控制面板，用于显示设备状态，并逐步扩展为可以控制服务、执行脚本、查看日志的嵌入式桌面工具。

## 当前功能

* 显示当前时间
* 显示系统温度
* 显示 CPU 使用率
* 显示本机 IP 地址
* 显示 SSH 服务状态
* 支持手动刷新状态
* 支持全屏显示，适合触摸屏操作

## 开发环境

硬件平台：

* Radxa ROCK 5 ITX
* RK3588 SoC
* Debian 12 / Linux aarch64
* Radxa 触摸屏

软件环境：

* C++17
* Qt 5 Widgets
* CMake
* GCC / G++

安装依赖：

```bash
sudo apt update
sudo apt install qtbase5-dev qtchooser qt5-qmake qtbase5-dev-tools g++ cmake -y
```

## 项目结构

```text
rock5_panel/
├── CMakeLists.txt
├── main.cpp
├── system_monitor.h
├── system_monitor.cpp
├── README.md
└── build/
```

文件说明：

* `main.cpp`：程序入口和 Qt 界面代码
* `system_monitor.h`：系统监控类声明
* `system_monitor.cpp`：系统状态读取逻辑
* `CMakeLists.txt`：CMake 构建配置
* `build/`：编译输出目录，不提交到 Git

## 编译方法

```bash
cd ~/Desktop/rock5_panel
mkdir -p build
cd build
cmake ..
make -j$(nproc)
```

如果担心板子温度或供电不稳定，可以降低并行编译数量：

```bash
make -j2
```

## 运行方法

如果在 ROCK 5 ITX 本机图形界面中打开终端，可以直接运行：

```bash
cd ~/Desktop/rock5_panel/build
./rock5_panel
```

如果通过 SSH 启动程序，需要指定显示环境。例如当前桌面显示为 `:1` 时：

```bash
DISPLAY=:1 ./rock5_panel
```

如果出现无法连接 display 的问题，通常是 SSH 会话没有访问本地图形桌面的权限，需要在本机图形终端中运行，或单独配置 X11 权限。

## 当前版本状态

当前项目处于早期学习阶段，主要完成了 Qt 界面显示、系统状态读取和基础工程拆分。

已经完成：

* Qt Widgets 程序运行
* CMake 构建流程
* 系统信息读取逻辑封装
* `main.cpp` 与 `SystemMonitor` 分离

待完善：

* 增加内存占用显示
* 增加磁盘占用显示
* 增加网络连接状态详情
* 增加脚本执行按钮
* 增加日志输出窗口
* 增加开机自启动
* 优化触摸屏 UI 布局
* 增加服务控制功能

## 学习记录

这个项目不是一次性完成的成品，而是一个用于训练嵌入式 Linux 工程能力的小项目。当前重点包括：

* 学习 Qt Widgets 基础控件和布局
* 学习 CMake 管理 C++ 项目
* 学习 Linux `/proc`、`/sys` 文件系统
* 学习如何把界面代码和系统逻辑分层
* 学习在真实 ARM Linux 板卡上编译、运行和调试程序

## License

This project is for personal learning and experimentation.
