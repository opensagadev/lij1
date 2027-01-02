// nu2api/nu3d/unk_0058acb0.cpp: ported from lb1.
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00932910 = 12;
i32 g_unk00932914 = 8;

extern "C" int NuStrCpy(char *dst, const char *src);

extern "C" int NuStrLen(const char *s);

static __declspec(noinline) char *Unk_0058acb0(char **pos, const char *s) {
    int len = NuStrLen(s);
    char *dst = *pos;
    *pos = dst + len + 1;
    NuStrCpy(dst, s);
    return dst;
}

// Keeps Unk_0058acb0 alive and static until its caller is in this file.
void Unk_InlineUser_0058acb0(char **pos, const char *a, const char *b, char **out) {
    out[0] = Unk_0058acb0(pos, a);
    out[1] = Unk_0058acb0(pos, b);
}

static i32 g_unk00a8f110;
extern f32 g_unk00a8f114;
static f32 *g_unk00a8f118;
extern f32 *g_unk00a8f11c;
extern i32 g_unk00a8f120;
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

extern "C" SubParser0058ace0 *NuFParCreate(char *filename);

void NuFParGetPos(SubParser0058ace0 *p, SubPos0058ace0 *pos);

void NuFParSetPos(SubParser0058ace0 *p, SubPos0058ace0 *pos);

extern "C" int NuFParGetLine(SubParser0058ace0 *p);

extern "C" int NuFParGetWord(SubParser0058ace0 *p);

extern "C" f32 NuFParGetFloatRDP(SubParser0058ace0 *p);
struct nufpar_s;

extern "C" void NuFParDestroy(nufpar_s *p);

extern "C" int NuStrICmp(const char *a, const char *b);

extern "C" int NuStrLen(const char *s);

extern "C" int NuStrCpy(char *dst, const char *src);

char *NuStringTableGetByName(char *name);

void _NuFmvInitSubtitles(char *filename, VARIPTR *mem, VARIPTR mem_end, u32 arg) {
    SubPos0058ace0 pos;
    i32 from_strings;
    g_unk00a8f114 = 0.0f;
    from_strings = 0;
    g_unk00a8f120 = arg;
    g_unk00a8f110 = 0;
    if (filename != 0) {
        SubParser0058ace0 *p = NuFParCreate(filename);
        if (p != 0) {
            NuFParGetPos(p, &pos);
            NuFParGetLine(p);
            if (*p->line != 0) {
                NuFParGetWord(p);
                if (NuStrICmp("FROMSTRINGS", p->word) == 0) {
                    from_strings = 1;
                } else {
                    NuFParSetPos(p, &pos);
                }
            }
            SubEntry0058ace0 *e = (SubEntry0058ace0 *)mem_end.void_ptr - 1;
            NuFParGetLine(p);
            while (*p->line != 0) {
                e->time = NuFParGetFloatRDP(p);
                NuFParGetWord(p);
                if (from_strings != 0) {
                    e->text = NuStringTableGetByName(p->word);
                } else {
                    char *src = p->word;
                    int len = NuStrLen(src);
                    char *dst = mem->char_ptr;
                    mem->char_ptr = dst + len + 1;
                    NuStrCpy(dst, src);
                    e->text = dst;
                }
                NuFParGetLine(p);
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

// from lb1 nu2api/nu3d/unk_00594d70.cpp
void Unk_0058af90(void) {
}
