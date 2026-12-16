/* rel109 contingency: the official launcher lists every Mod pack as its own row. If the player ticked only some of our packs
 * (e.g. just the core pack), the DLL - called from the core pack's frontend Lua - finds which Mod-type packs of our Workshop
 * item (the folder this DLL sits in, plus its packs\ subfolder) have no `mod "<name>";` line in the game's used_mods.txt,
 * appends the missing add_working_directory / mod lines to used_mods.txt, and restarts the game once through a helper
 * (rundll32 <dll>,AuhRelaunchW <pid> <exe path>), which waits for this process to end and starts "<exe> used_mods.txt;" with
 * AUH_RELAUNCHED=1 so it can never loop. Nothing is installed: the launcher rewrites used_mods.txt at its next start, so
 * unticking still gives vanilla. Returns 1 if a restart was started (the caller must not patch; the process is ending). */
#include <windows.h>
void xlog(const char *fmt, ...);
void *memcpy(void *d, const void *s, unsigned n) { unsigned char *a = d; const unsigned char *b = s; while (n--) *a++ = *b++; return d; }

static int pack_type(const wchar_t *path) {
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL);
    if (f == INVALID_HANDLE_VALUE) return -1;
    unsigned char h[8]; DWORD got = 0; int t = -1;
    if (ReadFile(f, h, 8, &got, NULL) && got == 8 && h[0] == 'P' && h[1] == 'F' && h[2] == 'H') t = h[4] & 15;
    CloseHandle(f); return t;
}
static int ci_find(const char *hay, int hl, const char *needle) {   /* ASCII case-insensitive substring */
    int nl = lstrlenA(needle);
    for (int i = 0; i + nl <= hl; i++) { int k = 0;
        while (k < nl) { char a = hay[i + k], b = needle[k]; if (a >= 'A' && a <= 'Z') a += 32; if (b >= 'A' && b <= 'Z') b += 32; if (a != b) break; k++; }
        if (k == nl) return 1; }
    return 0;
}
static char g_um[65536]; static int g_uml;
static char g_add[16384]; static int g_addl;
static void add_line(const char *s) { int n = lstrlenA(s); if (g_addl + n + 2 < (int)sizeof g_add) { CopyMemory(g_add + g_addl, s, n); g_addl += n; g_add[g_addl++] = '\r'; g_add[g_addl++] = '\n'; } }
static int scan_dir(const wchar_t *dir, int *missing, int *ours) {   /* adds mod lines for missing type-3 packs in dir */
    wchar_t pat[MAX_PATH * 2]; WIN32_FIND_DATAW fd; int any = 0;
    wsprintfW(pat, L"%s\\*.pack", dir);
    HANDLE h = FindFirstFileW(pat, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        wchar_t full[MAX_PATH * 2]; wsprintfW(full, L"%s\\%s", dir, fd.cFileName);
        if (pack_type(full) != 3) continue;
        (*ours)++; any = 1;
        char name[MAX_PATH * 3], line[MAX_PATH * 3 + 16];
        WideCharToMultiByte(CP_UTF8, 0, fd.cFileName, -1, name, sizeof name, NULL, NULL);
        wsprintfA(line, "mod \"%s\";", name);
        if (!ci_find(g_um, g_uml, line)) { add_line(line); (*missing)++; }
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    return any;
}
int xrl_check(HMODULE self) {
    wchar_t env[4];
    if (GetEnvironmentVariableW(L"AUH_RELAUNCHED", env, 4)) { xlog("rel109 relaunch: this is the restarted game, no further restart"); return 0; }
    wchar_t item[MAX_PATH], exe[MAX_PATH], gdir[MAX_PATH], um[MAX_PATH + 16];
    DWORD n = GetModuleFileNameW(self, item, MAX_PATH); if (!n) return 0;
    while (n && item[n - 1] != L'\\') n--; if (!n) return 0; item[n - 1] = 0;
    n = GetModuleFileNameW(NULL, exe, MAX_PATH); if (!n) return 0;
    lstrcpyW(gdir, exe); while (n && gdir[n - 1] != L'\\') n--; gdir[n] = 0;
    wsprintfW(um, L"%sused_mods.txt", gdir);
    g_uml = 0; g_addl = 0;
    HANDLE f = CreateFileW(um, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (f != INVALID_HANDLE_VALUE) { DWORD got = 0; ReadFile(f, g_um, sizeof g_um - 1, &got, NULL); g_uml = got; CloseHandle(f); }
    int missing = 0, ours = 0;
    char item8[MAX_PATH * 3], line[MAX_PATH * 3 + 40];
    WideCharToMultiByte(CP_UTF8, 0, item, -1, item8, sizeof item8, NULL, NULL);
    for (char *p = item8; *p; p++) if (*p == '\\') *p = '/';
    wsprintfA(line, "add_working_directory \"%s\";", item8);
    int have_dir = ci_find(g_um, g_uml, line);
    if (!have_dir) add_line(line);
    int dir_line_end = g_addl;
    scan_dir(item, &missing, &ours);
    wchar_t sub[MAX_PATH + 8]; wsprintfW(sub, L"%s\\packs", item);
    if (GetFileAttributesW(sub) != INVALID_FILE_ATTRIBUTES) {
        wsprintfA(line, "add_working_directory \"%s/packs\";", item8);
        int have_sub = ci_find(g_um, g_uml, line);
        char tmp[16384]; int tl = g_addl - dir_line_end; CopyMemory(tmp, g_add + dir_line_end, tl); g_addl = dir_line_end;
        if (!have_sub) add_line(line);
        CopyMemory(g_add + g_addl, tmp, tl); g_addl += tl;
        scan_dir(sub, &missing, &ours);
    }
    if (!missing) { xlog("rel109 relaunch: all %d of our Mod packs are in used_mods.txt, no restart", ours); return 0; }
    xlog("rel109 relaunch: %d of our %d Mod packs are not ticked; adding them to used_mods.txt and restarting once", missing, ours);
    /* new used_mods.txt = old content + newline + our lines, written via a temp file */
    wchar_t tmpw[MAX_PATH + 24]; wsprintfW(tmpw, L"%sused_mods.auh_tmp", gdir);
    HANDLE o = CreateFileW(tmpw, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (o == INVALID_HANDLE_VALUE) { xlog("rel109 relaunch: cannot write used_mods (%lu), no restart", GetLastError()); return 0; }
    DWORD w; int ok = 1;
    if (g_uml) { ok &= WriteFile(o, g_um, g_uml, &w, NULL); if (g_um[g_uml - 1] != '\n') ok &= WriteFile(o, "\r\n", 2, &w, NULL); }
    ok &= WriteFile(o, g_add, g_addl, &w, NULL);
    CloseHandle(o);
    if (!ok || !MoveFileExW(tmpw, um, MOVEFILE_REPLACE_EXISTING)) { DeleteFileW(tmpw); xlog("rel109 relaunch: used_mods replace failed (%lu), no restart", GetLastError()); return 0; }
    wchar_t me[MAX_PATH], sys[MAX_PATH], cmd[MAX_PATH * 3];
    if (!GetModuleFileNameW(self, me, MAX_PATH) || !GetSystemDirectoryW(sys, MAX_PATH)) return 0;
    wsprintfW(cmd, L"\"%s\\rundll32.exe\" \"%s\",AuhRelaunch %lu %s", sys, me, GetCurrentProcessId(), exe);
    STARTUPINFOW si; PROCESS_INFORMATION pi; ZeroMemory(&si, sizeof si); si.cb = sizeof si;
    if (!CreateProcessW(NULL, cmd, NULL, NULL, FALSE, DETACHED_PROCESS, NULL, NULL, &si, &pi)) { xlog("rel109 relaunch: helper failed (%lu), no restart", GetLastError()); return 0; }
    CloseHandle(pi.hThread); CloseHandle(pi.hProcess);
    xlog("rel109 relaunch: helper started; ending this game process");
    TerminateProcess(GetCurrentProcess(), 0);
    return 1;
}
__declspec(dllexport) void CALLBACK AuhRelaunchW(HWND hw, HINSTANCE hi, LPWSTR arg, int show) {
    (void)hw; (void)hi; (void)show;
    DWORD pid = 0; const wchar_t *c = arg;
    while (c && *c >= L'0' && *c <= L'9') pid = pid * 10 + (*c++ - L'0');
    while (c && *c == L' ') c++;
    if (!c || !*c) return;
    wchar_t exe[MAX_PATH], dir[MAX_PATH], cmd[MAX_PATH + 32];
    lstrcpynW(exe, c, MAX_PATH); lstrcpyW(dir, exe);
    int n = lstrlenW(dir); while (n && dir[n - 1] != L'\\') n--; dir[n] = 0;
    HANDLE ph = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : NULL;
    if (ph) { WaitForSingleObject(ph, 60000); CloseHandle(ph); }
    Sleep(1500);
    SetEnvironmentVariableW(L"AUH_RELAUNCHED", L"1");
    wsprintfW(cmd, L"\"%s\" used_mods.txt;", exe);
    STARTUPINFOW si; PROCESS_INFORMATION pi; ZeroMemory(&si, sizeof si); si.cb = sizeof si;
    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, 0, NULL, dir, &si, &pi)) { CloseHandle(pi.hThread); CloseHandle(pi.hProcess); }
}
