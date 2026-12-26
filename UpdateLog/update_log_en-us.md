**[简体中文](./update_log.md) | [繁體中文](./update_log_zh-tw.md) | English**

# TrafficMonitor Update log
## V1.89.1 (2026/12/26)

- Standard and Lite now rediscover GPUs and retry utilization and dedicated memory monitoring after a display driver update or reset. Monitoring resumes when a manually selected adapter returns, without restarting TrafficMonitor.
- GPU utilization now prefers Windows performance counters for the selected adapter. In Auto mode, Standard can fall back to hardware sensors. Missing sensor readings no longer appear as 0%.

## V1.89 (2026/12/26)

- Standard and Lite now display used and total dedicated GPU memory and percentage. Choose an adapter automatically or manually in General Settings. Usage and capacity refer to the same GPU. A disconnected selection is retained. Manual selection also controls GPU utilization. Temperature still uses the existing sensor source.
- Customize taskbar graph colors by item and save them in separate light and dark presets. Enable Ping to plot latency and display loss over the last 60 probes.
- Fix PNG bitmap cleanup, taskbar handle access during plugin initialization, D3D10 query polling and mixed-DPI settings pages.
- Save complete traffic snapshots atomically. If history is unreadable or incomplete, keep both files intact, run in read-only mode and try to display the backup.

## V1.88 (2026/12/26)

- Set speed precision separately for the floating window and taskbar. Keep automatic formatting or select 0 to 8 decimal places in compact and regular modes, with byte or bit units. Taskbar sizing accounts for fixed precision.
- Enable optional background Ping in General Settings. Choose Alibaba DNS, Google DNS or a custom IPv4 address. The interval ranges from 1 to 3600 seconds and defaults to 15 seconds. Timeouts display NA.
- See the target and latency in tooltips or select Ping in the taskbar display items. XML skins can use a ping field. Other layouts can optionally show Ping in the memory slot.

## V1.87.1 (2026/12/26)

- Point updates, downloads, the FAQ and release notes to this GitHub fork. Remove the Gitee selector and prefer the ARM64EC package on ARM64EC.
- Track 64-bit byte deltas per interface. Handle counter resets and invalid intervals, reset baselines after sleep, and retry the selected connection without changing a manual preference.
- Show monitor names and resolutions. Fall back to the primary taskbar while disconnected and match the device path on reconnect. Improve DPI handling and secondary clock spacing.
- Standard edition adds an opt-in setting to pause GPU sensors on battery. Windows performance counters still provide utilization. Hardware temperature polling for all GPUs resumes on AC power.

## V1.87 (2026/12/26)

**New Features**

- Added the "Committed Memory" display option for both the main window and taskbar window. #2433
- Added the "System Uptime" taskbar item and system uptime information in tooltips. #2329
- Added Dutch, Thai, and Indonesian language support. #2383 #2430 #2419
- Updated the plugin interface to v9 and added an `IPluginDrawer` bitmap region drawing overload so plugins can draw part of a bitmap. #2439

**Bug Fixes**

