**[简体中文](./README.md) | English**

[![Badge](https://img.shields.io/badge/link-996.icu-%23FF4D5B.svg?style=flat-square)](https://996.icu/#/en_US)
[![LICENSE](https://img.shields.io/badge/license-Anti%20996-blue.svg?style=flat-square)](https://github.com/996icu/996.ICU/blob/master/LICENSE)
[![GitHub Workflow Status](https://img.shields.io/github/actions/workflow/status/100pangci/TrafficMonitor/main.yml?label=Release%20CI&logo=github&style=flat-square)](https://github.com/100pangci/TrafficMonitor/actions/workflows/main.yml)
[![GitHub release](https://img.shields.io/github/v/release/100pangci/TrafficMonitor.svg?style=flat-square)](https://github.com/100pangci/TrafficMonitor/releases/latest)

This fork of [TrafficMonitor](https://github.com/zhongyang219/TrafficMonitor) is maintained independently by [100pangci](https://github.com/100pangci). Both Standard and Lite builds are available.

# TrafficMonitor Introduction

TrafficMonitor is a network monitoring software with floating window feature for Windows. It displays the current internet speed and CPU and RAM usage. There are also other capabilities like an embedded display in the taksbar, changeable display skins, and historical traffic statistics. 

## V1.89.1

GPU utilization and dedicated memory readings may disappear briefly during a driver update. Standard and Lite automatically rediscover the adapter. Even without a Windows device notification, three missed samples trigger a retry. Counter rebuilds back off to a maximum delay of 30 seconds. A manually selected GPU stays selected while offline.

Utilization uses Windows performance counters for the selected adapter first. In Auto mode, Standard can also use hardware sensors as a fallback.

## V1.89

- Standard and Lite now display used and total dedicated GPU memory and percentage. Choose an adapter automatically or manually in General Settings. Usage and capacity refer to the same GPU. A disconnected selection is retained. Manual selection also controls GPU utilization. Temperature still uses the existing sensor source.
- Customize taskbar graph colors by item and save them in separate light and dark presets. Enable Ping to plot latency and display loss over the last 60 probes.
- Fix PNG bitmap cleanup, taskbar handle access during plugin initialization, D3D10 query polling and mixed-DPI settings pages.
- Save complete traffic snapshots atomically. If history is unreadable or incomplete, keep both files intact, run in read-only mode and try to display the backup.

Select VRAM, VRAM usage, Ping or Loss in Taskbar Window Settings → Display Settings. To edit individual graph colors, enable per-item colors, click the swatch and double-click a cell in the graph column. Assign different presets for light and dark modes to keep separate palettes.

XML skins can use `gpu_memory`, `gpu_memory_percent` and `ping_loss`. Older layouts can show VRAM percentage in the CPU slot. Timeouts break the latency curve. Changing the target or probe interval clears the sample window.

Thanks to [wang93wei](https://github.com/wang93wei/TrafficMonitor/tree/backup-master) for the VRAM and stability work and [ObnubiladO](https://github.com/wang93wei/TrafficMonitor/pull/1) for per-item graph colors.

## V1.88

- Set speed precision separately for the floating window and taskbar. Keep automatic formatting or select 0 to 8 decimal places in compact and regular modes, with byte or bit units. Taskbar sizing accounts for fixed precision.
- Enable optional background Ping in General Settings. Choose Alibaba DNS, Google DNS or a custom IPv4 address. The interval ranges from 1 to 3600 seconds and defaults to 15 seconds. Timeouts display NA.
- See the target and latency in tooltips or select Ping in the taskbar display items. XML skins can use a ping field. Other layouts can optionally show Ping in the memory slot.

# Related Links

Please [click here](https://github.com/100pangci/TrafficMonitor/releases/latest) to download the latest version of TrafficMonitor.

If you encounter any problems, please [click here](./Help_en-us.md) for frequently asked questions.  

[GitHub Actions](https://github.com/100pangci/TrafficMonitor/actions/workflows/main.yml) provides build logs and artifacts for this fork.

Choose `x64`, `x86` or `arm64ec` for your system. Each architecture has two ZIP files. For example, `TrafficMonitor_V1.89.1_x64.zip` is Standard and `TrafficMonitor_V1.89.1_x64_Lite.zip` is Lite, which omits temperature monitoring.

TrafficMonitor relies on the Microsoft Visual C++ operating environment. If an error prompts "Cannot find MSVC*.dll" when the program starts, please click the link below to download and install the Microsoft Visual C++ operating environment.

[Download the latest supported version of Visual C++ Redistributable Package | Microsoft Docs](https://docs.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist?view=msvc-170)

# Version description

Standard includes built-in temperature monitoring and requires administrator privileges. Lite runs without elevation. Both editions can display GPU and disk usage.

If there is no need to monitor the temperature and other hardware information, it is recommended to use the Lite version.

See below for the functions comparison of the two versions.

| Functions                                     | Standard Version | Lite Version |
| --------------------------------------------- | ---------------- | ------------ |
| Internet speed monitoring                     | ✔                | ✔            |
| CPU and RAM usage monitoring                  | ✔                | ✔            |
| CPU, GPU, hard disk, mother board temperature | ✔                | ❌            |
| CPU frequency monitoring                      | ✔                | ✔            |
| GPU usage monitoring                          | ✔                | ✔            |
| Dedicated GPU memory used, total and percentage | ✔ | ✔ |
| Ping latency and packet loss | ✔ | ✔ |
| Hard disk usage monitoring                    | ✔                | ✔            |
| Network connection details                    | ✔                | ✔            |
| Plug-in system                                | ✔                | ✔            |
| Change the skin of the main window            | ✔                | ✔            |
| Administrator privilege required              | Yes              | No           |

# Main Features

* Displays current network transmission speed and CPU and RAM usage
* If multiple network adapters are available, users can automatically or manually select networks to connect 
* Display network connection details
* Support embedded display in taskbar
* Support skin change and customizable skins
* Historical traffic statistics
* Hardware information monitoring
* Plug-in system

# Instructions for use

**[Click here](https://github.com/zhongyang219/TrafficMonitor/wiki) to go to the Wiki page to view detailed documentation on TrafficMonitor (Only Available in Chinese).**

# Screenshots

Main Floating Window:  
![](./Screenshots/en_us/main1.png)  
Right-Click Menu:  
![](./Screenshots/en_us/main.png)  
Taskbar Window  

![](./Screenshots/en_us/taskbar.png)  

Colorful Skins:  

![](./Screenshots/skins.PNG)  

Change Skins:  

![](./Screenshots/en_us/selecte_skin.png)  

Options:  

<img src="./Screenshots/en_us/option.jpg" style="zoom:80%;" />  

# How to Use

As the program starts, a floating window showing network speed will appear on the screen. Right click on the floating window to open up the pop-up menu.

TrafficMonitor can display information on the taskbar. However, the default setting for TrafficMonitor shows only the main window (floating window), in order to show embedded display on the taskbar, right click the window and select "Show Taskbar Window" in the pop-up menu.

Users can customize displayed items on the embedded taskbar window. By default, only the network speed is displayed. In order to display CPU and RAM usage, or other information, please select “Display Settings” in the right-click menu of the taskbar window, and check the items you want to display in the “Display Settings” dialog box, as shown below:

<img src="./Screenshots/en_us/taskbar_item_settings.png" style="zoom:80%;" />

# Customizable Skin
<img src="./Screenshots/en_us/selecte_skin.png" style="zoom:80%;" />

You can select “Other Functions”-“Change Skin” on the right-click menu of the main window or notification area icon to open the interface of changing skin. Users can also download more skins and customize the skins [here](https://github.com/zhongyang219/TrafficMonitorSkin/blob/master/皮肤下载.md) according to their own needs.

Skin files are stored under the `skins` directory within the directory where the app is located. Each skin is stored in its individual folder and the name of the folder is the name of the skin. 

Among the files, `background.bmp` and `background_l.bmp` are background pictures，`skin.ini` is the configuration document for the skin, users can customize text colors, fonts, skin creator, and the size and location of each items etc. 

Since version 1.80, an xml format of skin configuration file `skin.xml` has been added. Without the xml skin configuration document, TrafficMonitor will not be able to display temperature and GUP usage.

Since version 1.85, support for background images in png format has been added, you can use the png format to create skins with transparent backgrounds. The file names of the background image files are `background.png` and `background_l.png`.

Click the link below for detailed instruction on skin making: 

[皮肤制作教程 · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/皮肤制作教程)

# Configuring Options
<img src="./Screenshots/en_us/option.jpg" style="zoom:80%;" /><br>
Choosing "Options..." in the pop-up menu allows users to access the options configuration. In the dialog box of options configuration, the user can set the text color, text font, background color, net speed unit, and displayed text etc. for the main window and task window separately. 

In "Regular Configurations", users can change the settings on whether the program conducts auto-update and whether the program runs automatically when the computer starts up. Users can also configure when notifications need to be sent. 

For version 1.72 and later, users can configure text colors for each item individually. Check the option to "Designate Colors for Each Items", click the color box on the right of "text colors" to prompt a pop-up dialog box for detailed color configuration where users can designate colors for each items inidividually. 

# Plug-in system

For version 1.82 and later, plug-in system has been added. The plug-in dll must be placed in the "plugins" directory, at the same level directory with "TrafficMonitor.exe". The plug-in should load automatically as the program starts up. Users can view and manage the loaded plugins in the pop-up menu "More Functions"-"Plugin Management".

For instructions on how to develop the plugins for TrafficMonitor, please see [Plugin Development Guide · zhongyang219/TrafficMonitor Wiki (github.com)](https://github.com/zhongyang219/TrafficMonitor/wiki/Plugin-Development-Guide).

To download the TrafficMonitor plugins, please [click here](https://github.com/zhongyang219/TrafficMonitorPlugins/blob/main/download/plugin_download.md).

# About the hardware monitoring function

Standard reads temperatures through [LibreHardwareMonitor](https://github.com/LibreHardwareMonitor/LibreHardwareMonitor). Both editions use Windows performance counters for GPU utilization. See [GPU readings after a driver update](./Help_en-us.md#gpu-readings-after-a-driver-update) or [temperature troubleshooting](./Help_en-us.md#about-the-temperature-monitoring-of-trafficmonitor) for the relevant checks.

It should also be noted that the temperature monitoring function is turned off by default. If users want to use the temperature monitoring function in TrafficMonitor, please go to ["Option Settings"-"General Settings"-"Hardware Monitoring"](https://github.com/zhongyang219/TrafficMonitor/wiki/选项设置#硬件监控) to enable it.

**Note: The hardware monitoring function (including temperature monitoring and GPU usage monitoring) may still have some issues, which might consume more CPU and RAM. According to the feedback from some users, turning on the temperature function causes issues such as program crashing and system crashing, etc. Please consider the above risks before turning on the hardware monitoring function. Otherwise, please do not use the hardware monitoring function.**

# Update log

**[Click here to view the update log.](./UpdateLog/update_log_en-us.md)**

# Downloads

This fork is unaffiliated with `www.trafficmonitor.cn`. Use [this repository’s GitHub Releases](https://github.com/100pangci/TrafficMonitor/releases) for published builds. The upstream wiki, skin library and plugin catalog are shared resources.
