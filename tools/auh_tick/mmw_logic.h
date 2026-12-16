/* mmw_logic: minimap mouse-wheel routing, platform-independent part (no Windows headers, no C runtime).
 * Unit-tested on the host by tests/test_mmwheel.c (tests/run_tests.sh); the Windows glue is mmwheel.c.
 *
 * Channel (both files are plain ASCII, one line):
 *   rect  (written by campaign Lua, read here):  "MMR1 on|off <root_w> <root_h> <x> <y> <w> <h> <seq> END"
 *         root_w/root_h = UI root size, x/y/w/h = radar_clipper rect, all in UI units.
 *   wheel (written here, read by campaign Lua):  "MMW1 <pid> <since> <total> END"
 *         total = signed number of whole wheel notches over the disc since this process started (up = +);
 *         since = the total when this file was (re)created. Lua empties the file when its campaign script starts and the DLL
 *         recreates it at once (a "hello"), so Lua applies total - since on first sight and total - previous after that.
 * Fail safe: anything missing, stale, malformed or out of range -> MMW_PASS (vanilla behaviour). */
#ifndef MMW_LOGIC_H
#define MMW_LOGIC_H

enum { MMW_PASS = 0, MMW_EAT = 1 };
enum { MMW_WHEEL_DELTA = 120 };
/* a rect file older than this (100 ns units) is stale: Lua rewrites it about once a second while the campaign HUD runs
 * (Mac background run 12-13: Lua's 0.1 s callback really ticks every ~0.18 s, so a tick-counted beat came every ~1.8 s) */
#define MMW_FRESH_100NS 40000000ULL
/* tolerate a rect file up to 2 s "in the future" (clock adjustments) */
#define MMW_SKEW_100NS 20000000ULL
/* hit area: ellipse inscribed in the clipper rect, shrunk to this percentage (keeps the gilded rim vanilla) */
#define MMW_HIT_PERCENT 94
/* key-state bits of WM_MOUSEWHEEL's wParam that make us pass (MK_LBUTTON|MK_RBUTTON|MK_SHIFT|MK_CONTROL|MK_MBUTTON) */
#define MMW_PASS_KEYS 0x001Fu

typedef struct {
    int valid;          /* parsed and sane */
    int on;             /* Lua says the disc is visible and nothing covers it */
    int root_w, root_h; /* UI root size */
    int x, y, w, h;     /* radar_clipper in UI units */
    unsigned seq;
} mmw_rect;

typedef struct {
    int acc;            /* partial notch (high-resolution wheels send < 120) */
    int total;          /* whole notches since start, up = + */
    unsigned writes;
} mmw_wheel;

int mmw_parse_rect(const char *buf, int len, mmw_rect *r);           /* 1 = valid (r->valid set), 0 = not */
int mmw_fresh(unsigned long long now, unsigned long long mtime);     /* FILETIME-style 100 ns ticks */
int mmw_hit(const mmw_rect *r, int px, int py, int cw, int ch);      /* client point inside the disc? */
int mmw_decide(const mmw_rect *r, int fresh, unsigned keys, int px, int py, int cw, int ch);
int mmw_wheel_add(mmw_wheel *w, int delta);                          /* returns whole notches emitted (signed) */
int mmw_format_wheel(char *buf, int cap, unsigned pid, int since, int total);   /* returns length, 0 if cap too small */

#endif
