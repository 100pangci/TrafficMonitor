**简体中文 | [English](./README_en-us.md)**

[![Badge](https://img.shields.io/badge/link-996.icu-%23FF4D5B.svg?style=flat-square)](https://996.icu/#/en_US)
[![LICENSE](https://img.shields.io/badge/license-Anti%20996-blue.svg?style=flat-square)](https://github.com/996icu/996.ICU/blob/master/LICENSE)
[![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/100pangci/TrafficMonitor/main.yml?label=Release%20CI&logo=github&style=flat-square)](https://github.com/100pangci/TrafficMonitor/actions/workflows/main.yml)
[![GitHub release](https://img.shields.io/github/v/release/100pangci/TrafficMonitor.svg?style=flat-square)](https://github.com/100pangci/TrafficMonitor/releases/latest)

本仓库由 [100pangci](https://github.com/100pangci) 基于 [TrafficMonitor 原项目](https://github.com/zhongyang219/TrafficMonitor) 独立维护，提供标准版和 Lite 版。

# TrafficMonitor 简介

Traffic Monitor是一款用于Windows平台的网速监控悬浮窗软件，可以显示当前网速、CPU及内存利用率，支持嵌入到任务栏显示，支持更换皮肤、历史流量统计等功能。

## V1.89.1

驱动更新期间，GPU 利用率和显存读数可能暂时不可用。标准版和 Lite 版会自动重新识别显卡。即使 Windows 没有发出设备变更通知，连续三次采样失败后也会重试，重建计数器的退避时间最长为 30 秒。手动选中的显卡离线时，程序会等待它重新上线。

GPU 利用率优先取自所选显卡的 Windows 性能计数器。自动选择模式下，标准版还可使用硬件传感器作为备用来源。

## V1.89

- 标准版和 Lite 版新增显存用量、总量和占用率。在常规设置中自动或手动选择显卡。用量和容量按同一适配器匹配，手选显卡离线时保留选择。手动选择也用于 GPU 利用率，温度沿用原硬件监控来源。
- 任务栏支持为每个项目单独设置图表颜色，深浅色预设分别保存。开启 Ping 后可在任务栏查看最近 60 次探测的延迟曲线和丢包率。
- 修复 PNG 皮肤重绘的位图释放顺序、插件初始化时获取任务栏句柄的空指针问题、D3D10 绘制等待条件和设置子页面 DPI 不一致。
- 历史流量改用完整快照原子保存。读取失败或记录不完整时保留原文件和备份，本次运行只读并尝试从备份恢复显示。

在“任务栏窗口设置 → 显示设置”勾选显存、显存占用率、延迟或丢包率。启用逐项图表配色后，单击旁边的色块，再双击对应的图表颜色列。启用自动适应深浅色模式并指定不同预设，即可分别保存配色。

XML 皮肤可使用 `gpu_memory`、`gpu_memory_percent` 和 `ping_loss`。旧皮肤可在常规设置中让显存占用率替换 CPU 位置。Ping 超时在曲线上断开，切换目标或调整探测间隔后重新统计。

感谢 [wang93wei](https://github.com/wang93wei/TrafficMonitor/tree/backup-master) 的显存和稳定性改进思路，以及 [ObnubiladO](https://github.com/wang93wei/TrafficMonitor/pull/1) 的逐项图表配色实现。

## V1.88

- 主窗口和任务栏可分别设置网速小数位数。默认自动调整，也可以固定为 0 到 8 位，支持简洁模式、字节和比特单位。任务栏按精度预留空间。
- 常规设置新增 Ping 延迟监控，默认关闭。可选择阿里 DNS、Google DNS 或自定义 IPv4 地址，检测间隔为 1 到 3600 秒，默认 15 秒。检测在后台进行，超时显示 NA。
- 开启后可在鼠标提示中查看目标和延迟。在任务栏显示项目中勾选“延迟”即可常驻显示。主窗口支持带 ping 字段的 XML 皮肤，也可选择用延迟替换内存显示。

# 相关链接：

请[点击此处](https://github.com/100pangci/TrafficMonitor/releases/latest)下载TrafficMonitor的最新版本。

如果遇到问题，请[点击此处](./Help.md)查看常见问题。

在 [GitHub Actions](https://github.com/100pangci/TrafficMonitor/actions/workflows/main.yml) 查看本仓库的构建日志和构建产物。

按系统架构选择文件名含 `x64`、`x86` 或 `arm64ec` 的 ZIP。相同架构有两种版本，例如 `TrafficMonitor_V1.89.1_x64.zip` 是标准版，`TrafficMonitor_V1.89.1_x64_Lite.zip` 是不含温度监控的 Lite 版。

TrafficMonitor依赖于Microsoft Visual C++ 运行环境，如果程序启动时提示“找不到MSVC*.dll”，请点击以下链接下载并安装Microsoft Visual C++ 运行环境。

[最新支持的 Visual C++ 可再发行程序包下载 | Microsoft Docs](https://docs.microsoft.com/zh-CN/cpp/windows/latest-supported-vc-redist?view=msvc-170)

# 版本说明

标准版内置温度监控，需要管理员权限。Lite 版无需管理员权限。两个版本都支持显示显卡和硬盘利用率。

如果没有监控温度等硬件信息的需要，建议使用Lite版。

以下是两个版本功能对比。

| 功能                          | 标准版 | Lite版 |
| ----------------------------- | ------ | ------ |
| 网速监控                      | ✔      | ✔      |
| CPU、内存利用率          | ✔      | ✔      |
| CPU、显卡、硬盘、主板温度监控  | ✔      | ❌      |
| CPU频率监控 | ✔ | ✔ |
| 显卡利用率监控                | ✔      | ✔     |
| 专用显存用量、容量与占用率 | ✔ | ✔ |
| Ping 延迟与丢包率 | ✔ | ✔ |
| 硬盘利用率监控                | ✔      | ✔     |
| 网络详细信息                  | ✔      | ✔      |
| 插件系统                      | ✔      | ✔      |
| 主窗口更换皮肤                | ✔      | ✔      |
| 需要管理员权限                | 是     | 否     |

# 主要特性

* 显示当前实现网络传输速率、CPU和内存占用率
* 如果电脑有多个网卡，支持自动和手动选择网络连接
* 查看网络详细信息
* 支持嵌入到任务栏显示
* 支持更换皮肤和自定义皮肤
* 历史流量统计
* 硬件信息监控
* 插件系统
# 使用说明

**[点击这里](https://github.com/zhongyang219/TrafficMonitor/wiki)转到Wiki页面查看关于TrafficMonitor的详细说明文档。**

# 截图

主悬浮窗：
![](./Screenshots/main1.png)

右键菜单：
![](./Screenshots/main.png)

任务栏窗口：

![](./Screenshots/taskbar.PNG)

多彩皮肤：
<img src="./Screenshots/skins.PNG" style="zoom:80%;" />

# 如何使用
程序启动后在会在屏幕中显示一个显示网速的悬浮窗。在悬浮窗上点击鼠标右键可以弹出右键菜单。

TrafficMonitor支持将信息显示到任务栏。但是TrafficMonitor默认只显示主窗口（悬浮窗），如果需要让它嵌入到任务栏显示，请在右键菜单中选择“显示任务栏窗口”命令。

任务栏窗口支持自定义显示项目，默认情况下只显示网速，如果需要显示CPU和内存利用率等其他信息，请在任务栏窗口右键菜单中选择“显示设置”，在弹出的“显示设置”对话框中勾选需要显示的项目，如下图所示：

<img src="./Screenshots/taskbar_item_settings.png" style="zoom:80%;" />

# 自定义皮肤
<img src="./Screenshots/selecte_skin.png" style="zoom:80%;" />

在主窗口或通知区图标右键菜单上选择“其他功能”——“更换皮肤”可以打开更换皮肤界面。[点击此处](https://github.com/zhongyang219/TrafficMonitorSkin/blob/master/皮肤下载.md)可以下载更多皮肤。用户还可以根据自己的需要编辑自己的皮肤。

皮肤文件放在程序所在目录的`skins`目录下，每个皮肤被放到单独的文件夹下，文件夹的名称就是皮肤的名称。

其中`background.bmp`和`background_l.bmp`是背景图片，`skin.ini`是皮肤的配置文件，可以通过`skin.ini`指定文本颜色、字体、皮肤作者、每个项目的大小和位置等信息。

从1.80版本开始增加了xml格式的皮肤配置文件`skin.xml`，只有xml格式的皮肤配置文件才支持温度和显卡使用率显示。

从1.85版本开始增加了对png格式背景图片的支持，你可以使用png格式来制作带透明背景的皮肤，背景图片的文件名为`background.png`和`background_l.png`。

详细的皮肤制作教程请点击以下链接：

[皮肤制作教程 · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/皮肤制作教程)

# 选项设置
<img src="./Screenshots/option.jpg" style="zoom:80%;" />

在右键菜单选择“选项...”可以进入选项设置。在选项设置对话框中，可以单独设置主窗口和任务栏窗口的文本颜色、字体、背景颜色、网速单位、显示的文本等。

在“常规设置”选项卡中，可以设置是否在程序时自动检查更新，以及是否需要在开机是自动运行。可以设置在什么时候需要发出消息通知。

从1.72版本开始，支持每个项目文本颜色单独设置。勾选“指定每个项目的颜色”后，点击“文本颜色”右边的颜色框，会弹出详细颜色设置的对话框，可以在这里单独指定每个项目的颜色。

# 插件系统

从1.82版本开始增加了插件系统，插件dll必须放在“TrafficMonitor.exe”同级目录的“plugins”目录下。程序启动后，插件会自动加载。你可以在右键菜单“更多功能”——“插件管理”中查看并管理已加载的插件。

关于如何开发TrafficMonitor的说明，请参见[插件开发指南 · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/插件开发指南)。

要下载TrafficMonitor插件，请[点击这里](https://github.com/zhongyang219/TrafficMonitorPlugins/blob/main/download/plugin_download.md)。

# 关于硬件监控功能

标准版使用 [LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor) 读取硬件温度。两种版本都能通过 Windows 性能计数器读取 GPU 利用率。驱动更新后读数中断时，参阅[显卡监控排查](./Help.md#更新显卡驱动后读数暂时消失)。若只有温度异常，请参阅[温度监控说明](./Help.md#关于trafficmonitor温度监控的问题)。

需要注意的是，温度监控功能默认是关闭的，如果你要使用TrafficMonitor的温度监控功能，请到[“选项设置”-“常规设置”-“硬件监控”](https://github.com/zhongyang219/TrafficMonitor/wiki/选项设置#硬件监控)中开启。

**注意：硬件监控功能（包括温度监控和显卡使用率监控）可能存在一些问题，它可能会占用更多的CPU和内存。据部分用户反馈，开启温度功能后会导致程序崩溃和系统死机等问题，请在知晓以上风险后再决定开启硬件监控功能。否则，请不要使用硬件监控功能。**

# 更新日志

**[点击此处查看更新日志](./UpdateLog/update_log.md)**

# 下载渠道

本分支与 `www.trafficmonitor.cn` 无关。正式版本通过 [本仓库的 GitHub Releases](https://github.com/100pangci/TrafficMonitor/releases) 发布。使用文档、皮肤和插件仍沿用上游社区资源。