- Upgraded LibreHardwareMonitorLib and its dependencies to 0.9.6, removed the WinRing0 driver dependency, and added PawnIO driver support to resolve security software false positives and improve sensor compatibility with new hardware. #2164 #2343 #2331 #2298 #2320 #2266 #2247 #2352 #2360 #2308 #2378 #2375 #2291 #2461 #2222 #1985
- Fixed repeated hardware monitoring error dialogs after sampling failures. Failures are now logged and retried after resetting the hardware monitor in 10 seconds while other monitoring continues. #2444
- Fixed hardware readings being published before sampling finished; readings are now published together after each sample completes.
- Fixed a 0xC0000374 heap corruption crash caused by a GetIfTable buffer-size mismatch when the network adapter count changes, and added null-pointer and bounds checks. #995 #2417
- Fixed heap corruption caused by concurrent cross-thread access to IniConnection and a dangling reference in the connection details dialog. #995 #2417
- Fixed settings loss or partial writes when saving INI files during forced exits or power loss by saving to a temporary file and replacing the original atomically. #2300 #2476
- Fixed the application potentially blocking Windows shutdown/sign-out or failing to save data; data is now saved during WM_ENDSESSION. #2464
- Fixed incremental history traffic saves dropping the latest record from the previous day, and added atomic writes and wide-character path support. #2425 #2269 #2238 #2225 #2083
- Fixed the taskbar window not appearing on vertical Windows 11 taskbars, and its position not updating after display settings changes or tray window recreation. #2463 #2475
- Fixed an issue where an empty Windows 11 taskbar rectangle could still trigger taskbar window position adjustments.
- Fixed taskbar text being clipped vertically when using a larger font. #2415 #2473
- Fixed the taskbar "Show Dashed Box" option depending on graph toggles and taskbar item dashed boxes not rendering correctly. #2466 #2470
- Fixed inaccurate taskbar plugin text width measurement in Direct2D mode that caused clipped text. #2440 #2469
- Fixed black screens or crashes when resizing the taskbar window in Direct2D + DirectComposition mode. #2432 #2468
- Fixed the taskbar window disappearing when only stale plugin display item IDs were enabled. #2391 #2471
- Fixed tooltip text exceeding MFC's 1024-character limit and causing an exception. #2413 #2472
- Fixed total traffic values at or above 1000 MB being truncated in the taskbar. #2446 #2393 #2448
- Fixed insufficient width estimates for taskbar memory usage and CPU frequency items that caused values to be clipped. #2220 #2169 #2474
- Fixed upload/download labels not swapping along with their values when "Swap upload and download positions" was enabled. #2283 #2412
- Fixed font, text color, and other skin settings being saved to the wrong configuration section with the default skin and lost after restarting. #2285
- Fixed the transparent background option being treated as opaque and automatically disabled when switching between dark and light themes. #2384 #2126 #2010
- Fixed clipping regions set by plugins with SetDrawRect leaking into subsequent taskbar items. #2439
- Fixed crashes in Direct2D mode when some plugins passed an empty rectangle. #2401
- Fixed a buffer copy out-of-bounds risk in the crash reporting module and missing null-pointer and write-protection checks in the text drawing manager. #2390 #2414
- Fixed the auto-start scheduled task having too low a priority and being deprioritized under high load. #1956 #2345
- Fixed overly long Portuguese UI strings causing overlapping controls and clipped text in settings dialogs. #2281
- Fixed compilation errors in DrawCommonHelper under Chinese code pages and unified the encoding and line endings of newly added language files.
- Fixed typos in English documentation. #2457

**Performance Improvements**

- When a single network connection is selected, only that connection's statistics are read, avoiding high USB network adapter load from polling hidden interfaces. #2467
- Avoided redrawing the taskbar window at 10 fps when no graph or plugin items are displayed; it is now redrawn when data updates, reducing CPU usage and power consumption. #2310 #2354 #2046

## V1.86(2026/03/29)

**New Features**

- Added the feature to display the taskbar window on secondary monitors. #2037 #1974 #1952 #1944 #1875 #1870 #1863 #1734
- Refactored multilingual code; multilingual strings are now configured in external INI files for easier localization. Added support for new languages such as German, Italian, Russian, Polish, Brazilian Portuguese, Turkish, Hebrew.
- Replaced the skin list control in the skin selection interface with a ListBox.
- Controls in the Options Settings dialog now support dynamic resizing.
- The vertical scrollbar in the Options Settings dialog no longer resets when resizing.
- The width of items in the taskbar window now supports dynamic adjustment.
- Added the feature for the taskbar resource usage graph background color to follow the Windows theme color.
- Added the ability to save fonts, text colors, and display text separately for each skin.
- Added a right-click menu in the Display Text Settings dialog to restore defaults for individual items.
- Added the display of call stack in crash information dialog. Add the function of writing the crash information to the log file.
- Added the display of GPU and hard disk utilization for the Lite version.

**Bug Fixes**

