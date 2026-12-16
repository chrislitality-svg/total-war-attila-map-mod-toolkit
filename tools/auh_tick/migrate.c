/* rel109 migration from the old bat install (launcher patch v2-v3.2, group kits) to tick-to-play.
 * Detect (game process, from the Lua entry): A = our winmm.dll proxy in the game root (file contains "xiyu winmm proxy"),
 * B = our Movie packs in data\ (zz_xiyu_*.pack, auh_films.pack). Either one means the old install is still active: its packs
 * load whether ticked or not, its winmm.dll patches first. If found, start ONE helper "rundll32 <this dll>,AuhMigrate <pid>".
 * Helper: waits until the game has exited (files are no longer open), asks the player (Yes/No dialog), then runs the player's
 * own saved old uninstaller %LOCALAPPDATA%\AllUnderHeaven\卸载还原.bat (the tested v3.x path: restores movies.pack, prefs,
 * used_mods, shortcuts) in a visible console. If that is missing or leaves A/B behind, a second dialog offers the minimal
 * built-in cleanup: delete our winmm.dll and our packs in data\ (nothing else). No answers -> nothing changes; asked again next start. */
#include <windows.h>
void xlog(const char *fmt, ...);
void *memset(void *d, int c, unsigned n) { unsigned char *p = d; while (n--) *p++ = (unsigned char)c; return d; }

static int game_dir(wchar_t *out, DWORD cap) {   /* directory of the running exe, or of argument path */
    DWORD n = GetModuleFileNameW(NULL, out, cap);
    if (!n || n >= cap) return 0;
    while (n && out[n - 1] != L'\\') n--;
    out[n] = 0;
    return n;
}
static int file_has(const wchar_t *path, const char *needle) {
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    static char buf[1 << 16]; DWORD got; int nl = lstrlenA(needle), found = 0; DWORD keep = 0;
    while (!found && ReadFile(f, buf + keep, sizeof buf - keep, &got, NULL) && got) {
        DWORD len = keep + got;
        for (DWORD i = 0; i + nl <= len && !found; i++) { int k = 0; while (k < nl && buf[i + k] == needle[k]) k++; if (k == nl) found = 1; }
        keep = len >= (DWORD)nl ? nl - 1 : len;
        for (DWORD i = 0; i < keep; i++) buf[i] = buf[len - keep + i];
    }
    CloseHandle(f);
    return found;
}
/* bit 1: our winmm.dll in root; bit 2: our packs in data\ */
static int detect(const wchar_t *gdir, int *npacks) {
    wchar_t p[MAX_PATH * 2]; int r = 0; *npacks = 0;
    lstrcpyW(p, gdir); lstrcatW(p, L"winmm.dll");
    if (file_has(p, "xiyu winmm proxy")) r |= 1;
    static const wchar_t *pat[2] = { L"data\\zz_xiyu_*.pack", L"data\\auh_films.pack" };
    for (int i = 0; i < 2; i++) {
        WIN32_FIND_DATAW fd; lstrcpyW(p, gdir); lstrcatW(p, pat[i]);
        HANDLE h = FindFirstFileW(p, &fd);
        if (h != INVALID_HANDLE_VALUE) { do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) (*npacks)++; } while (FindNextFileW(h, &fd)); FindClose(h); }
    }
    if (*npacks) r |= 2;
    return r;
}

/* game side: called once from the Lua entry */
void xmig_check(HMODULE self) {
    wchar_t g[MAX_PATH]; int np;
    if (!game_dir(g, MAX_PATH)) return;
    int r = detect(g, &np);
    if (!r) { xlog("rel109 migrate: no old bat install found"); return; }
    xlog("rel109 migrate: old bat install found (%s%s%d packs in data); helper will ask after the game exits",
         (r & 1) ? "winmm.dll proxy in game root; " : "", (r & 2) ? "" : "no packs; ", np);
    wchar_t me[MAX_PATH], sys[MAX_PATH], cmd[MAX_PATH * 3];
    if (!GetModuleFileNameW(self, me, MAX_PATH) || !GetSystemDirectoryW(sys, MAX_PATH)) return;
    wsprintfW(cmd, L"\"%s\\rundll32.exe\" \"%s\",AuhMigrate %lu %s", sys, me, GetCurrentProcessId(), g);
    STARTUPINFOW si; PROCESS_INFORMATION pi; ZeroMemory(&si, sizeof si); si.cb = sizeof si;
    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); xlog("rel109 migrate: helper started"); }
    else xlog("rel109 migrate: helper could not start (%lu)", GetLastError());
}

