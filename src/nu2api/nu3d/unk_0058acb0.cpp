// nu2api/nu3d/unk_0058acb0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nutrig_unk.h"

int NuStrCpy(char *dst, const char *src);

int NuStrLen(const char *s);

// FUNCTION: LEGOINDY 0x0058acb0
static __declspec(noinline) char *Unk_0058acb0(char **pos, const char *s) {
    int len = NuStrLen(s);
    char *dst = *pos;
    *pos = dst + len + 1;
    NuStrCpy(dst, s);
    return dst;
}

// Keeps Unk_0058acb0 alive and static until its caller is in this file.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_0058acb0(char **pos, const char *a, const char *b, char **out) {
    out[0] = Unk_0058acb0(pos, a);
    out[1] = Unk_0058acb0(pos, b);
}

// GLOBAL: LEGOINDY 0x00a8f110
static i32 g_unk00a8f110;
// GLOBAL: LEGOINDY 0x00a8f114
extern f32 g_unk00a8f114;
// GLOBAL: LEGOINDY 0x00a8f118
static f32 *g_unk00a8f118;
// GLOBAL: LEGOINDY 0x00a8f11c
extern f32 *g_unk00a8f11c;
// GLOBAL: LEGOINDY 0x00a8f120
extern i32 g_unk00a8f120;
// GLOBAL: LEGOINDY 0x00ae05b4
extern f32 g_unk00ae05b4;

void Unk_006e8a90(i32 a);

struct SubParser0058ace0 {
    char pad0[0x90c];
    char *line;
    char *word;
};

struct SubEntry0058ace0 {
    f32 time;
    char *text;
};

struct SubPos0058ace0 {
    i32 v[5];
};

SubParser0058ace0 *_NuFParCreate(char *filename);

void NuFParGetPos(SubParser0058ace0 *p, SubPos0058ace0 *pos);

void NuFParSetPos(SubParser0058ace0 *p, SubPos0058ace0 *pos);

int _NuFParGetLine(SubParser0058ace0 *p);

int _NuFParGetWord(SubParser0058ace0 *p);

f32 _NuFParGetFloatRDP(SubParser0058ace0 *p);
struct nufpar_s;

void NuFParDestroy(nufpar_s *p);

int _NuStrICmp(const char *a, const char *b);

int _NuStrLen(const char *s);

int _NuStrCpy(char *dst, const char *src);

char *_NuStringTableGetByName(char *name);

// FUNCTION: LEGOINDY 0x0058ace0
void _NuFmvInitSubtitles(char *filename, VARIPTR *mem, VARIPTR mem_end, u32 arg) {
    SubPos0058ace0 pos;
    i32 from_strings;
    g_unk00a8f114 = 0.0f;
    from_strings = 0;
    g_unk00a8f120 = arg;
    g_unk00a8f110 = 0;
    if (filename != 0) {
        SubParser0058ace0 *p = _NuFParCreate(filename);
        if (p != 0) {
            NuFParGetPos(p, &pos);
            _NuFParGetLine(p);
            if (*p->line != 0) {
                _NuFParGetWord(p);
                if (_NuStrICmp("FROMSTRINGS", p->word) == 0) {
                    from_strings = 1;
                } else {
                    NuFParSetPos(p, &pos);
                }
            }
            SubEntry0058ace0 *e = (SubEntry0058ace0 *)mem_end.void_ptr - 1;
            _NuFParGetLine(p);
            while (*p->line != 0) {
                e->time = _NuFParGetFloatRDP(p);
                _NuFParGetWord(p);
                if (from_strings != 0) {
                    e->text = _NuStringTableGetByName(p->word);
                } else {
                    char *src = p->word;
                    int len = _NuStrLen(src);
                    char *dst = mem->char_ptr;
                    mem->char_ptr = dst + len + 1;
                    _NuStrCpy(dst, src);
                    e->text = dst;
                }
                _NuFParGetLine(p);
                g_unk00a8f110++;
                e--;
            }
            NuFParDestroy((nufpar_s *)p);
            i32 n = g_unk00a8f110;
            if (n != 0) {
                g_unk00a8f118 = (f32 *)((mem->addr + 3) & ~3u);
                mem->addr = ((mem->addr + 3) & ~3) + n * 8;
                SubEntry0058ace0 *dst = (SubEntry0058ace0 *)g_unk00a8f118;
                SubEntry0058ace0 *s = (SubEntry0058ace0 *)mem_end.void_ptr;
                for (i32 i = 0; i < n; i++) {
                    s--;
                    dst[i] = *s;
                }
                g_unk00a8f11c = g_unk00a8f118;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0058ae70
void FUN_0058ae70(f32 dt) {
    if (g_unk00a8f110 == 0) {
        return;
    }
    Unk_006e8a90(g_unk00a8f120);
    if (dt <= 0.0f) {
        switch ((i32)g_unk00ae05b4) {
            case 25:
            case 50:
                g_unk00a8f114 = (f32)(g_unk00a8f114 + (f64)0.04f);
                break;
            case 29:
            case 30:
            case 60:
                g_unk00a8f114 = (1.0f / 30.0f);
                break;
        }
    } else {
        g_unk00a8f114 += dt;
    }
    f32 *p = g_unk00a8f11c;
    if (*p < g_unk00a8f114) {
        f32 v = *p;
        i32 cnt = g_unk00a8f110;
        f32 *base = g_unk00a8f118;
        i32 n = 0;
        while (*p == v) {
            p += 2;
            n++;
            if (p >= base + cnt * 2) {
                break;
            }
        }
        if (p < base + cnt * 2 && *p <= g_unk00a8f114) {
            // Both arms are p: the dead count of skipped entries stays only this way.
            g_unk00a8f11c = n > 0 ? p : p;
        }
    }
}