- Fixed the issue where the update source in "General Settings" was not saved. #2020 #1561 #1119
- Fixed incorrect font size in the preview image of the skin selection dialog when DPI settings differ across multiple monitors.
- Fixed incorrect DPI when the floating window moves between monitors with different DPI settings.
- Fixed the issue where built-in items in the taskbar could not be fully removed when plugin items were displayed, leaving an upload speed item. #1965
- Optimized the style of color display in the "Color Display" control in the Options Settings dialog. Fixed the issue where noticeable blank space appeared on the right side of the control when more than 8 colors were displayed.
- Fixed the issue where changing the value in the "Font Size" text box in the main window and taskbar window settings did not take effect after clicking "Apply."
- Fixed the inconsistency between the network speed unit in the taskbar window tooltip and the settings.
- Fixed the issue where CPU frequency did not follow the "Separate value and unit with a space" option.
- Added handling to reinitialize connections after resuming from sleep mode, resolving the issue where network speed could not be retrieved after waking from sleep.
- Fixed the issue that the correct font could not be obtained when font name in the skin file contains Unicode characters. Fixed some logical problems when parsing the skin file.
- Improved in other details.

## V1.85.1 (2025/02/10)

* Fixed the problem that when using third-party software to change to the classical taskbar in Windows 11, the option "Taskbar window appears to the left of the taskbar" in the Taskbar Window Settings is not available.

* Fixed the problem that the position of the taskbar windows is not correct when there is no any icon on the taskbar. #1913
* Fixed the problem that the "Network speed data width" does not take effect when clicking "Apply" in the Taskbar Window Settings. #1916
* Windows 11 related settings in Taskbar Windows Settings moved to the new dialog. Add an option to avoid overlapping with right Widgets.
* Fixed the problem that when "CPU" in Hardware Monitoring is not enabled, the "CPU usage acquisition method" will be changed back to the "Based on CPU time" when set it to "Use the performance counter".
* Fixed the problem of messy charactors in the acknowledgement dialog.
* Fixed the problem that the displayed net speed may be larger than the actual net speed when the "Monitoring intervals" is set too small. #1263 #1674
* Fixed the problem that the "Memory available" in the taskbar window cannot be fully displayed when the memory exceeds 100G. #1722

## V1.85 (2025/01/21)

**Feature Updates:**

* Add Direct2D rendering method to the taskbar window, whitch solve the problem that sometimes the edges of fonts are jagged. #1156
* Add the support for Intel graphics cards for graphics card monitoring function.
* Add a plugin menu to the context menu when right-clicking on a plugin item.
* Add the plugin icon in the plugin management dialog, add plugin command for the context menu.
* The maximum value of the monitoring interval is adjusted to 30s.
* Add the options for "Window offset top" and "Vertical Margin" in the Taskbar Window Settings.
* Add the support for transparent background images in png format to the main window.
* Add the function of automatically switching skins according to the dark / light Windows color mode. #1013
* Add the function of displaying the resource usage graph of the plug-in items in the taskbar, and updated the corresponding plug-in interface. #1077
* Add the display of today's total traffic in the main window and taskbar window. #1174
* Add "Enable colorful emoji" option in the taskbar window settings (Direct2D rendering only).
* Upper limit of temperature notification in general settings adjusted to 120 degrees. #1814
* Add the support for Arm64EC. #1703
* Add the ability to display CPU frequency in Lite version.
* Add default text color to "Preset 2" and "Preset 3" in Taskbar Settings - Preset.

**Issue fixed:**
* LibreHardwareMonitorLib.dll is updated to version 0.9.4. Solve the problem that hardware monitor information of some devices can't be displayed correctly.
* Fixed the problem that the position of the  taskbar window is incorrect for touchscreen devices after Windows 11 build 22621.
* Fixed the problem that the position of the taskbar window is incorrect when the Widgets did not exist under Windows 11. #1582
* Fixed the problem that the taskbar window would overlap with the system Widgets when it was displayed on the right side under Windows 11.
* Fixed the problem of scrolling too fast when using touchpad gestures in the Options Settings dialog.
* Fixed the problem that the display of CPU frequency in the mouse tip of the main window is incorrect.
* Fixed the problem that the display text for the plugin items in the skin files is invalid. #1813
* Fixed the problem that if the notification area icon is hidden, it reappears after the notification popup. #1814 #1812 #1811

## V1.84.1 (2022/11/18)

* Fixed the issue that the taskbar window cannot be displayed on the left side in Window 11.
* Fixed the issue that the information in the taskbar window could not be fully displayed when the taskbar on the left or right side of the desktop.
* Fixed the issue in Windows 11 22H2, when all the windows are closed and no icons are fixed on the taskbar, the position of the taskbar window is not correct.
* Added the support of long press to show context menu in touchscreen devices.
* Fixed the issue that the position of the taskbar window is not correct due to the wide search button in the latest version of Windows 11.
* Fixed the issue that the size of "About" dialog box is not correct.