static void __attribute__((unused)) exe_dir_of_pid(DWORD pid, wchar_t *out, DWORD cap) {
    out[0] = 0;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return;
    DWORD n = cap; if (QueryFullProcessImageNameW(h, 0, out, &n)) { while (n && out[n - 1] != L'\\') n--; out[n] = 0; } else out[0] = 0;
    CloseHandle(h);
}
static int run_wait(wchar_t *cmd) {
    STARTUPINFOW si; PROCESS_INFORMATION pi; ZeroMemory(&si, sizeof si); si.cb = sizeof si; DWORD code = 1;
    if (!CreateProcessW(NULL, cmd, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi)) return -1;
    WaitForSingleObject(pi.hProcess, INFINITE); GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess); return (int)code;
}
static int del_ours(const wchar_t *gdir, wchar_t *report, int cap) {
    wchar_t p[MAX_PATH * 2]; int fails = 0, done = 0;
    lstrcpyW(p, gdir); lstrcatW(p, L"winmm.dll");
    if (file_has(p, "xiyu winmm proxy")) { if (DeleteFileW(p)) done++; else fails++; }
    static const wchar_t *pat[2] = { L"data\\zz_xiyu_*.pack", L"data\\auh_films.pack" };
    for (int i = 0; i < 2; i++) {
        WIN32_FIND_DATAW fd; lstrcpyW(p, gdir); lstrcatW(p, pat[i]);
        HANDLE h = FindFirstFileW(p, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do { if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
             wchar_t q[MAX_PATH * 2]; lstrcpyW(q, gdir); lstrcatW(q, L"data\\"); lstrcatW(q, fd.cFileName);
             if (DeleteFileW(q)) done++; else fails++; } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    wsprintfW(report, L"%d", done); (void)cap;
    xlog("rel109 migrate: built-in cleanup deleted %d files, %d failed", done, fails);
    return fails;
}

static const wchar_t T_TITLE[] = L"天下大同 · All Under Heaven";
/* rundll32 calls the W form first when it exists: arguments "<pid> <game dir ending in \\>" (Unicode, any path) */
__declspec(dllexport) void CALLBACK AuhMigrateW(HWND hw, HINSTANCE hi, LPWSTR arg, int show) {
    (void)hw; (void)hi; (void)show;
    HANDLE mx = CreateMutexW(NULL, TRUE, L"Local\\AuhMigrateHelper");
    if (!mx || GetLastError() == ERROR_ALREADY_EXISTS) return;   /* one helper at a time */
    DWORD pid = 0; const wchar_t *c = arg;
    while (c && *c >= L'0' && *c <= L'9') pid = pid * 10 + (*c++ - L'0');
    while (c && *c == L' ') c++;
    wchar_t g[MAX_PATH]; g[0] = 0;
    if (c && *c && lstrlenW(c) < MAX_PATH - 1) lstrcpyW(g, c);
    if (!g[0]) return;
    HANDLE ph = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : NULL;
    if (ph) { WaitForSingleObject(ph, INFINITE); CloseHandle(ph); }   /* already gone: go on */
    Sleep(3000);
    int np, r = detect(g, &np);
    if (!r) return;
    wchar_t msg[1024];
    wsprintfW(msg, L"检测到旧版（启动补丁 .bat 版）天下大同仍装在游戏目录里（%s%d 个旧包）。\n"
                   L"新版只需要在官方启动器里勾选，旧文件会和新版冲突。\n\n"
                   L"点「是」：清理旧版（运行你电脑上保存的旧版「卸载还原」，原版文件会放回）。\n"
                   L"点「否」：这次不动，下次启动再问。\n\n"
                   L"An older .bat install of All Under Heaven is still in the game folder. Yes = remove it (runs your saved old uninstaller). No = ask next time.",
              (r & 1) ? L"winmm.dll、" : L"", np);
    if (MessageBoxW(NULL, msg, T_TITLE, MB_YESNO | MB_ICONINFORMATION | MB_TOPMOST | MB_SETFOREGROUND) != IDYES) { xlog("rel109 migrate: player said not now"); return; }
    wchar_t la[MAX_PATH], bat[MAX_PATH * 2], cmd[MAX_PATH * 3];
    int ran = 0;
    if (GetEnvironmentVariableW(L"LOCALAPPDATA", la, MAX_PATH)) {
        wsprintfW(bat, L"%s\\AllUnderHeaven\\卸载还原.bat", la);
        if (GetFileAttributesW(bat) != INVALID_FILE_ATTRIBUTES) {
            wchar_t sys[MAX_PATH]; GetSystemDirectoryW(sys, MAX_PATH);
            wsprintfW(cmd, L"\"%s\\cmd.exe\" /c \"\"%s\"\"", sys, bat);
            int code = run_wait(cmd); ran = 1;
            xlog("rel109 migrate: old uninstaller exit code %d", code);
        }
    }
    r = detect(g, &np);
    if (!r) { MessageBoxW(NULL, L"旧版已清理。以后在官方启动器里勾选天下大同即可开始游戏。\n\nOld install removed. From now on just tick the mod in the official launcher.", T_TITLE, MB_OK | MB_ICONINFORMATION | MB_TOPMOST); return; }
    wsprintfW(msg, L"%s游戏目录里还剩旧版文件（%s%d 个包）。\n点「是」：直接删除这些旧文件（只删我们的 winmm.dll 和 data 里的 zz_xiyu_*.pack、auh_films.pack，原版文件不动；片头如是旧版影片，可在 Steam 验证游戏文件完整性恢复）。\n点「否」：不删。\n\nOld files are still there. Yes = delete only our winmm.dll and our packs in data.",
              ran ? L"旧版卸载程序已运行，但" : L"找不到你电脑上保存的旧版卸载程序，", (r & 1) ? L"winmm.dll、" : L"", np);
    if (MessageBoxW(NULL, msg, T_TITLE, MB_YESNO | MB_ICONWARNING | MB_TOPMOST | MB_SETFOREGROUND) != IDYES) { xlog("rel109 migrate: player declined built-in cleanup"); return; }
    wchar_t rep[32]; int fails = del_ours(g, rep, 32);
    if (fails) MessageBoxW(NULL, L"有些旧文件删不掉（可能被其他程序占用）。请关闭游戏和启动器后再开一次游戏，会再次提示。", T_TITLE, MB_OK | MB_ICONWARNING | MB_TOPMOST);
    else MessageBoxW(NULL, L"旧版文件已删除。以后在官方启动器里勾选天下大同即可开始游戏。\n\nOld files deleted. Just tick the mod in the official launcher from now on.", T_TITLE, MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
}
