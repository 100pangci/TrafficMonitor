#include "stdafx.h"
#include "Win11TaskbarDlg.h"
#include "WindowsSettingHelper.h"

static CRect GetTaskbarChildRect(HWND taskbar, LPCWSTR class_name, HWND& child)
{
    CRect rect;
    if (::IsWindow(child) && ::GetWindowRect(child, rect) && !rect.IsRectEmpty())
        return rect;

    //任务栏子窗口可能被重建，也可能存在多个同名窗口，跳过矩形为空的窗口
    HWND wnd{};
    while ((wnd = ::FindWindowEx(taskbar, wnd, class_name, nullptr)) != nullptr)
    {
        if (wnd != child && ::GetWindowRect(wnd, rect) && !rect.IsRectEmpty())
        {
            child = wnd;
            return rect;
        }
    }
    child = nullptr;
    rect.SetRectEmpty();
    return rect;
}

static bool GetWindowRectInParent(HWND hWnd, HWND hParent, CRect& rect)
{
    if (!::IsWindow(hWnd) || !::IsWindow(hParent) || !::GetWindowRect(hWnd, rect))
        return false;
    //任务栏窗口是任务栏的子窗口，比较位置时必须使用相对于父窗口的坐标
    ::MapWindowPoints(HWND_DESKTOP, hParent, reinterpret_cast<LPPOINT>(&rect), 2);
    return true;
}

// Some secondary taskbars expose no tray HWND. Measure local time/date
// rather than assuming the default date format and text size.
int CWin11TaskbarDlg::SecondaryClockWidth()
{
    const auto now = GetTickCount64();
    if (m_clock_width && m_clock_dpi == GetDPI() && now < m_clock_check)
        return m_clock_width;
    m_clock_check = now + 10000;
    m_clock_dpi = GetDPI();
    m_clock_width = DPI(88);
    NONCLIENTMETRICS metrics{ sizeof(metrics) };
    if (!SystemParametersInfo(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0))
        return m_clock_width;
    CClientDC dc(this);
    auto fontInfo = metrics.lfMessageFont;
    fontInfo.lfHeight = MulDiv(fontInfo.lfHeight, GetDPI(), dc.GetDeviceCaps(LOGPIXELSY));
    CFont font;
    if (!font.CreateFontIndirect(&fontInfo))
        return m_clock_width;
    auto old = dc.SelectObject(&font);
    WCHAR date[256]{}, timeText[128]{};
    GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, nullptr, nullptr, date, _countof(date));
    GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, nullptr, nullptr, timeText, _countof(timeText));
    const int width = (std::max)(dc.GetTextExtent(date).cx, dc.GetTextExtent(timeText).cx);
    dc.SelectObject(old);
    m_clock_width = (std::max)(m_clock_width, width + DPI(24));
    return m_clock_width;
}

