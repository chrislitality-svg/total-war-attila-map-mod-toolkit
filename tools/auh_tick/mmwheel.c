/* mmwheel.c (launcher patch v3.2, 12-13): mouse-wheel zoom for the campaign minimap.
 *
 * Why a DLL: the minimap disc is not interactive, so the UI and Lua never see the wheel over it, and making it interactive makes the
 * 10x radar map (bigger than the screen) swallow the main map's wheel (ui108 report). The engine reads the wheel from window messages:
 * its window procedure (empire.retail.dll 0x100d6236 -> 0x100f1820) adds WM_MOUSEWHEEL's delta to a global (0x100f1956).
 *
 * What it does: after the map patch has been applied, a background thread finds the game's top-level window and subclasses it
 * (SetWindowLongW GWL_WNDPROC; the previous procedure is kept in a window property and every message is passed on to it).
 * The new procedure looks only at WM_MOUSEWHEEL. It eats one only when ALL of these hold, else the message goes on unchanged:
 *   - campaign Lua has written the radar rect file within the last 4 s with state "on" (no battle, frontend or covering panel);
 *   - no mouse button, Shift or Ctrl is held;
 *   - the cursor is inside the ellipse inscribed in the radar_clipper rect (UI units scaled to the client size);
 *   - the wheel file could be written (or the notch is still partial).
 * Eaten notches are counted and written to the wheel file next to the rect file; campaign Lua polls it and steps the zoom level.
 * Files: %LOCALAPPDATA%\xiyu\xiyu_mmw_rect.txt or, if Lua could not write there, xiyu_mmw_rect.txt in the current directory
 * (the game root, where Lua's relative paths go); the fresher one wins, the wheel file is written in the same folder.
 * No input is logged: the log has counts only, never positions or keys. XIYU_MMWHEEL=0 turns the feature off.
 * Threads: the rect cache and the wheel state are touched only by the window's thread (inside the procedure); the finder thread
 * only installs the subclass. No message is sent or pumped inside the procedure, so it cannot re-enter itself. */
#include <windows.h>
#include "mmw_logic.h"

void xlog(const char *fmt, ...);

static const wchar_t PROP_PREV[] = L"xiyu_mmw_prev";
static const wchar_t PROP_DONE[] = L"xiyu_mmw_done";   /* set once per window: we never subclass the same window twice */
static const wchar_t RECT_NAME[] = L"xiyu_mmw_rect.txt";
static const wchar_t WHEEL_NAME[] = L"xiyu_mmw_wheel.txt";

/* window-thread state */
static mmw_rect g_rect;
static int g_dir = -1;                   /* 0 = LOCALAPPDATA\xiyu, 1 = current directory, -1 = none */
static FILETIME g_rect_mtime;
static int g_rect_fresh;
static DWORD g_last_poll;
static int g_since[2];                   /* total when the wheel file in that folder was last (re)created */
static LONG g_hellos;
static mmw_wheel g_wheel;
static LONG g_eaten, g_passed_stale, g_write_fail;
static wchar_t g_local_dir[MAX_PATH];    /* LOCALAPPDATA\xiyu\ (with trailing backslash), empty if unknown */

/* finder-thread state */
static volatile LONG g_installs;
static HMODULE g_engine;

static unsigned long long ft64(FILETIME f) { return ((unsigned long long)f.dwHighDateTime << 32) | f.dwLowDateTime; }

static int path_of(int dir, const wchar_t *name, wchar_t *out) {
    int n = 0;
    if (dir == 0) {
        if (!g_local_dir[0]) return 0;
        while (g_local_dir[n]) { out[n] = g_local_dir[n]; n++; }
    }
    for (int k = 0; name[k]; k++) { if (n >= MAX_PATH - 1) return 0; out[n++] = name[k]; }
    out[n] = 0;
    return 1;
}

static int stat_rect(int dir, FILETIME *mtime) {
    wchar_t p[MAX_PATH]; WIN32_FILE_ATTRIBUTE_DATA a;
    if (!path_of(dir, RECT_NAME, p) || !GetFileAttributesExW(p, GetFileExInfoStandard, &a)) return 0;
    if (a.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) return 0;
    if (a.nFileSizeHigh || a.nFileSizeLow > 255) return 0;
    *mtime = a.ftLastWriteTime;
    return 1;
}