## V1.84 (2022/10/05)

* Fixed the problem that the position of the taskbar window is not correct in Windows 11 22H2.
* Fixed the problem that the taskbar window overlapped with the system widgets when the taskbar window displayed on the left side in Windows 11.
* Added display of CPU frequency.
* Fixed the problem that the "/s" of the net speed is missing in the main window.
* Fixed the problem that may cause insufficient string buffer when writing INI files.
* Updated the plugin interface that allows plugin response keyboard events.
* Fixed the problem that the taskbar window would not display properly after switching between different DPI monitors.
* Fixed the problem where "Options" dialog box would pop up when selecting "Details" from the context menu in the "Plugin Management" dialog.
* Update the HardwareMonitor lib to resolve the problem that the temperature of Intel 12th Gen processor cannot be obtained.

## V1.83 (2022/02/03)

* Fixed the problem that when there is already a task plan of auto-run, the auto-run at start up will be failed to set.
* Added the "Program is already running" dialog box at the program is started when there is already a TrafficMonitor process running.
* Added the plug-in information in the mouse tool tips.
* Fixed an issue where plugins could still be loaded if they were disabled.
* Added the support of free sorting of plugin items in the taskbar.
* Added the function to select the network connections to be displayed in the "Network Connection List" in the option settings.
* Added the function of displaying the total network speed.
* Added the function of displaying the network speed graph in the taskbar.
* Fixed the problem that only one hard disk can be displayed when there are multiple hard disks with the same name in the hardware monitor.
* Optimize the display effect of the resource usage graph in plot mode of the taskbar window.
* Change the "Display Settings" in the taskbar window context menu from menu to dialog box.
* Added "Refresh connection list" command to "Select Network Connections" menu.
* Fixed some crashes.

## V1.82 (2021/12/12)

* Added a new plug-in system, you can display more customized content in the taskbar window and the main window through the plug-in.
* Added the "Task Manager" command to the taskbar window context menu.
* Added the "Apply" button to the option settings dialog.
* Added weekly view in historical traffic statistics.
* Added the setting of task bar item spacing.
* Fixed the problem that the taskbar window context menu cannot pop up in the dark mode of Windows 11.
* Fixed the problem that the taskbar window could not be displayed when the taskbar was restored to the Windows 10 style using software such as StartAllBack under Windows 11.

## V1.81 (2021/07/27)

* Fixed some crashes since version 1.80.
* Added the support of custom sorting of the items in the taskbar window.
* When the number of items displayed in the taskbar window is odd, the last item is arranged vertically to save space on the taskbar.
* Added the function of monitoring the hard disk usage.
* Add some settings in the right-click menu to the option settings dialog.
* Added the support for multiple monitors of the main window. You can move the main window to other monitors without checking "Allow out of screen boundaries".

## V1.80.3 (2021/05/29)

* Fixed the problem that the CPU temperature cannot be displayed
* Added the function to select the temperature of specified CPU core to monitor.
* Fixed a problem that caused the program crashed.

## V1.80.2 (2021/05/22)

* Fixed several issues that cause the program crashed.
* Use LibreHardwareMonitor to obtain temperature information.
* Added the function to select the temperature of which hard drive to monitor.
* Added the function to select the hardware to monitor.
* Fix the problem that the LibreHardwareMonitorLib.sys file is not released when the program exits.

## V1.80.1 (2021/05/17)

* Fixed the problem that the temperature of AMD GPU could not be obtained.
* Fixed the problem that the program crashes when automatically switching to the light mode color preset.
* Fixed the problem that the temperature of the 11th generation Intel processor cannot be obtained.
* Fixed the problem that the auto-start setting does not work.

## V1.80 (2021/05/15)

