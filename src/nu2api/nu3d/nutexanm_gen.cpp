// nu2api/nu3d/nutexanm_gen.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nutrig.h"
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <string.h>

// __FILE__ in the original.
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp"

// Not yet named (nupad_gen.cpp / numemblk_gen.cpp ranges).
extern "C" void *NuMemAllocUnk006b8890(int size, const char *file, int line);

extern "C" int NuParseUnk006b1710(struct NuParse *p);

extern "C" int NuParseIntUnk006b3e10(struct NuParse *p);

extern "C" int NuStrCmpUnk006b31e0(const char *a, const char *b);

extern "C" void NuStrCpyUnk006ae470(char *dst, const char *src);

// Not paired with a LIJ1 address: the functions here need it.
static void NuErrorUnk006d46c0(...) {
}

struct NuParse {
    unsigned char pad0[0x910];
    char *token;
    unsigned char pad1[0x91c - 0x914];
    int line;
};

struct NuTexAnmProg {
    int f0;
    int f4;
    char name[0x20];       // 0x08
    int onSignal[0x20];    // 0x28
    int offSignal[0x20];   // 0xa8
    unsigned int onMask;   // 0x128
    unsigned int offMask;  // 0x12c
    short labelName[0x20]; // 0x130
    short labelOp[0x20];
    int numLabels;
    short numOps;
    short pad1;
    unsigned short mask; // 0x1b8
    short ops[1];
};

struct NuTexAnm {
    int f0;
    int f4;
    unsigned char pad0[0x88 - 8];
    int f88;
    unsigned char pad1[0xcc - 0x8c];
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    int fe0;
    int fe4;
    int flags;
};

// GLOBAL: LEGOINDY 0x029f230c
NuTexAnmProg *g_texAnmProg;
// GLOBAL: LEGOINDY 0x029ee708
int g_texAnmNumNames;
char g_texAnmNames[0x40][0x15];
// GLOBAL: LEGOINDY 0x029e4bb8
int g_texAnmNumVars;
char g_texAnmVars[0x100][0x15];
// GLOBAL: LEGOINDY 0x029e4c00
int g_texAnmNameOp[0x40];