static int read_rect(int dir, mmw_rect *r) {
    wchar_t p[MAX_PATH]; char buf[256]; DWORD got = 0;
    if (!path_of(dir, RECT_NAME, p)) return 0;
    HANDLE f = CreateFileW(p, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    BOOL ok = ReadFile(f, buf, sizeof buf, &got, NULL);
    CloseHandle(f);
    return ok && got < sizeof buf && mmw_parse_rect(buf, (int)got, r);
}

static int write_wheel(int dir, int total) {
    wchar_t p[MAX_PATH]; char buf[64]; DWORD put = 0;
    int n = mmw_format_wheel(buf, sizeof buf, (unsigned)GetCurrentProcessId(), g_since[dir], total);
    if (!n || !path_of(dir, WHEEL_NAME, p)) return 0;
    HANDLE f = CreateFileW(p, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, CREATE_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    BOOL ok = WriteFile(f, buf, (DWORD)n, &put, NULL) && put == (DWORD)n;
    CloseHandle(f);
    return ok;
}

/* refresh the rect cache: pick the fresher of the two folders, re-read only when its time stamp changed */
static void poll_rect(void) {
    FILETIME now_ft, m[2]; int have[2], best = -1;
    GetSystemTimeAsFileTime(&now_ft);
    unsigned long long now = ft64(now_ft);
    for (int d = 0; d < 2; d++) {
        have[d] = stat_rect(d, &m[d]) && mmw_fresh(now, ft64(m[d]));
        if (have[d] && (best < 0 || ft64(m[d]) > ft64(m[best]))) best = d;
    }
    if (best < 0) { g_rect_fresh = 0; return; }
    if (best != g_dir || ft64(m[best]) != ft64(g_rect_mtime) || !g_rect.valid) {
        mmw_rect r;
        if (!read_rect(best, &r)) { g_rect_fresh = 0; return; }   /* half-written or malformed: pass until the next write */
        g_rect = r; g_dir = best; g_rect_mtime = m[best];
    }
    g_rect_fresh = 1;
    /* hello: Lua empties (or deletes) the wheel file when its campaign script starts; recreating it tells Lua the DLL is there (it then shows
     * the wheel tooltip) and gives it the baseline ("since"), so no notch is lost or replayed across loads */
    wchar_t wp[MAX_PATH]; WIN32_FILE_ATTRIBUTE_DATA wa;
    if (path_of(best, WHEEL_NAME, wp) &&
        (!GetFileAttributesExW(wp, GetFileExInfoStandard, &wa) || (!wa.nFileSizeHigh && !wa.nFileSizeLow))) {
        g_since[best] = g_wheel.total;
        int ok = write_wheel(best, g_wheel.total);
        LONG n = ++g_hellos;
        if (n <= 5 || n == 100) xlog("minimap wheel: campaign rect in %s (%dx%d UI, disc %dx%d), hello %s (%ld)",
             best ? "game folder" : "LOCALAPPDATA\\xiyu", g_rect.root_w, g_rect.root_h, g_rect.w, g_rect.h, ok ? "written" : "FAILED", n);
    }
}

/* returns 1 if the message was eaten */
static int on_wheel(HWND h, WPARAM wp, LPARAM lp) {
    POINT pt; RECT cr;
    poll_rect();
    g_last_poll = GetTickCount();
    if (!g_rect_fresh || !g_rect.valid || !g_rect.on) {
        if (g_rect.valid && !g_rect_fresh) { LONG n = ++g_passed_stale; if (n == 1 || n == 100) xlog("minimap wheel: rect stale, wheel passed to the game (%ld)", n); }
        return 0;
    }
    pt.x = (short)LOWORD(lp); pt.y = (short)HIWORD(lp);
    if (!ScreenToClient(h, &pt) || !GetClientRect(h, &cr)) return 0;
    if (mmw_decide(&g_rect, g_rect_fresh, (unsigned)LOWORD(wp), pt.x, pt.y, cr.right - cr.left, cr.bottom - cr.top) != MMW_EAT) return 0;
    mmw_wheel saved = g_wheel;
    int steps = mmw_wheel_add(&g_wheel, (short)HIWORD(wp));
    if (steps && !write_wheel(g_dir, g_wheel.total)) {
        g_wheel = saved;             /* could not tell Lua: give the wheel back to the game */
        LONG n = ++g_write_fail; if (n <= 3 || n == 100) xlog("minimap wheel: cannot write the wheel file (%lu), wheel passed (%ld)", GetLastError(), n);
        return 0;
    }
    LONG n = ++g_eaten;
    if (n <= 5 || n == 100 || n == 1000 || n == 10000) xlog("minimap wheel: wheel over the minimap #%ld, %d notch(es), total %d", n, steps, g_wheel.total);
    return 1;
}

static LRESULT CALLBACK mmw_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    WNDPROC prev = (WNDPROC)GetPropW(h, PROP_PREV);
    if (msg == WM_MOUSEWHEEL && prev && on_wheel(h, wp, lp)) return 0;
    if (prev && msg == WM_MOUSEMOVE) {            /* about once a second: notice the rect early so the hello reaches Lua */
        DWORD t = GetTickCount();
        if (t - g_last_poll >= 1000) { g_last_poll = t; poll_rect(); }
    }
    if (msg == WM_NCDESTROY) {                    /* the window is going away: pass on, then drop our properties */
        LRESULT r = prev ? CallWindowProcW(prev, h, msg, wp, lp) : DefWindowProcW(h, msg, wp, lp);
        RemovePropW(h, PROP_PREV);
        RemovePropW(h, PROP_DONE);
        return r;
    }
    return prev ? CallWindowProcW(prev, h, msg, wp, lp) : DefWindowProcW(h, msg, wp, lp);
}

typedef struct { HWND best; LONG area; } find_ctx;

static BOOL CALLBACK find_cb(HWND h, LPARAM lp) {
    find_ctx *c = (find_ctx *)lp; DWORD pid = 0; RECT r;
    GetWindowThreadProcessId(h, &pid);
    if (pid != GetCurrentProcessId() || !IsWindowVisible(h) || GetWindow(h, GW_OWNER)) return TRUE;
    if ((GetWindowLongW(h, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) || !GetClientRect(h, &r)) return TRUE;
    LONG area = (r.right - r.left) * (r.bottom - r.top);
    if (area >= 320 * 200 && area > c->area) { c->best = h; c->area = area; }
    return TRUE;
}

static int in_engine(void *p) {
    unsigned char *b = (unsigned char *)g_engine;
    IMAGE_NT_HEADERS32 *nt = (IMAGE_NT_HEADERS32 *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew);
    return (unsigned char *)p >= b && (unsigned char *)p < b + nt->OptionalHeader.SizeOfImage;
}

static void install(HWND h) {
    /* Once per window. If another subclass is later put on top of ours it chains to us, and a second install would make
     * our saved "previous" point back at that subclass: an endless loop. If the game ever replaces the procedure outright,
     * the wheel simply stays vanilla for that window. */
    if (GetPropW(h, PROP_DONE)) return;
    WNDPROC cur = (WNDPROC)GetWindowLongW(h, GWL_WNDPROC);
    if (cur == mmw_proc || !cur) return;
    if (InterlockedIncrement(&g_installs) > 20) {
        if (g_installs == 21) xlog("minimap wheel: 20 game windows seen, giving up (wheel stays vanilla)");
        return;
    }
    wchar_t cls[64]; char cls8[64]; int k;
    if (!GetClassNameW(h, cls, 64)) cls[0] = 0;
    for (k = 0; cls[k] && k < 63; k++) cls8[k] = cls[k] < 128 ? (char)cls[k] : '?';
    cls8[k] = 0;
    if (!SetPropW(h, PROP_PREV, (HANDLE)cur)) { xlog("minimap wheel: SetProp failed (%lu), not installed", GetLastError()); return; }
    WNDPROC got = (WNDPROC)SetWindowLongW(h, GWL_WNDPROC, (LONG)mmw_proc);
    if (!got) { RemovePropW(h, PROP_PREV); xlog("minimap wheel: SetWindowLong failed (%lu), not installed", GetLastError()); return; }
    if (got != cur) SetPropW(h, PROP_PREV, (HANDLE)got);   /* the game changed it between our two calls */
    SetPropW(h, PROP_DONE, (HANDLE)1);
    xlog("minimap wheel: installed on window class \"%s\" (previous procedure %s, install %ld)", cls8,
         in_engine((void *)got) ? "in empire.retail.dll" : "outside empire.retail.dll", g_installs);
}

static DWORD WINAPI finder(LPVOID arg) {
    (void)arg;
    for (;;) {
        find_ctx c = { NULL, 0 };
        EnumWindows(find_cb, (LPARAM)&c);
        if (c.best) install(c.best);
        if (g_installs > 20) return 0;
        Sleep(c.best ? 2000 : 500);
    }
}

void xmmw_start(HMODULE engine) {
    wchar_t sw[8];
    if (GetEnvironmentVariableW(L"XIYU_MMWHEEL", sw, 8) == 1 && sw[0] == L'0') { xlog("minimap wheel: off (XIYU_MMWHEEL=0)"); return; }
    g_engine = engine;
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", g_local_dir, MAX_PATH);
    if (!n || n > MAX_PATH - 32) g_local_dir[0] = 0;
    else {
        static const wchar_t sub[] = L"\\xiyu\\";
        for (int k = 0; sub[k]; k++) g_local_dir[n + k] = sub[k];
        g_local_dir[n + 6] = 0;
    }
    HANDLE t = CreateThread(NULL, 0, finder, NULL, 0, NULL);
    if (t) { CloseHandle(t); xlog("minimap wheel: waiting for the game window"); }
    else xlog("minimap wheel: thread failed (%lu), off", GetLastError());
}
