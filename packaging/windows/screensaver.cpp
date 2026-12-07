// Native Windows screensaver host and explicit per-user selection/settings actions.
#ifndef UNICODE
#define UNICODE
#endif
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <wtsapi32.h>
#include <vector>
#include <string>
#include <algorithm>
#include <cstring>
#include "screensaver_args.h"

struct View { HWND host = nullptr; HANDLE process = nullptr; DWORD pid = 0; HWND child = nullptr; RECT bounds{}; };
static std::vector<View> views;
static bool stopping = false;
static bool display_change_pending = false;
static ULONGLONG display_change_at = 0;
static int exit_code = 0;
static bool preview = false;
static HWND preview_parent = nullptr;
static HANDLE job = nullptr;
static ULONGLONG started = 0;
static POINT initial_mouse{};
static const wchar_t* host_class = L"LivingEarth3D.SaverHost";

static void stop() { stopping = true; PostQuitMessage(0); }
static void schedule_display_rebuild() {
    display_change_pending = true;
    display_change_at = GetTickCount64();
}
static LRESULT CALLBACK host_proc(HWND window, UINT message, WPARAM w, LPARAM l) {
    switch (message) {
        case WM_QUERYENDSESSION:
            // A query can be canceled. Allow shutdown, but do not tear down yet.
            return TRUE;
        case WM_ENDSESSION:
            // Only a committed logoff/shutdown should stop the saver.
            if (earth_saver::session_end_committed(w != FALSE)) stop();
            return 0;
        case WM_CLOSE: stop(); return 0;
        case WM_DISPLAYCHANGE:
            // Display topology can settle over several broadcasts. Rebuild once after a quiet interval.
            if (!preview) schedule_display_rebuild();
            return 0;
        case WM_DPICHANGED: {
            // A scale-only change may not emit WM_DISPLAYCHANGE. Use the suggested
            // rectangle to identify the target monitor, then retain its physical bounds.
            // tick() resizes the embedded renderer to the resulting host client area.
            if (!preview && IsWindowVisible(window)) {
                const RECT* suggested = reinterpret_cast<const RECT*>(l);
                HMONITOR monitor = suggested
                    ? MonitorFromRect(suggested, MONITOR_DEFAULTTONEAREST)
                    : MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
                MONITORINFO info{}; info.cbSize = sizeof(info);
                const bool monitor_found = monitor != nullptr;
                const bool monitor_info_read = monitor_found && GetMonitorInfoW(monitor, &info) != FALSE;
                int width = 0, height = 0;
                const bool bounds_valid = monitor_info_read &&
                    earth_saver::monitor_dimensions(info.rcMonitor.left, info.rcMonitor.top,
                                                    info.rcMonitor.right, info.rcMonitor.bottom,
                                                    width, height);
                const bool host_position_updated = bounds_valid &&
                    SetWindowPos(window, nullptr, info.rcMonitor.left, info.rcMonitor.top,
                                 width, height, SWP_NOZORDER | SWP_NOACTIVATE) != FALSE;
                if (earth_saver::dpi_update_requires_topology_rebuild(
                        monitor_found, monitor_info_read, bounds_valid, host_position_updated)) {
                    // A transient DPI-only API failure gets one debounced full-topology
                    // recovery attempt. The existing host stays alive until that rebuild.
                    // The rebuild still rejects empty/partial enumeration before rendering.
                    schedule_display_rebuild();
                }
            }
            return 0;
        }
        case WM_POWERBROADCAST:
            if (!preview && earth_saver::power_broadcast_action(static_cast<uint32_t>(w)) ==
                              earth_saver::PowerBroadcastAction::RebuildTopology) {
                // Time spent asleep can make the old input grace period expire. Reset
                // it before Windows delivers wake-related pointer movement, then let
                // the existing 350 ms debounce rebuild all hosts and owned renderers.
                started = GetTickCount64();
                GetCursorPos(&initial_mouse);
                schedule_display_rebuild();
            }
            // PBT_APMSUSPEND is intentionally not a stop request. The resume event
            // rebuilds the renderer after the display/GPU stack is available again.
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (w == WTS_SESSION_LOCK || w == WTS_SESSION_LOGOFF || w == WTS_CONSOLE_DISCONNECT || w == WTS_REMOTE_DISCONNECT) stop();
            return 0;
        case WM_SETCURSOR: if (!preview) { SetCursor(nullptr); return TRUE; } break;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint; HDC dc = BeginPaint(window,&paint);
            FillRect(dc,&paint.rcPaint,(HBRUSH)GetStockObject(BLACK_BRUSH));
            EndPaint(window,&paint); return 0;
        }
    }
    return DefWindowProcW(window,message,w,l);
}
static std::wstring app_path() {
    wchar_t path[32768]; DWORD n = GetModuleFileNameW(nullptr,path,32768);
    if (!n || n >= 32768) return L"";
    std::wstring root(path,n);
    return root.substr(0,root.find_last_of(L"\\/"))+L"\\LivingEarth3D.exe";
}
static std::wstring saver_path() {
    wchar_t path[32768]; DWORD n=GetModuleFileNameW(nullptr,path,32768);
    return (!n || n>=32768) ? L"" : std::wstring(path,n);
}
static int open_settings() {
    wchar_t system[32768]; UINT n=GetSystemDirectoryW(system,32768);
    if (!n || n>=32768) return 7;
    const std::wstring control=std::wstring(system,n)+L"\\control.exe";
    // Documented Control Panel entry point; no command shell or PATH lookup.
    auto result=ShellExecuteW(nullptr,L"open",control.c_str(),L"desk.cpl,screensaver,@screensaver",nullptr,SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(result)>32 ? 0 : 7;
}
static bool saver_policy() {
    for (HKEY root : {HKEY_CURRENT_USER,HKEY_LOCAL_MACHINE}) {
        HKEY key=nullptr;
        if (RegOpenKeyExW(root,L"Software\\Policies\\Microsoft\\Windows\\Control Panel\\Desktop",0,KEY_QUERY_VALUE,&key)==ERROR_SUCCESS) {
            DWORD size=0;
            bool forced=false;
            for (const auto name : {L"SCRNSAVE.EXE",L"ScreenSaveActive",L"ScreenSaveTimeOut",L"ScreenSaverIsSecure"})
                if (RegQueryValueExW(key,name,nullptr,nullptr,nullptr,&size)==ERROR_SUCCESS) forced=true;
            RegCloseKey(key);
            if (forced) return true;
        }
    }
    return false;
}
static int select_saver(bool show_settings=true) {
    if (saver_policy()) return 5;
    const std::wstring path=saver_path();
    if (path.empty() || GetFileAttributesW(app_path().c_str())==INVALID_FILE_ATTRIBUTES) return 3;
    HKEY key=nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,L"Control Panel\\Desktop",0,KEY_SET_VALUE,&key)!=ERROR_SUCCESS) return 6;
    LONG result=RegSetValueExW(key,L"SCRNSAVE.EXE",0,REG_SZ,reinterpret_cast<const BYTE*>(path.c_str()),DWORD((path.size()+1)*sizeof(wchar_t)));
    RegCloseKey(key);
    if (result!=ERROR_SUCCESS) return 6;
    if (!SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE,TRUE,nullptr,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE)) return 6;
    return show_settings ? open_settings() : 0;
}
static int configure_timer(unsigned minutes, bool secure) {
    if (saver_policy()) return 5;
    BOOL active_before=FALSE,secure_before=FALSE; int timeout_before=0;
    if (!SystemParametersInfoW(SPI_GETSCREENSAVEACTIVE,0,&active_before,0) ||
        !SystemParametersInfoW(SPI_GETSCREENSAVESECURE,0,&secure_before,0) ||
        !SystemParametersInfoW(SPI_GETSCREENSAVETIMEOUT,0,&timeout_before,0)) return 6;
    HKEY key=nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,L"Control Panel\\Desktop",0,KEY_QUERY_VALUE|KEY_SET_VALUE,&key)!=ERROR_SUCCESS) return 6;
    wchar_t prior[32768]{}; DWORD bytes=sizeof(prior),type=0;
    LONG query=RegQueryValueExW(key,L"SCRNSAVE.EXE",nullptr,&type,reinterpret_cast<BYTE*>(prior),&bytes);
    bool absent=query==ERROR_FILE_NOT_FOUND;
    if (!absent && (query!=ERROR_SUCCESS || type!=REG_SZ || bytes>=sizeof(prior))) {RegCloseKey(key);return 6;}
    int result=select_saver(false);
    BOOL actual_secure=FALSE,actual_active=FALSE; int actual_timeout=0;
    if (result==0 && SystemParametersInfoW(SPI_SETSCREENSAVETIMEOUT,minutes*60,nullptr,3) &&
        SystemParametersInfoW(SPI_SETSCREENSAVESECURE,secure?TRUE:FALSE,nullptr,3) &&
        SystemParametersInfoW(SPI_GETSCREENSAVETIMEOUT,0,&actual_timeout,0) &&
        SystemParametersInfoW(SPI_GETSCREENSAVESECURE,0,&actual_secure,0) &&
        SystemParametersInfoW(SPI_GETSCREENSAVEACTIVE,0,&actual_active,0) &&
        actual_timeout==int(minutes*60) && (actual_secure!=FALSE)==secure && actual_active) {
        RegCloseKey(key);return 0;
    }
    // Restore the previous account settings on a handled partial failure.
    if (absent) RegDeleteValueW(key,L"SCRNSAVE.EXE");
    else RegSetValueExW(key,L"SCRNSAVE.EXE",0,REG_SZ,reinterpret_cast<const BYTE*>(prior),bytes);
    RegCloseKey(key);
    SystemParametersInfoW(SPI_SETSCREENSAVETIMEOUT,UINT(timeout_before),nullptr,3);
    SystemParametersInfoW(SPI_SETSCREENSAVESECURE,secure_before,nullptr,3);
    SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE,active_before,nullptr,3);
    return result ? result : 6;
}
static int unregister_saver() {
    HKEY key=nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,L"Control Panel\\Desktop",0,KEY_QUERY_VALUE|KEY_SET_VALUE,&key)!=ERROR_SUCCESS) return 0;
    wchar_t current[32768]{}; DWORD bytes=sizeof(current),type=0;
    LONG result=RegQueryValueExW(key,L"SCRNSAVE.EXE",nullptr,&type,reinterpret_cast<BYTE*>(current),&bytes);
    if (result==ERROR_SUCCESS && type==REG_SZ && bytes<sizeof(current)) {
        std::wstring selected(current);
        if (selected.size()>1 && selected.front()==L'"' && selected.back()==L'"') selected=selected.substr(1,selected.size()-2);
        if (_wcsicmp(selected.c_str(),saver_path().c_str())==0) {
            RegDeleteValueW(key,L"SCRNSAVE.EXE");
            SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE,FALSE,nullptr,SPIF_UPDATEINIFILE|SPIF_SENDCHANGE);
        }
    }
    RegCloseKey(key);return 0;
}
static bool start_view(View& view, const std::wstring& app) {
    RECT client{};
    if (!GetClientRect(view.host,&client)) return false;
    int width = std::max(1L,client.right), height = std::max(1L,client.bottom);
    std::wstring command = L"\""+app+L"\"";
    for (const auto& argument : earth_saver::renderer_arguments((uintptr_t)view.host,width,height,preview)) command += L" "+argument;
    STARTUPINFOW si{}; si.cb=sizeof(si);
    PROCESS_INFORMATION pi{};
    if (!CreateProcessW(app.c_str(),&command[0],nullptr,nullptr,FALSE,CREATE_SUSPENDED,nullptr,nullptr,&si,&pi)) return false;
    bool assigned = AssignProcessToJobObject(job,pi.hProcess) != FALSE;
    if (assigned) { view.process=pi.hProcess; view.pid=pi.dwProcessId; ResumeThread(pi.hThread); }
    else { TerminateProcess(pi.hProcess,1); CloseHandle(pi.hProcess); }
    CloseHandle(pi.hThread);
    return assigned;
}
static BOOL CALLBACK find_child(HWND window, LPARAM data) {
    View* view = (View*)data; DWORD pid=0;
    GetWindowThreadProcessId(window,&pid);
    wchar_t name[64]{}; GetClassNameW(window,name,64);
    if (pid == view->pid && std::wstring(name) == L"Engine" && IsWindowVisible(window)) { view->child=window; return FALSE; }
    return TRUE;
}
static BOOL CALLBACK add_monitor(HMONITOR, HDC, LPRECT rect, LPARAM) {
    int width = 0, height = 0;
    if (!rect || !earth_saver::monitor_dimensions(rect->left, rect->top, rect->right, rect->bottom,
                                                  width, height)) {
        // Reject invalid/overflowing extents before any signed LONG subtraction
        // or Win32 size conversion, both at startup and after topology rebuilds.
        exit_code = 3;
        stopping = true;
        return FALSE;
    }
    View view; view.bounds=*rect;
    view.host=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW,host_class,L"Living Earth Screensaver",
        WS_POPUP|WS_VISIBLE|WS_CLIPCHILDREN,rect->left,rect->top,width,height,
        nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    if (!view.host) { exit_code=3; stopping=true; return FALSE; }
    views.push_back(view);
    return TRUE;
}
static void discard_unstarted_monitor_hosts() {
    // Enumeration attempts create only empty native hosts. No renderer or session
    // notification is attached until the complete inventory has been accepted.
    for (auto& view : views) if (view.host) DestroyWindow(view.host);
    views.clear();
}
static bool enumerate_complete_monitors() {
    for (unsigned attempt=1; attempt<=earth_saver::monitor_enumeration_max_attempts; ++attempt) {
        const BOOL api_succeeded = EnumDisplayMonitors(nullptr,nullptr,add_monitor,0);
        const bool callback_failed = stopping || exit_code != 0;
        const auto decision = earth_saver::monitor_enumeration_decision(
            api_succeeded != FALSE, callback_failed, views.size(), attempt);
        if (decision == earth_saver::MonitorEnumerationDecision::Complete) return true;

        // A failed API walk may have created a partial set of empty hosts. Discard
        // every one before retrying; no partial inventory is ever rendered.
        discard_unstarted_monitor_hosts();
        if (decision == earth_saver::MonitorEnumerationDecision::Abort) {
            exit_code = 3;
            return false;
        }
        Sleep(earth_saver::monitor_enumeration_retry_delay_ms(attempt));
    }
    exit_code = 3;
    return false;
}
static bool create_job() {
    job=CreateJobObjectW(nullptr,nullptr);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
    limit.BasicLimitInformation.LimitFlags=JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (!job || !SetInformationJobObject(job,JobObjectExtendedLimitInformation,&limit,sizeof(limit))) {
        if (job) CloseHandle(job);
        job=nullptr;
        return false;
    }
    return true;
}
static bool rebuild_display_hosts() {
    if (preview || stopping) return true;
    // Give each existing renderer a bounded graceful close before the old job
    // is closed. The job remains the final guard against stranded child processes.
    for (auto& view : views) if (view.child) PostMessageW(view.child,WM_CLOSE,0,0);
    ULONGLONG deadline=GetTickCount64()+2500;
    for (auto& view : views) if (view.process) {
        DWORD remaining=GetTickCount64()<deadline ? (DWORD)(deadline-GetTickCount64()) : 0;
        WaitForSingleObject(view.process,remaining);
    }
    if (job) { CloseHandle(job); job=nullptr; }
    for (auto& view : views) {
        if (view.process) CloseHandle(view.process);
        if (view.host) {
            WTSUnRegisterSessionNotification(view.host);
            DestroyWindow(view.host);
        }
    }
    views.clear();
    if (!create_job()) { exit_code=3; stop(); return false; }
    if (!enumerate_complete_monitors()) {
        stop();
        return false;
    }
    for (auto& view : views) WTSRegisterSessionNotification(view.host,NOTIFY_FOR_THIS_SESSION);
    for (size_t i=0;i<views.size() && !stopping;i++) {
        if (earth_saver::animate_monitor(i) && !start_view(views[i],app_path())) {
            exit_code=3;
            stop();
        }
    }
    if (stopping) return false;
    SetForegroundWindow(views.front().host);
    started=GetTickCount64();
    GetCursorPos(&initial_mouse);
    return true;
}
static void tick() {
    ULONGLONG age=GetTickCount64()-started;
    if (preview) {
        if (!IsWindow(preview_parent) || !IsWindowVisible(preview_parent)) { stop(); return; }
    } else if (age > 1200) {
        POINT mouse{}; GetCursorPos(&mouse);
        if (abs(mouse.x-initial_mouse.x)>8 || abs(mouse.y-initial_mouse.y)>8) { stop(); return; }
        for (int key=1; key<255; ++key) {
            // The low bit catches short key/button presses between timer ticks.
            if (GetAsyncKeyState(key) & 0x8001) { stop(); return; }
        }
    } else {
        GetCursorPos(&initial_mouse);
        for (int key=1; key<255; ++key) GetAsyncKeyState(key);
    }
    for (auto& view : views) {
        if (!view.process) continue; // Extra monitors remain black to bound GPU/memory use.
        if (WaitForSingleObject(view.process,0) == WAIT_OBJECT_0) { stop(); return; }
        if (!view.child) {
            EnumChildWindows(view.host,find_child,(LPARAM)&view);
            if (!view.child) EnumWindows(find_child,(LPARAM)&view);
        }
        if (!view.child) { if (age>20000) stop(); continue; }
        RECT client{}; GetClientRect(view.host,&client);
        if (client.right <= 0 || client.bottom <= 0) continue;
        // Godot 4.6 --wid creates an owned WS_POPUP on Windows, not a WS_CHILD.
        // Adopt the initialized offscreen renderer explicitly and reassert after any engine style update.
        LONG_PTR style=GetWindowLongPtrW(view.child,GWL_STYLE);
        if (!(style & WS_CHILD) || GetParent(view.child) != view.host) {
            SetWindowLongPtrW(view.child,GWL_STYLE,(style & ~(WS_POPUP|WS_CAPTION|WS_THICKFRAME|WS_MINIMIZE|WS_MAXIMIZE))|WS_CHILD|WS_CLIPSIBLINGS);
            SetParent(view.child,view.host);
            if (GetParent(view.child) != view.host) { stop(); continue; }
            LONG_PTR ex=GetWindowLongPtrW(view.child,GWL_EXSTYLE);
            SetWindowLongPtrW(view.child,GWL_EXSTYLE,(ex & ~(WS_EX_APPWINDOW|WS_EX_WINDOWEDGE|WS_EX_CLIENTEDGE))|(preview ? WS_EX_NOACTIVATE : 0));
            SetWindowPos(view.child,HWND_TOP,0,0,client.right,client.bottom,SWP_FRAMECHANGED|SWP_NOACTIVATE|SWP_SHOWWINDOW);
            if (preview) EnableWindow(view.child,FALSE);
        }
        RECT child{}; GetWindowRect(view.child,&child);
        MapWindowPoints(HWND_DESKTOP,view.host,(LPPOINT)&child,2);
        if (!EqualRect(&child,&client)) MoveWindow(view.child,0,0,client.right,client.bottom,TRUE);
        view.bounds=client;
    }
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR,int) {
    // Physical pixel coordinates, including mixed-DPI desktops. Avoid a runtime dependency.
    HMODULE user=GetModuleHandleW(L"user32.dll");
    BOOL(WINAPI* dpi)(HANDLE)=nullptr;
    FARPROC dpi_address=GetProcAddress(user,"SetProcessDpiAwarenessContext");
    static_assert(sizeof(dpi)==sizeof(dpi_address),"Windows pointer size");
    std::memcpy(&dpi,&dpi_address,sizeof(dpi));
    if (dpi) dpi((HANDLE)-4); else SetProcessDPIAware();
    int count=0; LPWSTR* raw=CommandLineToArgvW(GetCommandLineW(),&count);
    if (!raw) return 2;
    std::vector<std::wstring> args;
    for (int i=1;i<count;i++) args.push_back(raw[i]);
    LocalFree(raw);
    auto options=earth_saver::parse(args);
    if (options.mode == earth_saver::Mode::Invalid) return 2;
    if (options.mode == earth_saver::Mode::Settings) return open_settings();
    if (options.mode == earth_saver::Mode::Select) return select_saver();
    if (options.mode == earth_saver::Mode::Timer) return configure_timer(options.minutes,options.secure);
    if (options.mode == earth_saver::Mode::Unregister) return unregister_saver();
    std::wstring app=app_path();
    if (app.empty() || GetFileAttributesW(app.c_str()) == INVALID_FILE_ATTRIBUTES) return 3;
    if (options.mode == earth_saver::Mode::Configure) {
        std::wstring command=L"\""+app+L"\" -- --screensaver-settings";
        STARTUPINFOW si{};si.cb=sizeof(si);PROCESS_INFORMATION pi{};
        if (!CreateProcessW(app.c_str(),&command[0],nullptr,nullptr,FALSE,0,nullptr,nullptr,&si,&pi)) return 3;
        CloseHandle(pi.hThread);CloseHandle(pi.hProcess);return 0;
    }
    preview=options.mode == earth_saver::Mode::Preview;
    preview_parent=(HWND)options.parent;
    if (preview && (!IsWindow(preview_parent) || !IsWindowVisible(preview_parent))) return 2;
    HANDLE mutex=nullptr;
    if (!preview) {
        mutex=CreateMutexW(nullptr,TRUE,L"Local\\LivingEarth3D.Screensaver");
        if (!mutex || GetLastError()==ERROR_ALREADY_EXISTS) { if(mutex)CloseHandle(mutex);return 0; }
    }
    WNDCLASSW wc{};wc.lpfnWndProc=host_proc;wc.hInstance=instance;wc.lpszClassName=host_class;
    wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
    if (!RegisterClassW(&wc)) { if(mutex)CloseHandle(mutex);return 3; }
    if (!create_job()) { if(mutex)CloseHandle(mutex);return 3; }
    HWND controller=CreateWindowExW(WS_EX_TOOLWINDOW,host_class,L"LivingEarth3D.SaverController",WS_POPUP,0,0,0,0,nullptr,nullptr,instance,nullptr);
    if (!controller) { CloseHandle(job);if(mutex)CloseHandle(mutex);return 3; }
    if (preview) { View view;view.host=preview_parent;views.push_back(view); }
    else {
        if (enumerate_complete_monitors()) {
            for (auto& view : views) WTSRegisterSessionNotification(view.host,NOTIFY_FOR_THIS_SESSION);
            SetForegroundWindow(views.front().host);
        } else {
            // Exhausted transient retries or a callback failure: remain fail-closed.
            stop();
        }
    }
    for (size_t i=0;i<views.size() && !stopping;i++) {
        if (earth_saver::animate_monitor(i) && !start_view(views[i],app)) { stopping=true;exit_code=3; }
    }
    started=GetTickCount64();GetCursorPos(&initial_mouse);
    MSG message{};
    while (!stopping && !views.empty()) {
        while (PeekMessageW(&message,nullptr,0,0,PM_REMOVE)) {
            if (message.message==WM_QUIT) { stopping=true;break; }
            TranslateMessage(&message);DispatchMessageW(&message);
        }
        if (!stopping && display_change_pending &&
            earth_saver::display_change_settled(GetTickCount64(),display_change_at)) {
            display_change_pending=false;
            rebuild_display_hosts();
        }
        if (!stopping) tick();
        MsgWaitForMultipleObjects(0,nullptr,FALSE,50,QS_ALLINPUT);
    }
    // Own only these renderers. Graceful close first; the job prevents stranded children if a renderer hangs.
    for (auto& view : views) if (view.child) PostMessageW(view.child,WM_CLOSE,0,0);
    ULONGLONG deadline=GetTickCount64()+2500;
    for (auto& view : views) if(view.process) {
        DWORD remaining=GetTickCount64()<deadline ? (DWORD)(deadline-GetTickCount64()) : 0;
        WaitForSingleObject(view.process,remaining);
    }
    CloseHandle(job);
    for (auto& view : views) {
        if(view.process)CloseHandle(view.process);
        if(!preview) { WTSUnRegisterSessionNotification(view.host);DestroyWindow(view.host); }
    }
    DestroyWindow(controller);
    if(mutex)CloseHandle(mutex);
    return exit_code;
}