// Line number of the allocation in TT's file is 564; it is an immediate.
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006e8f80
NuTexAnm *NuTexAnimEnvCreate(int *heap, int p2, int p3, int p4) {
    NuTexAnm *anm;
    if (heap != NULL) {
        *heap = (*heap + 3) & ~3u;
        anm = (NuTexAnm *)*heap;
        *heap += sizeof(NuTexAnm);
    } else {
        anm = (NuTexAnm *)NuMemAllocUnk006b8890(sizeof(NuTexAnm), ORIGINAL_FILE, 564);
    }
    if (anm != NULL) {
        anm->f0 = p4;
        anm->f4 = 0;
        anm->f88 = 0;
        anm->fcc = 0;
        anm->fd0 = 0;
        anm->fd4 = 0;
        anm->fd8 = 0;
        anm->fdc = p2;
        anm->fe0 = p3;
        anm->fe4 = 0;
        if (heap != NULL) {
            anm->flags &= ~1u;
        } else {
            anm->flags |= 1;
        }
    }
    return anm;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006e9020
void NuTexAnimEnvReset(NuTexAnm *anm) {
    if (anm != NULL) {
        anm->f4 = 0;
        anm->f88 = 0;
        anm->fcc = 0;
        anm->fd0 = 0;
        anm->fd4 = 0;
        anm->fd8 = 0;
        anm->fe4 = 0;
    }
}

// The condition is the operator index ParGetCC returns.
// FUNCTION: LEGOINDY 0x006e9060
static i32 EvalVars(i32 condition, i32 texture, i32 value) {
    switch (condition) {
        case 0:
            if (texture == value) {
                return 1;
            }
            break;
        case 1:
            if (texture < value) {
                return 1;
            }
            break;
        case 2:
            if (texture > value) {
                return 1;
            }
            break;
        case 3:
            if (texture <= value) {
                return 1;
            }
            break;
        case 4:
            if (texture >= value) {
                return 1;
            }
            break;
        case 5:
            if (texture != value) {
                return 1;
            }
            break;
    }
    return 0;
}

// 0 '=', 1 '<', 2 '>', 3 '<=', 4 '>=', 5 '!=' or '<>'.
// FUNCTION: LEGOINDY 0x006e90d0
static int ParGetCC(NuParse *p) {
    char *t;
    NuParseUnk006b1710(p);
    t = p->token;
    switch (t[0]) {
        case '<':
            switch (t[1]) {
                case '=':
                    return 3;
                case '>':
                    goto not_equal;
            }
            return 1;
        case '>':
            return t[1] == '=' ? 4 : 2;
        case '!':
        not_equal:
            return 5;
        case '=':
            return 0;
        default:
            NuErrorUnk006d46c0(t, p->line);
            return 0;
    }
}

// FUNCTION: LEGOINDY 0x006e9170
int LabTabFind(char *name) {
    int i;
    if (strlen(name) >= 0x15) {
        name[0x14] = 0;
    }
    for (i = 0; i < g_texAnmNumNames; i++) {
        if (NuStrCmpUnk006b31e0(g_texAnmNames[i], name) == 0) {
            return i;
        }
    }
    if (g_texAnmNumNames >= 0x40) {
        NuErrorUnk006d46c0();
    }
    NuStrCpyUnk006ae470(g_texAnmNames[g_texAnmNumNames++], name);
    return g_texAnmNumNames - 1;
}

// FUNCTION: LEGOINDY 0x006e9200
int XDefLabTabFind(char *name) {
    int i;
    if (strlen(name) >= 0x15) {
        name[0x14] = 0;
    }
    for (i = 0; i < g_texAnmNumVars; i++) {
        if (NuStrCmpUnk006b31e0(g_texAnmVars[i], name) == 0) {
            return i;
        }
    }
    if (g_texAnmNumVars >= 0x100) {
        NuErrorUnk006d46c0();
    }
    NuStrCpyUnk006ae470(g_texAnmVars[g_texAnmNumVars++], name);
    return g_texAnmNumVars - 1;
}

// FUNCTION: LEGOINDY 0x006e9290
void pftaScriptMask(NuParse *p) {
    g_texAnmProg->mask = (unsigned short)NuParseIntUnk006b3e10(p);
}

// FUNCTION: LEGOINDY 0x006e92b0
void pftaTex(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0;
    prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOINDY 0x006e9300
void pftaTexR(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 1;
    prog->ops[prog->numOps++] = (short)a;
}

// FUNCTION: LEGOINDY 0x006e9350
void pftaTexAdj(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    int b = NuParseIntUnk006b3e10(p);
    int c = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 2;
    prog->ops[prog->numOps++] = (short)a;
    prog->ops[prog->numOps++] = (short)b;
    prog->ops[prog->numOps++] = (short)c;
}

// FUNCTION: LEGOINDY 0x006e93f0
void pftaTexAdjR(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    int b = NuParseIntUnk006b3e10(p);
    int c = NuParseIntUnk006b3e10(p);
    int d = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 3;
    prog->ops[prog->numOps++] = (short)a;
    prog->ops[prog->numOps++] = (short)b;
    prog->ops[prog->numOps++] = (short)c;
    prog->ops[prog->numOps++] = (short)d;
}

// FUNCTION: LEGOINDY 0x006e94b0
void pftaWait(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    int b = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 4;
    prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
    prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOINDY 0x006e9550
void pftaRate(NuParse *p) {
    int a = NuParseIntUnk006b3e10(p);
    int b = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 7;
    prog->ops[prog->numOps++] = (short)(int)(a * (1.0f / 60.0f) * 4096.0f);
    prog->ops[prog->numOps++] = (short)(int)(b * (1.0f / 60.0f) * 4096.0f);
}

// FUNCTION: LEGOINDY 0x006e95f0
void pftaOn(NuParse *p) {
    int signal = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->onSignal[signal] = prog->numOps;
    prog->onMask |= 1 << signal;
}

// FUNCTION: LEGOINDY 0x006e9620
void pftaOff(NuParse *p) {
    int signal = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->offSignal[signal] = prog->numOps;
    prog->offMask |= 1 << signal;
}

// FUNCTION: LEGOINDY 0x006e9660
void pftaLabel(NuParse *p) {
    int name;
    NuParseUnk006b1710(p);
    name = LabTabFind(p->token);
    g_texAnmNameOp[name] = g_texAnmProg->numOps;
}

// FUNCTION: LEGOINDY 0x006e9690
void pftaXDef(NuParse *p) {
    int var;
    NuTexAnmProg *prog;
    NuParseUnk006b1710(p);
    var = XDefLabTabFind(p->token);
    prog = g_texAnmProg;
    prog->labelName[prog->numLabels] = (short)var;
    prog->labelOp[prog->numLabels] = prog->numOps;
    prog->numLabels++;
}

// FUNCTION: LEGOINDY 0x006e96e0
void pftaGoto(NuParse *p) {
    int name;
    NuTexAnmProg *prog;
    NuParseUnk006b1710(p);
    name = LabTabFind(p->token);
    prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 9;
    prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOINDY 0x006e9740
void pftaXRef(NuParse *p) {
    int var;
    NuTexAnmProg *prog;
    NuParseUnk006b1710(p);
    var = XDefLabTabFind(p->token);
    prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0x11;
    prog->ops[prog->numOps++] = (short)var;
}

// FUNCTION: LEGOINDY 0x006e97a0
void pftaBtex(NuParse *p) {
    int op = ParGetCC(p);
    int value = NuParseIntUnk006b3e10(p);
    int name;
    NuParseUnk006b1710(p);
    name = LabTabFind(p->token);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xb;
    prog->ops[prog->numOps++] = (short)op;
    prog->ops[prog->numOps++] = (short)value;
    prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOINDY 0x006e9840
void pftaGosub(NuParse *p) {
    int name;
    NuTexAnmProg *prog;
    NuParseUnk006b1710(p);
    name = LabTabFind(p->token);
    prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xa;
    prog->ops[prog->numOps++] = (short)name;
}

// FUNCTION: LEGOINDY 0x006e98a0
void pftaRet(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xc;
}

// FUNCTION: LEGOINDY 0x006e98c0
void pftaRepeat(NuParse *p) {
    int count = NuParseIntUnk006b3e10(p);
    if (count == 0) {
        count = 0x7fffffff;
    }
    int b = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xd;
    prog->ops[prog->numOps++] = (short)count;
    prog->ops[prog->numOps++] = (short)b;
}

// FUNCTION: LEGOINDY 0x006e9940
void pftaRepend(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xe;
}

// FUNCTION: LEGOINDY 0x006e9960
void pftaUntiltex(NuParse *p) {
    int op = ParGetCC(p);
    int value = NuParseIntUnk006b3e10(p);
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0xf;
    prog->ops[prog->numOps++] = (short)op;
    prog->ops[prog->numOps++] = (short)value;
}

// FUNCTION: LEGOINDY 0x006e99d0
void pftaEnd(NuParse *p) {
    NuTexAnmProg *prog = g_texAnmProg;
    prog->ops[prog->numOps++] = 0x10;
}

// FUNCTION: LEGOINDY 0x006e99f0
void pftaScriptname(NuParse *p) {
    char *dst;
    NuParseUnk006b1710(p);
    dst = g_texAnmProg->name;
    p->token[0x20] = 0;
    strcpy(dst, p->token);
}

// Not yet named (nufpar / numemblk ranges); saga names in comments.
extern "C" NuParse *NuParseOpenUnk006b66e0(int file); // NuFParOpen

extern "C" void NuParsePushComUnk006aada0(NuParse *p, void *t); // NuFParPushCom

extern "C" int NuParseLineUnk006b6540(NuParse *p); // NuFParGetLine

extern "C" int NuParseInterpretUnk006b4080(NuParse *p); // NuFParInterpretWord

extern "C" void NuParseCloseUnk006aafa0(NuParse *p); // NuFParClose

void NuTexAnimProgInit(NuTexAnmProg *prog);

void NuTexAnimProgAssembleEnd(NuTexAnmProg *prog);
// GLOBAL: LEGOINDY 0x00978260
extern unsigned char g_texAnmComTab[];
// GLOBAL: LEGOINDY 0x029f3ba4
extern NuTexAnmProg *g_texAnmProgs;

// FUNCTION: LEGOINDY 0x006e9a30
NuTexAnmProg *NuTexAnimProgParseFile(int file, VARIPTR *buffer, VARIPTR end, int p4) {
    NuTexAnmProg *prog;
    NuTexAnmProg *head;
    NuParse *p;
    i32 len;
    NuTexAnmProg *result;
    if (buffer != NULL) {
        prog = (NuTexAnmProg *)((buffer->addr + 3) & ~3u);
    } else {
        prog = (NuTexAnmProg *)NuMemAllocUnk006b8890(1024, "c:\\projects\\indy_branch\\nu2api\\nu3d\\nutexanm_gen.cpp", 978);
        end.addr = (u32)prog + 1023;
    }
    memset(g_texAnmNames, 0, sizeof(g_texAnmNames));
    g_texAnmNumNames = 0;
    result = NULL;
    p = NuParseOpenUnk006b66e0(file);
    if (p != NULL) {
        NuParsePushComUnk006aada0(p, g_texAnmComTab);
        if ((u32)(prog + 1) >= end.addr) {
            NuErrorUnk006d46c0();
        }
        NuTexAnimProgInit(prog);
        g_texAnmProg = prog;
        while (NuParseLineUnk006b6540(p) != 0) {
            len = NuParseUnk006b1710(p);
            if (len != 0 && NuParseInterpretUnk006b4080(p) == 0 && p->token[0] != 0 && p->token[len - 1] == ':') {
                i32 label;
                p->token[len - 1] = 0;
                label = LabTabFind(p->token);
                g_texAnmNameOp[label] = g_texAnmProg->numOps;
            }
            if ((u32)(prog->ops + prog->numOps) >= end.addr) {
                NuErrorUnk006d46c0();
            }
        }
        if (buffer != NULL) {
            buffer->addr = (u32)(prog->ops + prog->numOps);
        }
        NuParseCloseUnk006aafa0(p);
        NuTexAnimProgAssembleEnd(prog);
        head = g_texAnmProgs;
        prog->f0 = (int)head;
        if (head != NULL) {
            head->f4 = (int)prog;
        }
        prog->f4 = 0;
        g_texAnmProgs = prog;
        result = prog;
    }
    return result;
}

void RndrStateSetReflection(i32 reflection);
// GLOBAL: LEGOINDY 0x029f3b7c
extern i32 g_nuRndrUnk029f3b7c;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
typedef struct PC_TEXTURE_ANIM_ENV { // size 0xec
    void *program;                   // 0x00
    i32 instruction_index;           // 0x04
    i32 loop_counts[16];             // 0x08
    i32 loop_starts[16];             // 0x48
    i32 loop_depth;                  // 0x88
    i32 return_stack[16];            // 0x8c
    i32 call_depth;                  // 0xcc
    i32 wait_base;                   // 0xd0
    i32 wait_random;                 // 0xd4
    i32 wait_remaining;              // 0xd8
    struct numtl_s *material;        // 0xdc
    u16 *texture_ids;                // 0xe0
    i32 texture_index;               // 0xe4
    u32 flags;                       // 0xe8
} PC_TEXTURE_ANIM_ENV;

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h
struct TEXTURE_ANIMATION {            // size 0x20
    TEXTURE_ANIMATION *next;          // 0x00
    TEXTURE_ANIMATION *previous;      // 0x04
    u16 *texture_ids;                 // 0x08
    i16 texture_count;                // 0x0c
    u8 flags;                         // 0x0e
    u8 reserved_0f;                   // 0x0f
    struct numtl_s *material;         // 0x10
    PC_TEXTURE_ANIM_ENV *environment; // 0x14
    char *name;                       // 0x18
    char *program_name;               // 0x1c
};

// GLOBAL: LEGOINDY 0x029ef2d0
static u32 nta_sig_off = 0;
// GLOBAL: LEGOINDY 0x029ee700
static u32 nta_sig_on = 0;
// GLOBAL: LEGOINDY 0x029e0a6c
static u32 nta_sig_old = 0;
// GLOBAL: LEGOINDY 0x00978258
extern u16 script_mask;
// GLOBAL: LEGOINDY 0x029f397c
static u16 nta_script_mask = 0;
// GLOBAL: LEGOINDY 0x029e4bbc
static i32 nta_iframetime = 0;

// FUNCTION: LEGOINDY 0x006e9ba0
NuTexAnmProg *NuTexAnimProgReadScript(char *path, VARIPTR *buffer, VARIPTR end, i32 fps) {
    NuTexAnmProg *program = 0;
    int file = NuFileOpen(path, 0);
    if (file != 0) {
        program = NuTexAnimProgParseFile(file, buffer, end, fps);
        NuFileClose(file);
    }
    return program;
}

struct TexAnmDataB712620 {
    char pad0[0x130];
    i16 ids[0x20];
    i16 vals[0x20];
    i32 count;
};

struct TexAnmObj6e9fd0 {
    TexAnmDataB712620 *data;
    i32 f4;
    char pad8[0x80];
    i32 f88;
    char pad8c[0x40];
    i32 fcc;
    char padd0[8];
    i32 fd8;
};

struct TexAnmNode712620 {
    TexAnmNode712620 *next;
    char pad4[0x10];
    TexAnmObj6e9fd0 *obj;
};

struct TexAnmList6e9fd0 {
    TexAnmNode712620 *head;
    TexAnmList6e9fd0 *next;
};

// GLOBAL: LEGOINDY 0x029f3ba8
extern TexAnmList6e9fd0 *g_texanm_list_029f3ba8;

// FUNCTION: LEGOINDY 0x006e9fd0
void TexAnmResetByID_6e9fd0(i32 id, TexAnmObj6e9fd0 *skip) {
    for (TexAnmList6e9fd0 *l = g_texanm_list_029f3ba8; l; l = l->next) {
        for (TexAnmNode712620 *n = l->head; n; n = n->next) {
            TexAnmObj6e9fd0 *o = n->obj;
            if (o && o != skip) {
                TexAnmDataB712620 *d = o->data;
                if (d && d->count > 0) {
                    for (i32 i = 0; i < d->count; i++) {
                        if (d->ids[i] == id) {
                            o->f4 = d->vals[i];
                            o->fd8 = 0;
                            o->fcc = 0;
                            o->f88 = 0;
                            break;
                        }
                    }
                }
            }
        }
    }
}
struct NURAND;

i32 NuRand(NURAND *rand);
// GLOBAL: LEGOINDY 0x029ef2f8
extern NURAND g_texanim_rand;

struct Unk006ea070Material {
    u8 pad00[0x74];
    u16 tex_id; // 0x74
    u8 pad76[0xb8 - 0x76];
    i32 diffuse_map_tex_id; // 0xb8
};

#define UNK_006ea070_MAX(a, b) ((a) > (b) ? (a) : (b))
#define UNK_006ea070_MIN(a, b) ((a) < (b) ? (a) : (b))

// from saga-pc nu2api/nu3d_includes.cpp (NuTexAnimEnvProc)
// FUNCTION: LEGOINDY 0x006ea070
void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *env) {
    NuTexAnmProg *program = (NuTexAnmProg *)env->program;
    if (program == NULL || (program->mask & nta_script_mask) == 0) {
        return;
    }
    Unk006ea070Material *material = (Unk006ea070Material *)env->material;
    if ((nta_sig_off & program->offMask) != 0) {
        for (i32 i = 0; i < 32; ++i) {
            if ((nta_sig_off & program->offMask & (1 << i)) != 0) {
                env->instruction_index = program->offSignal[i];
                env->wait_remaining = 0;
                env->call_depth = 0;
                env->loop_depth = 0;
                break;
            }
        }
    }
    if ((nta_sig_on & program->onMask) != 0) {
        for (i32 i = 0; i < 32; ++i) {
            if ((nta_sig_on & program->onMask & (1 << i)) != 0) {
                env->instruction_index = program->onSignal[i];
                env->wait_remaining = 0;
                env->call_depth = 0;
                env->loop_depth = 0;
                break;
            }
        }
    }
    if (env->wait_remaining != 0) {
        env->wait_remaining -= nta_iframetime;
    }
    if (env->wait_remaining <= 0) {
        i32 done = 0;
        do {
            switch (program->ops[env->instruction_index]) {
                case 7:
                    env->wait_base = program->ops[env->instruction_index + 1];
                    env->wait_random = program->ops[env->instruction_index + 2];
                    env->instruction_index += 3;
                    break;
                case 9:
                    env->instruction_index = program->ops[env->instruction_index + 1];
                    break;
                case 11:
                    if (EvalVars(program->ops[env->instruction_index + 1], env->texture_index, program->ops[env->instruction_index + 2])) {
                        env->instruction_index = program->ops[env->instruction_index + 3];
                    } else {
                        env->instruction_index += 4;
                    }
                    break;
                case 10:
                    if (env->call_depth >= 16) {
                        NuErrorUnk006d46c0(env->instruction_index);
                    }
                    env->return_stack[env->call_depth] = env->instruction_index + 2;
                    ++env->call_depth;
                    env->instruction_index = program->ops[env->instruction_index + 1];
                    break;
                case 12:
                    if (env->call_depth == 0) {
                        NuErrorUnk006d46c0(env->instruction_index);
                    }
                    --env->call_depth;
                    env->instruction_index = env->return_stack[env->call_depth];
                    break;
                case 13:
                    if (env->loop_depth >= 16) {
                        NuErrorUnk006d46c0(env->instruction_index);
                    }
                    env->loop_counts[env->loop_depth] = program->ops[env->instruction_index + 1];
                    if (program->ops[env->instruction_index + 2] != 0) {
                        env->loop_counts[env->loop_depth] += NuRand(&g_texanim_rand) % program->ops[env->instruction_index + 2];
                    }
                    env->instruction_index += 3;
                    env->loop_starts[env->loop_depth] = env->instruction_index;
                    ++env->loop_depth;
                    break;
                case 14:
                    if (env->loop_depth == 0) {
                        NuErrorUnk006d46c0(env->instruction_index);
                    }
                    if (env->loop_counts[env->loop_depth - 1] == 0) {
                        --env->loop_depth;
                        ++env->instruction_index;
                    } else {
                        env->instruction_index = env->loop_starts[env->loop_depth - 1];
                        --env->loop_counts[env->loop_depth - 1];
                    }
                    break;
                case 15:
                    if (env->loop_depth == 0) {
                        NuErrorUnk006d46c0(env->instruction_index);
                    }
                    if (!EvalVars(program->ops[env->instruction_index + 1], env->texture_index, program->ops[env->instruction_index + 2]) &&
                        env->loop_counts[env->loop_depth - 1] != 0) {
                        env->instruction_index = env->loop_starts[env->loop_depth - 1];
                        --env->loop_counts[env->loop_depth - 1];
                    } else {
                        env->instruction_index += 3;
                        --env->loop_depth;
                    }
                    break;
                case 17:
                    TexAnmResetByID_6e9fd0(program->ops[env->instruction_index + 1], (TexAnmObj6e9fd0 *)env);
                    env->instruction_index += 2;
                    break;
                case 0:
                    env->texture_index = program->ops[env->instruction_index + 1];
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 2;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&g_texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 1:
                    env->texture_index = NuRand(&g_texanim_rand) % program->ops[env->instruction_index + 1];
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 2;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&g_texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 2:
                    env->texture_index = UNK_006ea070_MIN(program->ops[env->instruction_index + 3],
                                                          UNK_006ea070_MAX(program->ops[env->instruction_index + 2],
                                                                           env->texture_index + program->ops[env->instruction_index + 1]));
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 4;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&g_texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                case 3: {
                    i32 range = program->ops[env->instruction_index + 2] - program->ops[env->instruction_index + 1] + 1;
                    i32 texture = program->ops[env->instruction_index + 1] + NuRand(&g_texanim_rand) % range;
                    env->texture_index =
                        UNK_006ea070_MIN(program->ops[env->instruction_index + 4],
                                         UNK_006ea070_MAX(program->ops[env->instruction_index + 3], env->texture_index + texture));
                    material->tex_id = env->texture_ids[env->texture_index];
                    material->diffuse_map_tex_id = env->texture_ids[env->texture_index] & 0x7fff;
                    env->instruction_index += 5;
                    env->wait_remaining += env->wait_base;
                    if (env->wait_random != 0) {
                        env->wait_remaining += NuRand(&g_texanim_rand) % env->wait_random;
                    }
                    done = 1;
                    break;
                }
                case 4:
                    env->wait_remaining += program->ops[env->instruction_index + 1];
                    if (program->ops[env->instruction_index + 2] != 0) {
                        env->wait_remaining += NuRand(&g_texanim_rand) % program->ops[env->instruction_index + 2];
                    }
                    env->instruction_index += 3;
                    done = 1;
                    break;
                case 16:
                    done = 1;
                    break;
                default:
                    break;
            }
        } while (!done);
    }
    if (env->wait_remaining < 0) {
        env->wait_remaining = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea620
void NuTexAnimSetSignals(u32 signals) {
    u32 changed = nta_sig_old ^ signals;
    nta_sig_on = changed & signals;
    nta_sig_off = changed & ~signals;
    nta_sig_old = signals;
}

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea650
void NuTexAnimProcessList(TEXTURE_ANIMATION *animation) {
    while (animation != NULL) {
        if (animation->environment != NULL) {
            NuTexAnimEnvProc(animation->environment);
        }
        animation = animation->next;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea680
void NuTexAnimResetList(TEXTURE_ANIMATION *animation) {
    while (animation != NULL) {
        PC_TEXTURE_ANIM_ENV *environment = animation->environment;
        if (environment != NULL) {
            environment->instruction_index = 0;
            environment->loop_depth = 0;
            environment->call_depth = 0;
            environment->wait_base = 0;
            environment->wait_random = 0;
            environment->wait_remaining = 0;
            environment->texture_index = 0;
        }
        animation = animation->next;
    }
}

// TCS layout, from saga-pc nu2api/nu3d/nutexanm.h

void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);
// GLOBAL: LEGOINDY 0x0097825c
static i32 nutexanm_critical_section = -1;
// GLOBAL: LEGOINDY 0x00978258
extern u16 g_unk00978258;

struct NuTexAnmNode {
    i32 key;
    NuTexAnmNode *next;
    NuTexAnmNode *prev;
};

// GLOBAL: LEGOINDY 0x029f3ba8
extern NuTexAnmNode *g_nta_list;
// GLOBAL: LEGOINDY 0x029f3bac
extern NuTexAnmNode *g_nta_free;

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline void NuTexAnimWarning(const char *message) {
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea6d0
void NuTexAnimAddList(void *animation) {
    if (animation == NULL) {
        return;
    }
    NuThreadCriticalSectionBegin(nutexanm_critical_section);
    if (g_nta_free != NULL) {
        NuTexAnmNode *node = g_nta_free;
        if (g_nta_free->next == NULL) {
            NuTexAnimWarning("Ran out of texture anim slots!");
        }
        g_nta_free = g_nta_free->next;
        node->next = g_nta_list;
        node->prev = NULL;
        node->key = (i32)animation;
        if (node->next != NULL) {
            node->next->prev = node;
        }
        g_nta_list = node;
    }
    NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOINDY 0x006ea730
void FUN_006ea730(i32 key) {
    NuThreadCriticalSectionBegin(nutexanm_critical_section);
    NuTexAnmNode *n = g_nta_list;
    while (n != 0) {
        if (n->key == key) {
            if (n->next != 0) {
                n->next->prev = n->prev;
            }
            if (n->prev != 0) {
                n->prev->next = n->next;
            } else {
                g_nta_list = n->next;
            }
            n->next = g_nta_free;
            g_nta_free = n;
            NuThreadCriticalSectionEnd(nutexanm_critical_section);
            return;
        }
        n = n->next;
    }
    NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

// FUNCTION: LEGOINDY 0x006ea7b0
void SetUnk00978258(u16 v) {
    g_unk00978258 = v;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea7c0
void NuTexAnimProcess(f32 frame_time) {
    PC_TEXTURE_ANIM_LIST *list;
    NuThreadCriticalSectionBegin(nutexanm_critical_section);
    nta_iframetime = (i32)(frame_time * 4096.0);
    nta_script_mask = script_mask;
    for (list = ntal_first; list != NULL; list = list->next) {
        TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
        while (animation != NULL) {
            if (animation->environment != NULL) {
                NuTexAnimEnvProc(animation->environment);
            }
            animation = animation->next;
        }
    }
    NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

#include "lb1/nu2api/numath/numtx_api.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_CHUNK { // size 0xc
    i32 node_count;                  // 0x0
    u32 unknown_04;                  // 0x4
    NUANIM_LEGACY_SET **curve_sets;  // 0x8
} NUANIM_LEGACY_CHUNK;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

#include "lb1/nu2api/nu3d/nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NUANIM_LEGACY_HEADER {    // size 0x10
    f32 duration;                        // 0x0
    u32 unknown_04;                      // 0x4
    i32 chunk_count;                     // 0x8
    struct NUANIM_LEGACY_CHUNK **chunks; // 0xc
} NUANIM_LEGACY_HEADER;

void NuAnimCurveSetApplyBlendToJoint2(NUANIM_LEGACY_SET *, NUANIM_TIME2 *, NUANIM_LEGACY_SET *, NUANIM_TIME2 *, f32, NUHGOBJ_EVAL_JOINT *,
                                      NUVEC *, NUVEC *, NUMTX *, NUHGOBJ_JOINT_OVERRIDE *);

static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame, NUANIM_TIME2 *time);
// GLOBAL: LEGOINDY 0x029f3bb4
extern i32 ddmaxjoints;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea840
void NuTexAnimRestart(void) {
    PC_TEXTURE_ANIM_LIST *list;
    for (list = ntal_first; list != NULL; list = list->next) {
        NuTexAnimResetList((TEXTURE_ANIMATION *)list->first);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ea870
TEXTURE_ANIMATION *NuTexAnimFind(TEXTURE_ANIMATION *animation, const char *name) {
    while (animation != NULL) {
        if (NuStrICmp(animation->name, name) == 0) {
            return animation;
        }
        animation = animation->next;
    }
    return NULL;
}

// As NuTexAnimProcess, with the script mask passed in.
// FUNCTION: LEGOINDY 0x006ea990
void NuTexAnimProcessMask(f32 frame_time, u16 mask) {
    PC_TEXTURE_ANIM_LIST *list;
    NuThreadCriticalSectionBegin(nutexanm_critical_section);
    nta_iframetime = (i32)(frame_time * 4096.0);
    nta_script_mask = mask;
    for (list = ntal_first; list != NULL; list = list->next) {
        TEXTURE_ANIMATION *animation = (TEXTURE_ANIMATION *)list->first;
        while (animation != NULL) {
            if (animation->environment != NULL) {
                NuTexAnimEnvProc(animation->environment);
            }
            animation = animation->next;
        }
    }
    NuThreadCriticalSectionEnd(nutexanm_critical_section);
}

void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *angles);
// GLOBAL: LEGOINDY 0x029f3b48
extern NUANGVEC g_unk029f3b48;

// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEval)
// FUNCTION: LEGOINDY 0x006eaa10
void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count, void *override_data, NUMTX *matrices) {
    NUHGOBJ_JOINT_OVERRIDE *overrides = (NUHGOBJ_JOINT_OVERRIDE *)override_data;
    NUHGOBJ_JOINT_OVERRIDE *override_by_joint[256];
    u8 i;
    if (override_count != 0) {
        memset(override_by_joint, 0, object->joint_count * sizeof(override_by_joint[0]));
        for (i = 0; i < override_count; ++i) {
            if (overrides[i].joint_index < object->joint_override_map_count) {
                u8 joint = object->joint_override_map[overrides[i].joint_index];
                if (joint != 0xff) {
                    override_by_joint[joint] = &overrides[i];
                }
            }
        }
    }
    for (i = 0; i < object->joint_count; ++i) {
        NUMTX *output = &matrices[i];
        NUMTX *local;
        NUMTX transformed;
        NUMTX rotation;
        NUHGOBJ_JOINT_OVERRIDE *item = override_count != 0 ? override_by_joint[i] : NULL;
        if (item != NULL) {
            NUANGVEC angles;
            f64 angle = item->rotation.x * 10430.3779296875;
            transformed = object->bind_matrices[i];
            local = &transformed;
            angles.x = (i32)angle;
            angle = item->rotation.y * 10430.3779296875;
            angles.y = (i32)angle;
            angle = item->rotation.z * 10430.3779296875;
            angles.z = (i32)angle;
            NuMtxSetRotateXYZVU0(&rotation, &angles);
            NuMtxTranslate(&rotation, &item->translation);
            NuMtxMulVU0(local, &rotation, local);
        } else {
            local = &object->bind_matrices[i];
        }
        if (object->joints[i].parent_index == 0xff) {
            *output = *local;
        } else {
            NuMtxMulVU0(output, local, &matrices[object->joints[i].parent_index]);
        }
    }
    g_unk029f3b48.x = 0;
    g_unk029f3b48.y = 0;
    g_unk029f3b48.z = 0;
}

struct DwaTime {
    i32 a, b, c, d, e, f;
};

union DwaCell {
    f32 constant;
    void *encoded;
};

struct DwaAnim {
    char pad0[6];
    i16 curve_count;
    char pad1[4];
    DwaCell *curves;
    signed char *types;
};

struct DwaAnimHeader {
    u32 magic;
    u16 node_count;
};

struct DwaWeightBlock {
    u32 unknown_00[2];
    f32 values[128];
};

extern void NuAnimDataCalcTimeV2(DwaAnim *anim, f32 frame, DwaTime *t);

extern f32 NuAnimCurve2CalcValEx(void *cell, DwaTime *t, i32 type);

extern void *NuRndrAllocDWABlock(i32 count);

extern void **NuRndrCreateBlendShapeDWAPointers(i32 count);

f32 NuFloor(f32 value);

// Not paired with a LIJ1 address: the functions here need it.
static void NuAnimDataCalcTime(NUANIM_LEGACY_HEADER *animation, f32 frame, NUANIM_TIME2 *time) {
    i32 chunk_frame;
    u32 shift;
    if (frame >= animation->duration) {
        if (animation->duration == 1.0f) {
            time->time = 1.0f;
            time->chunk = 0;
            time->time_byte = 0;
            time->time_mask = 1;
            return;
        }
        time->time = animation->duration - (f64)0.01f;
    } else if (frame < 1.0f) {
        time->time = 1.0f;
    } else {
        time->time = frame;
    }
    time->chunk = ((i32)time->time - 1) >> 5;
    if (time->chunk >= animation->chunk_count) {
        time->chunk = animation->chunk_count - 1;
    }
    time->time_offset = time->time - (i32)((u32)time->chunk << 5);
    chunk_frame = (i32)NuFloor(time->time_offset) - 1;
    time->chunk_frame = chunk_frame;
    time->time_byte = (u8)(chunk_frame / 8);
    shift = (u32)(chunk_frame % 8 + 1);
    time->time_mask = (u8)((1 << shift) - 1);
}

// Not paired with a LIJ1 address: the functions here need it.
void (*Unk_CalcTimeUser_006eac00(void))(NUANIM_LEGACY_HEADER *, f32, NUANIM_TIME2 *) {
    return NuAnimDataCalcTime;
}

extern u8 NuAnimDataBitCount[256];

// Not paired with a LIJ1 address: the functions here need it.
static f32 NuAnimCurveCalcVal2(NUANIM_LEGACY_CURVE *curve, NUANIM_TIME2 *time) {
    i32 key = 0;
    NUANIM_LEGACY_KEY *first;
    f32 t;
    f32 span;
    f32 tangent0;
    f32 tangent1;
    f32 polynomial;
    f32 result;
    f64 delta;
    switch (time->time_byte) {
        case 0:
            key = NuAnimDataBitCount[curve->key_mask[0] & time->time_mask];
            break;
        case 1:
            key = NuAnimDataBitCount[curve->key_mask[1] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[0]];
            break;
        case 2:
            key = NuAnimDataBitCount[curve->key_mask[2] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[1]] +
                  NuAnimDataBitCount[curve->key_mask[0]];
            break;
        case 3:
            key = NuAnimDataBitCount[curve->key_mask[3] & time->time_mask] + NuAnimDataBitCount[curve->key_mask[2]] +
                  NuAnimDataBitCount[curve->key_mask[1]] + NuAnimDataBitCount[curve->key_mask[0]];
            break;
    }
    first = &curve->keys[key - 1];
    if (curve->flags & 1) {
        if ((curve->flags & 2) && key - 1 < curve->key_count && (f64)time->time - first->time > (f64)first[1].time - time->time) {
            result = first[1].value;
        } else {
            result = first->value;
        }
        return result;
    }
    t = (time->time - first->time) * first->reciprocal_span;
    span = first[1].time - first->time;
    tangent0 = first->tangent * span;
    tangent1 = first[1].tangent * span;
    delta = first->value - first[1].value;
    polynomial = (delta * 2.0 + tangent0 + tangent1) * t - delta * 3.0 - tangent0 * 2.0 - tangent1;
    result = (polynomial * (f64)t + tangent0) * t + first->value;
    return result;
}

void AnimationDiagnosticNoOp(...);

// FUNCTION: LEGOINDY 0x006eabf0
void Unk_006eabf0(void) {
    AnimationDiagnosticNoOp();
}

// Not paired with a LIJ1 address: the functions here need it.
f32 (*Unk_CurveEvalUser_006eac00(void))(NUANIM_LEGACY_CURVE *, NUANIM_TIME2 *) {
    return NuAnimCurveCalcVal2;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjEvalDwa)
// FUNCTION: LEGOINDY 0x006eac00
void **NuHGobjEvalDwa(i32 render_count, i16 *render_indices, NUANIM_LEGACY_HEADER *animation, f32 frame) {
    NUANIM_TIME2 time;
    void **weights_by_render = NULL;
    i32 render;
    if (animation != NULL && render_count != 0) {
        NuAnimDataCalcTime(animation, frame, &time);
        if (render_indices == NULL) {
            render_count = 1;
        }
        weights_by_render = NuRndrCreateBlendShapeDWAPointers(render_count);
        memset(weights_by_render, 0, ((u32)render_count * sizeof(void *) + 15) >> 4);
        if (weights_by_render != NULL) {
            for (render = 0; render < render_count; ++render) {
                i32 node;
                DwaWeightBlock *weights;
                i32 curve_count;
                i32 curve;
                if (render_indices != NULL) {
                    node = render_indices[render];
                    if (node < 0) {
                        continue;
                    }
                    if (node >= animation->chunks[time.chunk]->node_count) {
                        weights_by_render[render] = NuRndrAllocDWABlock(0);
                        continue;
                    }
                } else {
                    node = 0;
                }
                if (animation->chunks[time.chunk]->curve_sets[node] != NULL) {
                    curve_count = animation->chunks[time.chunk]->curve_sets[node]->curve_count;
                } else {
                    weights_by_render[render] = NuRndrAllocDWABlock(0);
                    continue;
                }
                weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curve_count);
                weights_by_render[render] = weights;
                if (weights == NULL) {
                    continue;
                }
                for (curve = 0; curve < curve_count; ++curve) {
                    NUANIM_LEGACY_SET *set = animation->chunks[time.chunk]->curve_sets[node];
                    if (set->curves[curve] != NULL) {
                        weights->values[curve] = NuAnimCurveCalcVal2(set->curves[curve], &time);
                    } else {
                        weights->values[curve] = set->constants[curve];
                    }
                }
            }
        }
    }
    return weights_by_render;
}

namespace {
    // Not paired with a LIJ1 address: the functions here need it.
    __declspec(noinline) int NuAnimNumNodes(void *animation) {
        DwaAnimHeader *header = (DwaAnimHeader *)animation;
        if ((header->magic & 0xffffff00) == 0x414e4900) {
            return header->node_count;
        }
        return *(short *)((unsigned char *)animation + 4);
    }
} // namespace

// FUNCTION: LEGOINDY 0x006eaed0
void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices, DwaAnim *animation_a, f32 frame_a, DwaAnim *animation_b, f32 frame_b, f32 blend) {
    DwaTime time_a;
    DwaTime time_b;
    DwaWeightBlock **result = NULL;
    DwaCell *cells_a = NULL;
    DwaCell *cells_b = NULL;
    signed char *types_a = NULL;
    signed char *types_b = NULL;
    i32 render;
    if ((animation_a != NULL || animation_b != NULL) && count != 0) {
        if (animation_a != NULL) {
            NuAnimDataCalcTimeV2(animation_a, frame_a, &time_a);
        }
        if (animation_b != NULL) {
            NuAnimDataCalcTimeV2(animation_b, frame_b, &time_b);
        }
        if (indices == NULL) {
            count = 1;
        }
        result = (DwaWeightBlock **)NuRndrCreateBlendShapeDWAPointers(count);
        memset(result, 0, ((u32)count * 4 + 15u) >> 4);
        if (result != NULL) {
            for (render = 0; render < count; ++render) {
                i32 node;
                i32 count_a;
                i32 count_b;
                i32 curves;
                i32 curve;
                DwaWeightBlock *weights;
                if (indices != NULL) {
                    node = indices[render];
                    if (node < 0) {
                        continue;
                    }
                } else {
                    node = 0;
                }
                if (animation_a != NULL && node < NuAnimNumNodes(animation_a)) {
                    count_a = animation_a->curve_count;
                    cells_a = &animation_a->curves[count_a * node];
                    types_a = &animation_a->types[count_a * node];
                } else {
                    count_a = 0;
                }
                if (animation_b != NULL && node < NuAnimNumNodes(animation_b)) {
                    count_b = animation_b->curve_count;
                    cells_b = &animation_b->curves[count_b * node];
                    types_b = &animation_b->types[count_b * node];
                } else {
                    count_b = 0;
                }
                curves = count_a > count_b ? count_a : count_b;
                weights = (DwaWeightBlock *)NuRndrAllocDWABlock(curves);
                result[render] = weights;
                if (weights == NULL) {
                    continue;
                }
                for (curve = 0; curve < curves; ++curve) {
                    f32 value_a;
                    f32 value_b;
                    if (curve < count_a) {
                        value_a =
                            types_a[curve] == 0 ? cells_a[curve].constant : NuAnimCurve2CalcValEx(&cells_a[curve], &time_a, types_a[curve]);
                    } else {
                        value_a = 0.0f;
                    }
                    if (curve < count_b) {
                        value_b =
                            types_b[curve] == 0 ? cells_b[curve].constant : NuAnimCurve2CalcValEx(&cells_b[curve], &time_b, types_b[curve]);
                    } else {
                        value_b = 0.0f;
                    }
                    weights->values[curve] = value_b * blend + value_a * (1.0f - blend);
                }
            }
        }
    }
    return (void **)result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eb170
void NuHGobjEvalAnimBlend(NUHGOBJ_EVAL *object, NUANIM_LEGACY_HEADER *animation_a, f32 frame_a, NUANIM_LEGACY_HEADER *animation_b,
                          f32 frame_b, f32 blend, i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides, NUMTX *matrices) {
    NUVEC scales[256];
    NUHGOBJ_JOINT_OVERRIDE *joint_overrides[256];
    NUMTX local_matrix;
    NUANIM_TIME2 time_a;
    NUANIM_TIME2 time_b;
    NUANIM_LEGACY_CHUNK *chunk_a;
    NUANIM_LEGACY_CHUNK *chunk_b;
    u8 index;
    if (object->joint_count > ddmaxjoints) {
        ddmaxjoints = object->joint_count;
    }
    scales[255].x = 1.0f;
    scales[255].y = 1.0f;
    scales[255].z = 1.0f;
    NuAnimDataCalcTime(animation_a, frame_a, &time_a);
    chunk_a = animation_a->chunks[time_a.chunk];
    NuAnimDataCalcTime(animation_b, frame_b, &time_b);
    chunk_b = animation_b->chunks[time_b.chunk];
    if (override_count != 0) {
        memset(joint_overrides, 0, object->joint_count * sizeof(joint_overrides[0]));
        for (index = 0; index < override_count; ++index) {
            u8 override_index = overrides[index].joint_index;
            if (override_index < object->joint_override_map_count) {
                u8 joint_index = object->joint_override_map[override_index];
                if (joint_index != 0xff) {
                    joint_overrides[joint_index] = &overrides[index];
                }
            }
        }
    }
    for (index = 0; index < object->joint_count; ++index) {
        NUMTX *output = &matrices[index];
        NUHGOBJ_JOINT_OVERRIDE *joint_override = override_count != 0 ? joint_overrides[index] : NULL;
        NUMTX *local;
        if (chunk_a->curve_sets[index] != NULL && chunk_b->curve_sets[index] != NULL) {
            NuAnimCurveSetApplyBlendToJoint2(chunk_a->curve_sets[index], &time_a, chunk_b->curve_sets[index], &time_b, blend,
                                             &object->joints[index], &scales[index], &scales[object->joints[index].parent_index],
                                             &local_matrix, joint_override);
            local = &local_matrix;
        } else {
            local = &object->bind_matrices[index];
        }
        if (object->joints[index].parent_index == 0xff) {
            *output = *local;
        } else {
            NuMtxMulVU0(output, local, &matrices[object->joints[index].parent_index]);
        }
    }
}

#include "lb1/nu2api/nu3d/nucamera.h"
// GLOBAL: LEGOINDY 0x029f2310
extern NUVEC NuRndrDebRangeInv;
// GLOBAL: LEGOINDY 0x029f245c
extern NUVEC NuRndrDebRange;
// GLOBAL: LEGOINDY 0x029ee750
extern NUVEC NuRndrDebBase;
// GLOBAL: LEGOINDY 0x00978b70
extern NUVEC debris_box_corners[8];
// GLOBAL: LEGOINDY 0x029f3980
extern "C" NUCAMERA CameraMtx;
// GLOBAL: LEGOINDY 0x02a10670
extern NUMTX debris_box_camera_cache;
// GLOBAL: LEGOINDY 0x029ef2e4
extern i32 NuRndrStopUpdate;
// GLOBAL: LEGOINDY 0x00978324
extern i32 g_nuTexAnmUnk00978324;

// FUNCTION: LEGOINDY 0x006eb3a0
void SetUnk00978324(i32 v) {
    g_nuTexAnmUnk00978324 = v;
}

// FUNCTION: LEGOINDY 0x006eb3b0
i32 NuTexAnm_GetUnk00978324(void) {
    return g_nuTexAnmUnk00978324;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eb470
void NuRndrSetDebrisRange(NUVEC *base, NUVEC *range) {
    NuRndrDebBase = *base;
    NuRndrDebRange = *range;
    NuRndrDebRangeInv.x = 1.0f / NuRndrDebRange.x;
    NuRndrDebRangeInv.y = 1.0f / NuRndrDebRange.y;
    NuRndrDebRangeInv.z = 1.0f / NuRndrDebRange.z;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006eb4e0
void NuRndrSetDebBox(NUVEC *range) {
    NUVEC size;
    NUVEC corners[8];
    NUVEC minimum;
    NUVEC maximum;
    NUVEC base;
    i32 i;
    if (NuRndrStopUpdate == 0) {
        debris_box_camera_cache = CameraMtx.mtx;
    }
    size = *range;
    minimum.x = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m00) + debris_box_camera_cache.m30) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m10)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m20));
    maximum.x = minimum.x;
    minimum.y = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m01) + debris_box_camera_cache.m31) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m11)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m21));
    maximum.y = minimum.y;
    minimum.z = (f32)(((debris_box_corners[0].x * ((f64)size.x * debris_box_camera_cache.m02) + debris_box_camera_cache.m32) +
                       debris_box_corners[0].y * ((f64)size.y * debris_box_camera_cache.m12)) +
                      debris_box_corners[0].z * ((f64)size.z * debris_box_camera_cache.m22));
    maximum.z = minimum.z;
    for (i = 1; i < 8; ++i) {
        corners[i].x = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m00) + debris_box_camera_cache.m30) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m10)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m20));
        corners[i].y = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m01) + debris_box_camera_cache.m31) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m11)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m21));
        corners[i].z = (f32)(((debris_box_corners[i].x * ((f64)size.x * debris_box_camera_cache.m02) + debris_box_camera_cache.m32) +
                              debris_box_corners[i].y * ((f64)size.y * debris_box_camera_cache.m12)) +
                             debris_box_corners[i].z * ((f64)size.z * debris_box_camera_cache.m22));
        if (corners[i].x < minimum.x) {
            minimum.x = corners[i].x;
        }
        if (corners[i].y < minimum.y) {
            minimum.y = corners[i].y;
        }
        if (corners[i].z < minimum.z) {
            minimum.z = corners[i].z;
        }
        if (corners[i].x > maximum.x) {
            maximum.x = corners[i].x;
        }
        if (corners[i].y > maximum.y) {
            maximum.y = corners[i].y;
        }
        if (corners[i].z > maximum.z) {
            maximum.z = corners[i].z;
        }
    }
    base.x = (f32)((maximum.x + minimum.x) * 0.5 - size.x * 0.5);
    base.y = (f32)((maximum.y + minimum.y) * 0.5 - size.y * 0.5);
    base.z = (f32)((maximum.z + minimum.z) * 0.5 - size.z * 0.5);
    NuRndrDebBase = base;
    NuRndrDebRange = size;
    NuRndrDebRangeInv.x = 1.0f / size.x;
    NuRndrDebRangeInv.y = 1.0f / size.y;
    NuRndrDebRangeInv.z = 1.0f / size.z;
}