* Added the function of monitoring the temperature of CPU, GPU, hard disk and main board.
* Added the function of monitoring the GPU usage.
* Fixed the problem that the historical traffic statistics is not correct caused by the data overflowed.
* Fixed the problem that the main window position was incorrect after the screen resolution was changed.
* Fixed the problem that the size of the interface elements of the main window and taskbar window would not change after the system DPI was changed.
* Added the ability to freely specify display items in the taskbar window.
* Added xml format of the main window skin, supporting temperature display.
* Fixed the problem that the sub-windows in the option settings cannot be scrolled by the touch screen when using a touch screen device.
* Put the processing of checking for updates into a background thread to solve the problem that the program does not respond for a long time when checking for update.
* Fix the problem that the program is abnormal after pressing Alt+F4 in the taskbar window.
* Added support for net speeds above 4GB per second.
* Added the option to set the update source as Gitee to solve the problem that the program cannot be updated sometimes due to the inaccessibility of GitHub in mainland China.
* Added setting of memory display mode.
* Fix the problem that the currently monitored network connection is closed or disabled, the previously monitored network connection cannot be automatically selected after restarted.
* Auto run at boot is realized by Task Scheduler to solve the problem that the auto run at boot dose not work sometimes.
* Fix some crashes.
* Improvements in other details.

## V1.79.1 (2020/08/05)

* Fix the problem of registry handle leak.
* Fixed the problem that CPU and memory usage are not counted when the main window and taskbar window are not displayed.

## V1.79 (2020/07/30)

* Add the function of automatically adapts to the Windows 10 dark/light theme of the taskbar window color.
* Add the function of automatically adapts to the Windows 10 dark/light theme of the notification area icon.
* Add the option of CPU usage acquisition method. Fix the problem that the CPU usage may always 0 of some users.
* Remove the option of "Transparent color" in "Options"-"Taskbar Window Settings", and add the option of "Background Color Transparent".
* Allows only CPU and memory usage displayed in the taskbar window without the net speed.
* Fixes an problem that the settings may not be saved after the shutdown.
* Add the setting of "the first day of the week" in the "Historical Traffic Statistics"-"Calendar View".
* Add the function of displaying history traffic by day, month, quarter and year in the "Historical Traffic Statistics"-"List View".
* May fixed the problem of the loss of historical traffic data in small probability.
* Fixed the problem that the right-click menu cannot pop up if the taskbar window background is set to transparent in Windows 10 light theme.
* Fixed the problem that traffic statistics does not support data exceeding 2TB.
* Added icons for menu items.
* Save the data to the AppData directory when the program's directory cannot be written.
* Add the function of setting the monitoring interval.

## V1.78 (2020/03/21)

* Add the function to open the specified application by double-clicking the main window or taskbar window.
* Add the function to display the CPU and memory utilization status bar in the taskbar window.
* Fix the inconsistence of CPU usage with the task manager in Windows 10.
* Added option to show mouse tool tips.
* Added the function to set the taskbar color according to Windows 10 light mode when the program is first started.
* Added the function of preset schemes in the taskbar settings.
* Improvements in other details.

## V1.77 (2019/05/01)
* Add the transparent color setting of the task window. Fix the problem that the text color of the taskbar window cannot be set to black when the taskbar is white (Set the transparent color in "Options" - "Taskbar Window Settings").
* Add the function to display crash information when the program crashes.
* Fix the problem that the screen will flicker when the Windows Explorer restarts if the taskbar window is displayed.
* Display monitoring information when the mouse points to the notification area icon.
* Fixed the problem that the network speed could not be displayed when using a Bluetooth network.
* Added x64 version.
* Improvements in other details.
### Release Notes:
This update solves the problem that the text is not clear in the taskbar when the taskbar is white in the latest version of Windows 10. You need to manually set the transparent color in "Options" - "Taskbar Window Settings" - "Transparent Color". It is an opaque effect when the transparent color is not black and is different from the background color, and is transparent if it is the same as the background color. In the Windows 10 white taskbar, it is recommended to set as the following picture:
![白色任务栏截图](https://user-images.githubusercontent.com/30562462/57004858-36b55300-6c05-11e9-89d8-9911dc99f09c.PNG)
## V1.76 (2018/11/11)
* Fix the problem that the resolution changes may cause the program crash.
* Add the options for the saving location of the configuration files.
* Fix the problem that the vertical position of the taskbar window was incorrect when the resolution changed.
* Add the display of today’s upload and download traffic. Add the upload and download traffic statics in the history traffic static dialog.
* Improvements in other details.
