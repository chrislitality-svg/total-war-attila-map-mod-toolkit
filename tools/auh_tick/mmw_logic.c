/* mmw_logic.c: see mmw_logic.h. Pure functions, no globals, no C runtime, no division by values that can be 0. */
#include "mmw_logic.h"

static int skip_space(const char *b, int n, int i) { while (i < n && b[i] == ' ') i++; return i; }

/* reads an optionally negative decimal integer of at most 7 digits; returns new index or -1 */
static int read_int(const char *b, int n, int i, int *out) {
    int neg = 0, v = 0, digits = 0;
    i = skip_space(b, n, i);
    if (i < n && b[i] == '-') { neg = 1; i++; }
    while (i < n && b[i] >= '0' && b[i] <= '9') {
        if (++digits > 7) return -1;
        v = v * 10 + (b[i] - '0');
        i++;
    }
    if (!digits) return -1;
    if (i < n && b[i] != ' ') return -1;
    *out = neg ? -v : v;
    return i;
}

static int read_word(const char *b, int n, int i, const char *w) {
    i = skip_space(b, n, i);
    int k = 0;
    while (w[k]) { if (i >= n || b[i] != w[k]) return -1; i++; k++; }
    if (i < n && b[i] != ' ' && b[i] != '\r' && b[i] != '\n') return -1;
    return i;
}

int mmw_parse_rect(const char *buf, int len, mmw_rect *r) {
    mmw_rect t;
    int i, seq, *f[6] = { &t.root_w, &t.root_h, &t.x, &t.y, &t.w, &t.h };
    r->valid = 0; r->on = 0;
    if (!buf || len < 10 || len > 255) return 0;
    if ((i = read_word(buf, len, 0, "MMR1")) < 0) return 0;
    int j = read_word(buf, len, i, "on");
    if (j >= 0) t.on = 1;
    else if ((j = read_word(buf, len, i, "off")) >= 0) t.on = 0;
    else return 0;
    i = j;
    for (int k = 0; k < 6; k++) if ((i = read_int(buf, len, i, f[k])) < 0) return 0;
    if ((i = read_int(buf, len, i, &seq)) < 0 || seq < 0) return 0;
    if ((i = read_word(buf, len, i, "END")) < 0) return 0;
    while (i < len && (buf[i] == '\r' || buf[i] == '\n' || buf[i] == ' ')) i++;
    if (i != len) return 0;
    /* sanity: a plausible UI root and a disc that is small, square-ish and inside it */
    if (t.root_w < 320 || t.root_h < 200 || t.root_w > 16384 || t.root_h > 16384) return 0;
    if (t.w < 16 || t.h < 16 || 2 * t.w > t.root_w || 2 * t.h > t.root_h) return 0;
    if (2 * t.w < t.h || 2 * t.h < t.w) return 0;
    if (t.x < 0 || t.y < 0 || t.x + t.w > t.root_w + 2 || t.y + t.h > t.root_h + 2) return 0;
    t.seq = (unsigned)seq;
    t.valid = 1;
    *r = t;
    return 1;
}

int mmw_fresh(unsigned long long now, unsigned long long mtime) {
    if (!now || !mtime) return 0;
    if (mtime > now) return mtime - now <= MMW_SKEW_100NS;
    return now - mtime <= MMW_FRESH_100NS;
}

int mmw_hit(const mmw_rect *r, int px, int py, int cw, int ch) {
    if (!r || !r->valid || cw <= 0 || ch <= 0) return 0;
    /* client -> UI units */
    double ux = ((double)px + 0.5) * r->root_w / cw;
    double uy = ((double)py + 0.5) * r->root_h / ch;
    double a = r->w * 0.5 * MMW_HIT_PERCENT / 100.0;
    double b = r->h * 0.5 * MMW_HIT_PERCENT / 100.0;
    double dx = (ux - (r->x + r->w * 0.5)) / a;
    double dy = (uy - (r->y + r->h * 0.5)) / b;
    return dx * dx + dy * dy <= 1.0;
}

int mmw_decide(const mmw_rect *r, int fresh, unsigned keys, int px, int py, int cw, int ch) {
    if (!r || !r->valid || !r->on || !fresh) return MMW_PASS;
    if (keys & MMW_PASS_KEYS) return MMW_PASS;
    if (px < 0 || py < 0 || px >= cw || py >= ch) return MMW_PASS;
    return mmw_hit(r, px, py, cw, ch) ? MMW_EAT : MMW_PASS;
}

int mmw_wheel_add(mmw_wheel *w, int delta) {
    int steps = 0;
    if (delta > 32767) delta = 32767;
    if (delta < -32768) delta = -32768;
    if ((delta > 0 && w->acc < 0) || (delta < 0 && w->acc > 0)) w->acc = 0;   /* direction change drops the partial notch */
    w->acc += delta;
    while (w->acc >= MMW_WHEEL_DELTA) { w->acc -= MMW_WHEEL_DELTA; steps++; }
    while (w->acc <= -MMW_WHEEL_DELTA) { w->acc += MMW_WHEEL_DELTA; steps--; }
    if (steps > 8) steps = 8;            /* the zoom has 4 levels; a flick never needs more */
    if (steps < -8) steps = -8;
    if (w->total > 1000000 || w->total < -1000000) w->total = 0;   /* never reached in practice; keeps the text short */
    w->total += steps;
    return steps;
}

static int put_uint(char *b, int cap, int i, unsigned v) {
    char t[12]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v && n < 11);
    if (i + n >= cap) return -1;
    while (n) b[i++] = t[--n];
    return i;
}

static int put_int(char *b, int cap, int i, int v) {
    if (v < 0) { if (i + 1 >= cap) return -1; b[i++] = '-'; v = -v; }
    return put_uint(b, cap, i, (unsigned)v);
}

int mmw_format_wheel(char *buf, int cap, unsigned pid, int since, int total) {
    static const char head[] = "MMW1 ", tail[] = " END\r\n";
    int i = 0;
    if (cap < 48) return 0;
    for (int k = 0; head[k]; k++) buf[i++] = head[k];
    if ((i = put_uint(buf, cap, i, pid)) < 0) return 0;
    buf[i++] = ' ';
    if ((i = put_int(buf, cap, i, since)) < 0) return 0;
    buf[i++] = ' ';
    if ((i = put_int(buf, cap, i, total)) < 0) return 0;
    for (int k = 0; tail[k]; k++) { if (i >= cap) return 0; buf[i++] = tail[k]; }
    return i;
}