// GLOBAL: LEGOINDY 0x029f3bec
extern i32 g_nuRndrUnk029f3bec;

// FUNCTION: LEGOINDY 0x006eb7f0
extern "C" void NuRndrStartReflectionRender(i32 value) {
    g_nuRndrUnk029f3bec = value;
    g_nuRndrUnk029f3b7c = 1;
    RndrStateSetReflection(1);
}

// name is a Mac pairing hint (gapfill): verify
// from saga nu2api/nu3d/nurndr_plain.cpp
// FUNCTION: LEGOINDY 0x006eb810
extern "C" void NuRndrEndReflectionRender(void) {
    g_nuRndrUnk029f3b7c = 0;
    RndrStateSetReflection(0);
}

// GLOBAL: LEGOINDY 0x00ae05e4
extern f32 g_unk00ae05e4;

float NuRandFloatSeeded(unsigned int *seed);

extern "C" int NuWindRand(void);

f32 FUN_006d4930(i32 angle);
// GLOBAL: LEGOINDY 0x00978318
extern f32 global_windspeed;
// GLOBAL: LEGOINDY 0x00978314
extern f32 global_windscale;

// Not paired with a LIJ1 address: the functions here need it.
static __inline f32 Unk006eb900Phase(u32 seed) {
    return NuRandFloatSeeded(&seed) * 3.142f * 2.0;
}