void CWin11TaskbarDlg::AdjustTaskbarWndPos(bool force_adjust)
{
    if (m_hTaskbar == nullptr || !::IsWindow(m_hTaskbar) || m_rcTaskbar.IsRectEmpty())
        return;
    CRect rc_notify = GetTaskbarChildRect(m_hTaskbar, L"TrayNotifyWnd", m_hNotify);
    CRect rc_start = GetTaskbarChildRect(m_hTaskbar, L"Start", m_hStart);
    //将坐标转换为相对于任务栏左上角的位置
    if (!rc_notify.IsRectEmpty())
        rc_notify.OffsetRect(-m_rcTaskbar.left, -m_rcTaskbar.top);
    if (!rc_start.IsRectEmpty())
        rc_start.OffsetRect(-m_rcTaskbar.left, -m_rcTaskbar.top);
    m_rcNotify = rc_notify;
    m_rcStart = rc_start;

    //设置窗口大小
    m_rect.right = m_rect.left + m_window_width;
    m_rect.bottom = m_rect.top + m_window_height;

    if (!m_taskbar_on_top_or_bottom)
    {
        //任务栏在屏幕左侧或右侧（竖排）时的定位
        if (!theApp.m_taskbar_data.tbar_wnd_on_left)   //靠近通知区域（竖排时的底部）
        {
            //副屏可能没有通知区域窗口，保留系统时间区域的位置作为回退
            const int notify_top = m_rcNotify.IsRectEmpty() ? m_rcTaskbar.Height() - DPI(88) : m_rcNotify.top;
            m_rect.MoveToY(notify_top - m_rect.Height() - 2);
        }
        else                                            //靠近开始按钮（竖排时的顶部）
        {
            if (theApp.m_taskbar_data.tbar_wnd_snap)
            {
                const int start_bottom = m_rcStart.IsRectEmpty() ? DPI(88) : m_rcStart.bottom;
                m_rect.MoveToY(start_bottom + 2);
            }
            else
            {
                m_rect.MoveToY(2);
            }
        }
        //垂直偏移
        m_rect.MoveToY(m_rect.top + DPI(theApp.m_taskbar_data.window_offset_top));
        //水平方向在任务栏内居中，并确保不越界
        int x_pos = (m_rcTaskbar.Width() - m_rect.Width()) / 2 + DPI(theApp.m_taskbar_data.window_offset_left);
        const int max_x = m_rcTaskbar.Width() - m_rect.Width() - DPI(2);
        if (x_pos < DPI(2))
            x_pos = DPI(2);
        if (max_x >= DPI(2) && x_pos > max_x)
            x_pos = max_x;
        m_rect.MoveToX(x_pos);
        if (m_rect.top < DPI(2))
            m_rect.MoveToY(DPI(2));
    }
    else
    {
        //任务窗口显示在右侧时，或者Windows11下任务栏左对齐时
        //（Windows11下，如果任务栏设置为左对齐，即使在“任务栏窗口设置”中设置了任务窗口显示在左边，窗口仍然显示在右边）
        if (!theApp.m_taskbar_data.tbar_wnd_on_left || !CWindowsSettingHelper::IsTaskbarCenterAlign())
        {
            //通知区窗口的相对水平位置
            int notify_x_pos = m_rcNotify.left;
            //没有获取到通知区位置的情况
            if (m_rcNotify.IsRectEmpty())
            {
                //Win11副屏没有通知区窗口，估算系统时间区域
                if (m_is_secondary_display)
                    notify_x_pos = m_rcTaskbar.Width() - SecondaryClockWidth();
                //如果不是副屏，但是仍然没有获取到通知区域的位置，使用配置文件中taskbar_right_space_win11指定的值
                else
                    notify_x_pos = m_rcTaskbar.Width() - DPI(theApp.m_taskbar_data.taskbar_right_space_win11);
            }
            //如果显示了小组件，并且任务栏靠左显示，则留出小组件的位置
            if (theApp.m_taskbar_data.avoid_overlap_with_widgets && CWindowsSettingHelper::IsTaskbarWidgetsBtnShown() && !CWindowsSettingHelper::IsTaskbarCenterAlign())
                m_rect.MoveToX(notify_x_pos - m_rect.Width() + 2 - DPI(theApp.m_taskbar_data.taskbar_left_space_win11));
            else
                m_rect.MoveToX(notify_x_pos - m_rect.Width() + 2);
        }
        //任务栏窗口显示在左侧时
        else
        {
            //靠近“开始”按钮
            if (theApp.m_taskbar_data.tbar_wnd_snap && !m_rcStart.IsRectEmpty())
            {
                m_rect.MoveToX(m_rcStart.left - m_rect.Width() - 2);
            }
            //靠近最左侧
            else
            {
                if (CWindowsSettingHelper::IsTaskbarWidgetsBtnShown())
                    m_rect.MoveToX(2 + DPI(theApp.m_taskbar_data.taskbar_left_space_win11));
                else
                    m_rect.MoveToX(2);
            }
        }
        //水平偏移
        m_rect.MoveToX(m_rect.left + DPI(theApp.m_taskbar_data.window_offset_left));
        //设置任务栏窗口的垂直位置
        //注：这里加上(m_rcTaskbar.Height() - rcStart.Height())用于修正Windows11 build 22621版本后触屏设备任务栏窗口位置不正确的问题。
        //在这种情况下m_rcTaskbar的高度要大于m_rcBar的高度，正常情况下，它们的高度相同
        //但是当任务栏上没有任何图标时，m_rcBar的高度会变为0，因此使用rcStart代替
        const int start_height = m_rcStart.IsRectEmpty() ? m_rcTaskbar.Height() : m_rcStart.Height();
        m_rect.MoveToY((start_height - m_rect.Height()) / 2 + (m_rcTaskbar.Height() - start_height) + DPI(theApp.m_taskbar_data.window_offset_top));
    }

    //连接/断开显示器或修改分辨率时，通知区域宽度和开始按钮相对位置可能保持不变，
    //因此每次都用最新计算出的位置和窗口当前实际位置比较，仅在不一致时移动窗口
    CRect current_rect;
    if (force_adjust
        || !GetWindowRectInParent(GetSafeHwnd(), GetParentHwnd(), current_rect)
        || current_rect != m_rect)
    {
        MoveWindow(m_rect);
    }
}

void CWin11TaskbarDlg::InitTaskbarWnd()
{
    m_hNotify = nullptr;
    m_hStart = nullptr;
    m_rcNotify.SetRectEmpty();
    m_rcStart.SetRectEmpty();
}

void CWin11TaskbarDlg::ResetTaskbarPos()
{
}

HWND CWin11TaskbarDlg::GetParentHwnd()
{
    return m_hTaskbar;
}

void CWin11TaskbarDlg::CheckTaskbarOnTopOrBottom()
{
    CRect rect;
    if (m_hTaskbar != 0 && ::IsWindow(m_hTaskbar) && ::GetWindowRect(m_hTaskbar, rect))
        m_taskbar_on_top_or_bottom = (rect.Width() >= rect.Height());
    else
        m_taskbar_on_top_or_bottom = true;
}