// GLOBAL: LEGOINDY 0x029f3be4
extern i32 g_unk029f3be4;

// FUNCTION: LEGOINDY 0x006eb830
i32 Unk_006eb830(void) {
    return g_unk029f3be4;
}

// FUNCTION: LEGOINDY 0x006eb840
i32 Unk_006eb840(void) {
    return g_nuRndrUnk029f3bec;
}

// GLOBAL: LEGOINDY 0x029f3be8
extern i32 g_unk029f3be8;

// FUNCTION: LEGOINDY 0x006eb850
void Unk_006eb850(void) {
    g_unk029f3be8 = 1;
}

// FUNCTION: LEGOINDY 0x006eb860
void Unk_006eb860(void) {
    g_unk029f3be8 = 0;
}

// FUNCTION: LEGOINDY 0x006eb870
i32 Unk_006eb870(void) {
    return g_unk029f3be8;
}

// FUNCTION: LEGOINDY 0x006eb8c0
void Unk_006eb8c0(void) {
}

// FUNCTION: LEGOINDY 0x006eb8d0
i32 Unk_006eb8d0(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x006eb8e0
void Unk_006eb8e0(f32 wind_speed, f32 wind_scale) {
    global_windspeed = wind_speed;
    global_windscale = wind_scale;
}

// A scale of one in retail: without it each halved term is stored only once.
static const f32 kWindShearScale = 1.0f;

// FUNCTION: LEGOINDY 0x006eb900
static void WindShearComponentsPC(f32 *shear_x, f32 *shear_z, i32 wind_scale, i32 wind_speed) {
    f32 amplitude = (f32)(((f64)wind_scale / 65535.0) * global_windscale);
    f32 speed = (f32)(((f64)wind_speed / 65535.0) * global_windspeed);
    f32 random_phase = Unk006eb900Phase(wind_speed);
    f32 phase = (f32)(g_unk00ae05e4 * 30.0) * speed + random_phase;
    f32 sin_half = (f32)((f32)(FUN_006d4930((i32)(((f32)(phase * (f64)2.1f)) * 10430.3779296875)) * 0.5) * kWindShearScale);
    f64 sin_sum = sin_half + FUN_006d4930((i32)(phase * 10430.3779296875));
    *shear_x = (f32)((sin_sum + (f32)(FUN_006d4930((i32)(((f32)(phase * (f64)4.2f)) * 10430.3779296875)) * 0.25)) * amplitude);
    f32 cos_half = (f32)((f32)(FUN_006d4930(0x4000 - (i32)(((f32)(phase * (f64)2.3f)) * -10430.3779296875)) * 0.5) * kWindShearScale);
    f64 cos_sum = FUN_006d4930(0x4000 - (i32)(((f32)(phase * (f64)1.1f)) * -10430.3779296875)) + cos_half;
    *shear_z = (f32)((cos_sum + (f32)(FUN_006d4930(0x4000 - (i32)(((f32)(phase * (f64)4.4f)) * -10430.3779296875)) * 0.25)) * amplitude);
}

struct Blk8 {
    i32 v[8];
};

// GLOBAL: LEGOINDY 0x029f23a8
extern Blk8 g_unk029f23a8;
// GLOBAL: LEGOINDY 0x029f2798
extern i32 g_unk029f2798;
// GLOBAL: LEGOINDY 0x00b10670
extern i16 g_unk00b10670;
// GLOBAL: LEGOINDY 0x00b108e0
extern i32 g_unk00b108e0;

// FUNCTION: LEGOINDY 0x006eb880
i32 SetRndrBlock(Blk8 *src, i32 value) {
    g_unk029f23a8 = *src;
    g_unk029f2798 = value;
    g_rndr_state_global_id += 1;
    g_unk00b10670 += 1;
    g_unk00b108e0 = 0;
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ebac0
void WindShear(NUMTX *output, NUMTX *input, i32 wind_scale, i32 wind_speed) {
    f32 shear_x;
    f32 shear_z;
    WindShearComponentsPC(&shear_x, &shear_z, wind_scale, wind_speed);
    *output = *input;
    output->m10 = input->m00 * shear_x + input->m10 + input->m20 * shear_z;
    output->m11 = input->m01 * shear_x + input->m11 + input->m21 * shear_z;
    output->m12 = input->m02 * shear_x + input->m12 + input->m22 * shear_z;
    output->m13 = shear_x * input->m03 + input->m13 + shear_z * input->m23;
}

// GLOBAL: LEGOINDY 0x029f3be0
extern i32 g_unk029f3be0;
// GLOBAL: LEGOINDY 0x029f3bdc
extern i32 g_unk029f3bdc;

// FUNCTION: LEGOINDY 0x006ebb50
i32 Unk_006ebb50(void) {
    return g_unk029f3bdc;
}

// FUNCTION: LEGOINDY 0x006ebb60
void SetUnk029f3be0(i32 v) {
    g_unk029f3be0 = v;
}

extern "C" void NuVec4MtxTransformVU0(void *out, void *in, void *m);

struct Unk6ebc90Mtx {
    f32 t[3];
    f32 r[3][3];
};

// FUNCTION: LEGOINDY 0x006ebb70
void NuRndrCalcRandEllipsePos(f32 *out, void *vu0m, Unk6ebc90Mtx *m) {
    f32 v[3];
    f32 len;
    f32 inv;
    v[0] = (f32)(NuWindRand() - 32768.0);
    v[1] = (f32)(NuWindRand() - 32768.0);
    v[2] = (f32)(NuWindRand() - 32768.0);
    len = v[1] * v[1] + v[0] * v[0] + v[2] * v[2];
    inv = 1.0f / NuFsqrt(len);
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
    out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
    out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
    out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
    out[3] = 1.0f;
    NuVec4MtxTransformVU0(out, out, vu0m);
}

// FUNCTION: LEGOINDY 0x006ebc90
void NuRndrCalcRandCylinderPos(f32 *out, void *vu0m, Unk6ebc90Mtx *m) {
    f32 v[3];
    f32 len;
    f32 inv;
    v[0] = (f32)((NuWindRand() - 0x8000) * 3.0517578125e-05);
    v[1] = (f32)(NuWindRand() - 32768.0);
    v[2] = (f32)(NuWindRand() - 32768.0);
    len = v[1] * v[1] + v[2] * v[2];
    inv = 1.0f / NuFsqrt(len);
    v[1] *= inv;
    v[2] *= inv;
    out[0] = m->r[0][0] * v[0] + m->r[1][0] * v[1] + m->r[2][0] * v[2] + m->t[0];
    out[1] = m->r[0][1] * v[0] + m->r[1][1] * v[1] + m->r[2][1] * v[2] + m->t[1];
    out[2] = m->r[0][2] * v[0] + m->r[1][2] * v[1] + m->r[2][2] * v[2] + m->t[2];
    out[3] = 1.0f;
    NuVec4MtxTransformVU0(out, out, vu0m);
}

struct PC_HG_SHADOW_ELLIPSE { // size 0x30
    u8 pad00[4];
    i32 flags; // 0x04
    u8 pad08[0x30 - 8];
};

struct PC_HG_SHADOW_CYLINDER { // size 0x40
    u8 pad00[4];
    i32 flags; // 0x04
    u8 pad08[0x40 - 8];
};

struct PC_HG_SHADOW_GROUP { // size 0x10
    PC_HG_SHADOW_ELLIPSE *ellipses;
    PC_HG_SHADOW_CYLINDER *cylinders;
    u8 pad08[4];
    u8 ellipse_count;
    u8 cylinder_count;
    u8 pad0e;
    u8 joint_index;
};

// GLOBAL: LEGOINDY 0x00978bd0
extern i32 g_unk00978bd0; // saga: PCShadowSurfaceSamplingEnabled

i32 NuCameraClipTestExtents(NUVEC *mins, NUVEC *maxs, NUMTX *mtx, f32 r, i32 z);

// from saga-pc nu2api/nu3d_includes.cpp (NuHGobjRndrRandShadowSurfacePoints)
// FUNCTION: LEGOINDY 0x006ebda0
i32 FUN_006ebda0(NUHGOBJ_EVAL *object, NUMTX *world, NUMTX *joints, i32 count, NUVEC *positions, i32 exclusion_mask) {
    i32 i;
    i32 total;
    PC_HG_SHADOW_GROUP *group;
    i16 counts[256];
    i32 index;
    NUMTX combined;
    f32 point[4];

    if (g_unk00978bd0 == 0) {
        return 0;
    }
    if (NuCameraClipTestExtents(&object->bounds_min, &object->bounds_max, world, 0.0f, 0) == 0) {
        return 0;
    }
    group = object->shadow_groups;
    if (group != NULL && object->suppress_shadow_points == 0) {
        total = 0;
        for (; group->joint_index != 255; ++group) {
            for (i = 0; i < group->ellipse_count; ++i) {
                if ((group->ellipses[i].flags & 1) == 0) {
                    ++total;
                }
            }
            for (i = 0; i < group->cylinder_count; ++i) {
                if ((group->cylinders[i].flags & 1) == 0) {
                    ++total;
                }
            }
        }
        if (total == 0) {
            return 1;
        }
        for (i = 0; i < total; ++i) {
            counts[i] = 0;
        }
        for (i = 0; i < count; ++i) {
            ++counts[(NuWindRand() >> 8) % total];
        }
        index = 0;
        for (group = object->shadow_groups; group->joint_index != 255; ++group) {
            i32 matrix_ready;

            if (count == 0) {
                continue;
            }
            matrix_ready = 0;
            for (i = 0; i < group->ellipse_count; ++i) {
                i32 j;

                if (exclusion_mask != 0 && (group->ellipses[i].flags & exclusion_mask) != 0) {
                    continue;
                }
                if (counts[index] != 0) {
                    if (matrix_ready == 0) {
                        NuMtxMulVU0(&combined, &joints[group->joint_index], world);
                        matrix_ready = 1;
                    }
                    for (j = 0; j < counts[index]; ++j) {
                        NuRndrCalcRandEllipsePos(point, &combined, (Unk6ebc90Mtx *)&group->ellipses[i]);
                        --count;
                        positions[count] = *(NUVEC *)point;
                    }
                }
                ++index;
            }
            for (i = 0; i < group->cylinder_count; ++i) {
                i32 j;

                if (exclusion_mask != 0 && (group->ellipses[i].flags & exclusion_mask) != 0) {
                    continue;
                }
                if (counts[index] != 0) {
                    if (matrix_ready == 0) {
                        NuMtxMulVU0(&combined, &joints[group->joint_index], world);
                        matrix_ready = 1;
                    }
                    for (j = 0; j < counts[index]; ++j) {
                        NuRndrCalcRandCylinderPos(point, &combined, (Unk6ebc90Mtx *)&group->cylinders[i]);
                        --count;
                        positions[count] = *(NUVEC *)point;
                    }
                }
                ++index;
            }
        }
    }
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec120
void NuRndrAnglesZX(NUVEC *direction, NUVEC *angles) {
    NUVEC rotated;
    angles->x = NuAtan2D(direction->z, direction->y);
    NuVecRotateX(&rotated, direction, -(i32)angles->x);
    angles->z = -(f32)NuAtan2D(rotated.x, rotated.y);
}

struct Unk714980Block {
    u32 enabled; // 0x00
    u8 pad4[0x10 - 4];
    f32 f10;
    f32 f14;
    u8 pad18[0x24 - 0x18];
    f32 f24;
    u8 pad28[0x54 - 0x28];
};

// GLOBAL: LEGOINDY 0x029f2808
extern Unk714980Block g_unk029f2808;

// FUNCTION: LEGOINDY 0x006ec1a0
void Unk_006ec1a0(void) {
    if (g_unk029f2808.f14 == 0.0f || g_unk029f2808.f10 == 0.0f || g_unk029f2808.f24 == 1.0f) {
        g_unk029f2808.enabled = 0;
    }
}

struct Unk714a70Block {
    i32 enabled;
    f32 f4;
    f32 f8;
    f32 fc;
    i32 f10;
    i32 f14;
};

// GLOBAL: LEGOINDY 0x029f285c
extern Unk714a70Block g_unk029f285c;

// FUNCTION: LEGOINDY 0x006ec1f0
void Unk_006ec1f0(void) {
    if ((f32)g_unk029f285c.f10 == 0.0f || g_unk029f285c.f4 == 0.0f || g_unk029f285c.f8 == 0.0f) {
        g_unk029f285c.enabled = 0;
    }
}

#include "lb1/nu2api/numath/nuvec4.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NU_POST_SPEED_PARAMETERS { // size 0x8c
    i32 enabled;                          // 0x00
    NUMTX previous;                       // 0x04
    NUMTX current;                        // 0x44
    f32 frame_time;                       // 0x84
    f32 scale;                            // 0x88
} NU_POST_SPEED_PARAMETERS;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct NU_POST_DOF_PARAMETERS { // size 0x18
    i32 enabled;                        // 0x00
    f32 strength;                       // 0x04
    f32 near_distance;                  // 0x08
    f32 far_distance;                   // 0x0c
    i32 mode;                           // 0x10
    i32 bias;                           // 0x14
} NU_POST_DOF_PARAMETERS;

// TCS layout, from saga-pc legoapi/render/fx/game_deb.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct nurndrlibscene_s { // size 0x218
    i32 scene_id;                 // 0x000
    u32 clear_flags;              // 0x004
    u32 clear_flags_08;           // 0x008
    i32 bg_colour;                // 0x00c
    f32 clear_alpha;              // 0x010
    f32 viewport_x;               // 0x014
    f32 viewport_y;               // 0x018
    f32 calc_1c;                  // 0x01c
    f32 calc_20;                  // 0x020
    u32 render_frame_flags;       // 0x024
    u32 burnout_enabled;          // 0x028
    u8 burnout_intensity;         // 0x02c
    f32 burnout_flare;            // 0x030
    f32 burnout_threshold;        // 0x034
    i32 dyn_light_count;          // 0x038
    void *dyn_light_ptr;          // 0x03c
    f32 shadow_coefficients[3];   // 0x040
    u8 opaque_4c_58[0xc];         // 0x04c

    union { // size 0x54

        struct {                   // size 0x54
            u32 bloom_enabled;     // 0x058
            u8 opaque_5c_ac[0x50]; // 0x05c
        };

        BURN_PARAMETERS burnout_parameters;
    }; // 0x058

    NU_POST_DOF_PARAMETERS dof;          // 0x0ac
    u32 texture_blend_enabled;           // 0x0c4
    i32 texture_blend_arg0;              // 0x0c8
    i32 texture_blend_arg1;              // 0x0cc
    NUVEC4 texture_blend_parameters;     // 0x0d0
    u32 motion_params_set;               // 0x0e0
    u32 motion_effect_set;               // 0x0e4
    NUMTX motion_previous;               // 0x0e8
    NUMTX motion_current;                // 0x128
    f32 motion_scale;                    // 0x168
    f32 motion_maximum;                  // 0x16c
    f32 motion_falloff;                  // 0x170
    u32 accumulation_params_set;         // 0x174
    u32 accumulation_effect_set;         // 0x178
    i32 accumulation_frames;             // 0x17c
    f32 accumulation_mode;               // 0x180
    f32 accumulation_blend;              // 0x184
    i32 accumulation_speed_enabled;      // 0x188
    NU_POST_SPEED_PARAMETERS speed_blur; // 0x18c
} NURNDRLIBSCENE;

// GLOBAL: LEGOINDY 0x029f27b0
extern NURNDRLIBSCENE currentScene;

// name is a pairing hint (saga-pc twin)
// FUNCTION: LEGOINDY 0x006ec240
extern "C" void NuLightBurnoutEffect(i32 unused, f32 threshold, f32 intensity, f32 flare) {
    currentScene.burnout_enabled = 1;
    currentScene.burnout_intensity = intensity <= 2.0f ? (u8)(127.0 * intensity) : 255;
    currentScene.burnout_flare = flare;
    currentScene.burnout_threshold = threshold;
    currentScene.burnout_parameters.enabled = 1;
    currentScene.burnout_parameters.intensity_mode = 0;
    currentScene.burnout_parameters.source_available = 0;
    currentScene.burnout_parameters.start_angle = 0.0f;
    currentScene.burnout_parameters.min_intensity = 0.0f;
    currentScene.burnout_parameters.end_angle = 180.0f;
    currentScene.burnout_parameters.max_intensity = intensity;
    currentScene.burnout_parameters.intensity = 1.0f;
    currentScene.burnout_parameters.dispersion = flare;
    currentScene.burnout_parameters.fragment_glow = 0.0f;
    currentScene.burnout_parameters.threshold = threshold;
    if (intensity == 0.0f || threshold == 1.0f) {
        currentScene.burnout_parameters.enabled = 0;
    }
}

// FUNCTION: LEGOINDY 0x006ec330
void Unk_SetPostBlock(void *unused, Unk714980Block *src) {
    g_unk029f2808 = *src;
    if (g_unk029f2808.f14 == 0.0f || g_unk029f2808.f10 == 0.0f || g_unk029f2808.f24 == 1.0f) {
        g_unk029f2808.enabled = 0;
    }
}

// GLOBAL: LEGOINDY 0x029f3bf8
extern i32 g_unk029f3bf8;

// FUNCTION: LEGOINDY 0x006ec390
void Unk_006ec390(Unk714a70Block *src) {
    g_unk029f285c = *src;
    if ((f32)g_unk029f285c.f10 == 0.0f || g_unk029f285c.f4 == 0.0f || g_unk029f285c.f8 == 0.0f) {
        g_unk029f285c.enabled = 0;
    }
    if (g_unk029f3bf8 != 0) {
        g_unk029f285c.enabled = 0;
    }
}

// FUNCTION: LEGOINDY 0x006ec420
void Unk_SetFogParams(f32 a, f32 b, f32 c) {
    g_unk029f285c.f4 = a;
    g_unk029f285c.enabled = 1;
    g_unk029f285c.f14 = 0;
    g_unk029f285c.f8 = b;
    g_unk029f285c.f10 = 3;
    g_unk029f285c.fc = c;
    if (a == 0.0f || b == 0.0f) {
        g_unk029f285c.enabled = 0;
    }
    if (g_unk029f3bf8 != 0) {
        g_unk029f285c.enabled = 0;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec490
void Unk_006ec490(f32 near_distance, f32 far_distance) {
    f32 ratio = near_distance / (near_distance + far_distance);
    near_distance = (far_distance - near_distance) * ratio + near_distance;
    Unk_SetFogParams(1.0f, (far_distance * near_distance) / ((far_distance - near_distance) + far_distance), near_distance);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec4f0
void Unk_006ec4f0(f32 near_distance, f32 far_distance, f32 strength) {
    f32 ratio = near_distance / (near_distance + far_distance);
    near_distance = (far_distance - near_distance) * ratio + near_distance;
    Unk_SetFogParams(strength, (far_distance * near_distance) / ((far_distance - near_distance) + far_distance), near_distance);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec550
extern "C" void NuTextureBlendEffect(i32 arg0, i32 arg1, NUVEC4 *parameters) {
    currentScene.texture_blend_arg0 = arg0;
    currentScene.texture_blend_enabled = 1;
    currentScene.texture_blend_arg1 = arg1;
    currentScene.texture_blend_parameters = *parameters;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec5a0
extern "C" void NuCameraMotionBlurParams(const NUMTX *current) {
    currentScene.motion_params_set = 1;
    currentScene.motion_current = *current;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec5c0
extern "C" void NuCameraMotionBlurEffect(const NUMTX *previous, const NUMTX *current, f32 scale, f32 maximum, f32 falloff) {
    currentScene.motion_effect_set = 1;
    currentScene.motion_previous = *previous;
    currentScene.motion_current = *current;
    currentScene.motion_scale = scale;
    currentScene.motion_maximum = maximum;
    currentScene.motion_falloff = falloff;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec610
extern "C" void NuAccumulationMotionBlurParams(i32 frames, f32 blend, f32 mode) {
    currentScene.accumulation_blend = blend;
    currentScene.accumulation_params_set = 1;
    currentScene.accumulation_frames = frames;
    currentScene.accumulation_mode = mode;
}

// GLOBAL: LEGOINDY 0x029f3bb8
extern i32 g_unk029f3bb8;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec640
extern "C" void NuAccumulationMotionBlurEffect(i32 frames, f32 blend, f32 mode, i32 speed_enabled) {
    currentScene.accumulation_blend = blend;
    currentScene.accumulation_params_set = 1;
    currentScene.accumulation_effect_set = 1;
    currentScene.accumulation_frames = frames;
    currentScene.accumulation_mode = mode;
    currentScene.accumulation_speed_enabled = speed_enabled;
    g_unk029f3bb8 = 1;
}

// GLOBAL: LEGOINDY 0x00920808
extern int g_shadowMethod;
// GLOBAL: LEGOINDY 0x00920810
extern char g_shadowsEnabled;
// GLOBAL: LEGOINDY 0x00920814
extern int g_unk00920814;
// GLOBAL: LEGOINDY 0x029f27ec
extern int g_unk029f27ec;

// FUNCTION: LEGOINDY 0x006ec680
void UpdateShadowFlag(void) {
    if ((g_shadowMethod == 2 && g_shadowsEnabled) || g_unk00920814 == 2) {
        g_unk029f27ec = 1;
    } else {
        g_unk029f27ec = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec6c0
extern "C" void NuRndrSetShadowCoefficient(i32 index, f32 value) {
    switch (index) {
        case 0:
            currentScene.shadow_coefficients[0] = value;
            break;
        case 1:
            currentScene.shadow_coefficients[1] = value;
            break;
        case 2:
            currentScene.shadow_coefficients[2] = value;
            break;
        default:
            AnimationDiagnosticNoOp();
            break;
    }
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec700
extern "C" void NuDynamicLightingGetParameterfv(i32 parameter, f32 *out) {
    switch (parameter) {
        case 0:
            *out = currentScene.shadow_coefficients[0];
            break;
        case 1:
            *out = currentScene.shadow_coefficients[1];
            break;
        case 2:
            *out = currentScene.shadow_coefficients[2];
            break;
        default:
            AnimationDiagnosticNoOp();
            break;
    }
}

struct Unk6ec740Params {
    f32 v[7];
    i32 f1c;
    i32 enabled; // 0x20
};

// GLOBAL: LEGOINDY 0x0097832c
extern i32 g_unk0097832c;
// GLOBAL: LEGOINDY 0x029f29c8
extern Unk6ec740Params g_unk029f29c8;

// FUNCTION: LEGOINDY 0x006ec740
void Unk_006ec740(Unk6ec740Params *p) {
    if (g_unk0097832c) {
        bool neutral = false;
        if (p->enabled && p->v[0] == 1.0f && p->v[1] == 1.0f && p->v[2] == 1.0f && p->v[3] == 1.0f && p->v[4] == 0.5f && p->v[5] == 0.5f &&
            p->v[6] == 0.5f) {
            neutral = true;
        }
        g_unk029f29c8 = *p;
        if (neutral) {
            g_unk029f29c8.enabled = 0;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec7d0
void NuLightSpeedBlurOldCameraPos(NUMTX *camera) {
    NU_POST_SPEED_PARAMETERS *parameters = &currentScene.speed_blur;
    parameters->current = *camera;
    NuMtxInv(&parameters->current, &parameters->current);
}

// GLOBAL: LEGOINDY 0x029f29ec
extern i32 g_unk029f29ec;

struct Unklb1x_714_e50Params {
    i32 v[7];
};

extern i32 g_unklb1x029f2d84;

// FUNCTION: LEGOINDY 0x006ec800
void SetUnk029f29ec(i32 v) {
    g_unk029f29ec = v;
}

extern i32 g_unk029f27b8;
extern f32 g_unk029f27f0;
// GLOBAL: LEGOINDY 0x029f27d4
extern i32 g_unk029f27d4;
extern i32 g_unk029f27d8;
// GLOBAL: LEGOINDY 0x029f27ec
extern i32 g_unk029f27ec;
extern i32 g_unklb1x029f2b7c;
extern i32 g_unklb1x029f2b80;
extern i32 g_unklb1x029f2b84;
extern i32 g_unk029f2874;
extern i32 g_unk029f2894;
extern i32 g_unk029f2890;
extern i32 g_unk029f2928;
extern i32 g_unk029f2924;
extern i32 g_unk029f293c;
extern i32 g_unk029f29e8;
extern i32 g_unklb1x029f2d84;
// GLOBAL: LEGOINDY 0x029f29ec
extern i32 g_unk029f29ec;
extern i32 g_unklb1x029f2b30;

// Not paired with a LIJ1 address: the functions here need it.
i32 FUN_006eb3c0(void) {
    g_unk029f27b8 = 0;
    g_unk029f27f0 = 0.0f;
    g_unk029f27b4 = 0;
    g_unk029f27d4 = 0;
    g_unk029f27d8 = 0;
    *(i32 *)&g_unk029f2808 = 0;
    g_unk029f27e8 = 0;
    g_unk029f27ec = 0;
    g_unklb1x029f2b7c = 0;
    g_unklb1x029f2b80 = 0;
    g_unklb1x029f2b84 = 0;
    *(i32 *)&g_unk029f285c = 0;
    g_unk029f2874 = 0;
    g_unk029f2894 = 0;
    g_unk029f2890 = 0;
    g_unk029f2928 = 0;
    g_unk029f2924 = 0;
    g_unk029f293c = 0;
    g_unk029f29e8 = 0;
    g_unklb1x029f2d84 = 0;
    g_unk029f29ec = 0;
    g_unklb1x029f2b30 = -1;
    return 1;
}

// FUNCTION: LEGOINDY 0x006eb440
i32 NuRndrBeginScene(i32) {
    return FUN_006eb3c0();
}

// FUNCTION: LEGOINDY 0x006eb450
i32 FUN_006eb450(i32, i32, i32) {
    return FUN_006eb3c0();
}

// FUNCTION: LEGOINDY 0x006eb460
void Unk_006eb460(void) {
    g_unk029f27d4 = 1;
}

// GLOBAL: LEGOINDY 0x00978320
extern i32 g_unk00978320;

// FUNCTION: LEGOINDY 0x006ec810
void Unk_006ec810(i32 value) {
    g_unk00978320 = value;
}

// GLOBAL: LEGOINDY 0x029f3bd8
extern f32 g_unk029f3bd8;

// FUNCTION: LEGOINDY 0x006ec820
void Unk_006ec820(f32 value) {
    g_unk029f3bd8 = value;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec830
extern "C" f32 NuCeilf(f32 value) {
    f32 result = (i32)value;
    if (result < value) {
        result += 1.0f;
    }
    return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOINDY 0x006ec870
extern "C" f32 NuRndrClampf(f32 value, f32 minimum, f32 maximum) {
    return value < minimum ? minimum : (value > maximum ? maximum : value);
}

struct Unk714f20Cam {
    char pad0[0x40];
    u32 flags;
    char pad44[0x268 - 0x44];
    u8 lightBits;
};

struct Unk714f20Col {
    u32 r, g, b;
    f32 a;
};

struct Unklb1x_714_f20Light {
    i32 type;
    u8 active;
    char pad5[0x1b];
    Unk714f20Col col;
    char pad30[0x10];
    f32 nearDist;
    f32 farDist;
    char pad48[0x9c - 0x48];
    f32 pos[3];
    f32 spot;
    char padac[0xe4 - 0xac];
    numtx_s mtx;
};

struct Unklb1x_714_f20Vec {
    f32 x, y, z, w;
};

struct Unklb1x_714_f20Spot {
    Unklb1x_714_f20Vec pos;
    Unk714f20Col col;
    f32 extra[4];
    numtx_s mtx;
};

struct Unk714f20Buf {
    Unklb1x_714_f20Vec pointPos[4];
    Unk714f20Col pointCol[4];
    f32 pointExtra[4];
    Unklb1x_714_f20Spot spot;
};

// from lb1 nu2api/nu3d/nuanim_gen.cpp
// FUNCTION: LEGOINDY 0x006ecad0
static void OctreeSetClipResults(u8 *results, i32 *instances, i32 clip, i32 count) {
    i32 i;
    for (i = 0; i < count; ++i) {
        i32 instance = instances[i];
        results[instance >> 2] |= (u8)(clip << ((instance & 3) * 2));
    }
}

void Unk_InlineUser_006ecad0(u8 *results, i32 *instances, i32 clip, i32 count) {
    OctreeSetClipResults(results, instances, clip, count);
}
