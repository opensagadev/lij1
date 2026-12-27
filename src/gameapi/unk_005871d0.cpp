// gameapi/unk_005871d0.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/gameapi/gameapi_types.h"
#include <new>
#include <string.h>

#pragma optimize("", off)
#pragma optimize("", on)
// GLOBAL: LEGOINDY 0x00a31e90
extern char *g_unk00a31e90;

void FUN_00581b30(char *light);
extern ChainOwnerB *g_unk02a1220c;
extern char g_unk02a121ff;
extern i32 nuvec_zero[3];

struct RtlFoglb1x0058f540 {
    f32 start;
    f32 end;
    u32 colour;
    i32 low_quality_density;
    i32 low_quality_colour;
    i32 type;
    u8 depth_of_field_fstop;
    char pad19[0x1c - 0x19];
    f32 radius;
    i32 position[3];
    f32 density;
    f32 start_psp;
    f32 end_psp;
    u8 led_file;
    char pad39[0x3c - 0x39];
    f32 density_wii;
    f32 f40;
    f32 f44;
    char pad48[0x4c - 0x48];
};

struct RtlSetlb1x0058f540 {
    char pad0[0x4604];
    RtlFoglb1x0058f540 fog[32];
};

// Not paired with a LIJ1 address: the functions here need it.
static __forceinline RtlFoglb1x0058f540 *fogAlloc0058f540() {
    i32 slot = g_unk02a121ff;
    if (g_unk009324bc[slot] == 0) {
        g_unk009324bc[slot] = g_unk02a1220c->Alloc(0x6fac, 1, (i32) "c:\\projects\\indy_branch\\gameapi\\rtl\\rtleditor.cpp", 0x16d);
        *(i32 *)(g_unk009324bc[slot] + 0x4f84) = 0;
    }
    g_unk00a31e90 = g_unk009324bc[slot];
    if (g_unk00a31e90 != 0) {
        for (i32 i = 0; i < 32; ++i) {
            if (((RtlSetlb1x0058f540 *)g_unk00a31e90)->fog[i].type == 0) {
                return &((RtlSetlb1x0058f540 *)g_unk00a31e90)->fog[i];
            }
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00585560
void __stdcall FUN_00585560(char *light, int unused) {
    char *p = g_unk009324bc[light[0x38]];
    g_unk00a31e90 = p;
    if (p) {
        FUN_00581b30(light);
    }
}

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00585590
u32 HashStringFNV(const char *s) {
    u32 h = 0x811c9dc5;
    const u32 prime = 0x199933;
    while (*s) {
        h ^= *s;
        h *= prime;
        s++;
    }
    return h;
}

#pragma optimize("", on)

struct Unk0058f760Entry {
    i32 a;
    i32 b;
};

// GLOBAL: LEGOINDY 0x00a31fc0
extern Unk0058f760Entry g_unk00a31fc0[];

#pragma optimize("", off)

i32 Unk_00585e80(void);

i32 NuStreamProcessManager_Initialize(u32 a);

// FUNCTION: LEGOINDY 0x005855e0
void StreamProcessInit(u32 a) {
    NuStreamProcessManager_Initialize(a);
}

// FUNCTION: LEGOINDY 0x00585600
i32 CallUnk_00585e80(void) {
    return Unk_00585e80();
}

// GLOBAL: LEGOINDY 0x00a31f10
extern u32 g_unk00a31f10;
// GLOBAL: LEGOINDY 0x00a32044
extern u32 g_unk00a32044;

// FUNCTION: LEGOINDY 0x00585610
Unk0058f760Entry *Unk_00585610(i32 key) {
    for (u32 i = 0; i < g_unk00a32044; i++) {
        u32 idx = (g_unk00a31f10 + i) % g_unk00a32044;
        if (key == g_unk00a31fc0[idx].a) {
            g_unk00a31f10 = idx;
            return &g_unk00a31fc0[idx];
        }
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00585680
Unk0058f760Entry *Unk_00585680(i32 index) {
    do {
    } while (0);
    return &g_unk00a31fc0[index];
}

#pragma optimize("", on)

struct Unk00585720Obj {
    char pad[0xb4];
    char fb4;
    char *GetB4Addr();
    i32 DerefB4();
    i32 IsB4NotThree();
    void SetB4(i32 v);
};

#pragma optimize("", off)

struct Unk005856a0Obj {
    char pad[0x5b4];
    Unk005856a0Obj *next;
};
struct Unk00586570Obj;
// GLOBAL: LEGOINDY 0x00a8e858
extern Unk00586570Obj *g_unk00a8e858;
// GLOBAL: LEGOINDY 0x00a8e85c
extern Unk005856a0Obj *g_unk00a8e85c;

// FUNCTION: LEGOINDY 0x005856a0
void Unk_005856a0(Unk005856a0Obj *obj) {
    if (g_unk00a8e858 == 0) {
        g_unk00a8e85c = obj;
        g_unk00a8e858 = (Unk00586570Obj *)g_unk00a8e85c;
    } else {
        g_unk00a8e85c->next = obj;
        g_unk00a8e85c = obj;
    }
    ((Unk00585720Obj *)obj)->SetB4(4);
    obj->next = 0;
}

// FUNCTION: LEGOINDY 0x00585700
void Unk00585720Obj::SetB4(i32 v) {
    *(i32 *)GetB4Addr() = v;
}

// FUNCTION: LEGOINDY 0x00585720
char *Unk00585720Obj::GetB4Addr() {
    return &fb4;
}

#pragma optimize("", on)
// GLOBAL: LEGOINDY 0x00a8e850
extern i32 g_unk00a8e850;

#pragma optimize("", off)

struct Unk005859d0Obj {
    i32 f0;
    Unk00585720Obj *obj;
    i32 Compare(i32 value, u8 invert);
};

i32 Unk_005858c0(void);

i32 *Unk_005858d0(void);
// GLOBAL: LEGOINDY 0x00a8e860
extern unsigned __int64 g_unk00a8e860;

extern "C" int printf(const char *fmt, ...);

// FUNCTION: LEGOINDY 0x005857c0
void DebugPrintJobStatuses(void) {
    // /Od assigns stack slots by name: keep these names.
    i32 a, n, active, b, idle;
    a = 0;
    b = 0;
    active = 0;
    idle = 0;
    n = 0;
    for (u32 index = 0; index < 0x100; index++) {
        a += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[index].Compare(0, 0);
        b += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[index].Compare(1, 0);
        active += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[index].Compare(2, 0);
        idle += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[index].Compare(3, 0);
    }
    n = a + b + active + idle + n;
    Unk_005858d0();
    printf("[%u] Jobs: not submitted [%u] waiting [%u] running [%u] finished "
           "[%u] total [%u] (%u wait-cycles)\n",
           Unk_005858c0(), a, b, active, idle, n, (i32)g_unk00a8e860);
}

// FUNCTION: LEGOINDY 0x005858c0
i32 Unk_005858c0(void) {
    return g_unk00a8e850;
}

#pragma optimize("", on)
// GLOBAL: LEGOINDY 0x00a32048
extern i32 g_unk00a32048;

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x005858d0
i32 *Unk_005858d0(void) {
    return &g_unk00a32048;
}

#pragma optimize("", on)

struct Unk00585ac0Obj {
    i32 f0;
    i32 f4;
    i32 GetF4();
};

#pragma optimize("", off)

struct Unk005868b0Obj {
    void Call();
};

struct Unk00585990Obj {
    i32 f0;
    Unk005868b0Obj *p;
    void Set(i32 a, Unk005868b0Obj *b);
};

// FUNCTION: LEGOINDY 0x005858e0
i32 Unk_005858e0(i32 value, u8 invert) {
    i32 sum = 0;
    for (u32 i = 0; i < 0x100; i++) {
        sum += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[i].Compare(value, invert);
    }
    return sum;
}
struct Unk005865d0Obj;

Unk00586570Obj *Unk00585930(void);

struct Unk005865d0Obj {
    char pad0[0x9c];
    u8 f9c;
    char pad9d[7];
    i32 fa4;
    i32 fa8;
    char pad_ac[4];
    i32 fb0;
    char pad_b4[0x5b8 - 0xb4];
    Unk0058f760Entry *f5b8;
    u8 f5bc;
    void Select(i32 key);
    void SelectFirst();
};

// FUNCTION: LEGOINDY 0x00585970
Unk00586570Obj *Unk00585970(i32 key) {
    Unk00586570Obj *o = Unk00585930();
    ((Unk005865d0Obj *)o)->Select(key);
    return o;
}

// FUNCTION: LEGOINDY 0x00585990
void Unk00585990Obj::Set(i32 a, Unk005868b0Obj *b) {
    if (p) {
        p->Call();
    }
    f0 = a;
    p = b;
}

// FUNCTION: LEGOINDY 0x005859d0
i32 Unk005859d0Obj::Compare(i32 value, u8 invert) {
    i32 result = 0;
    if (obj == 0) {
        return 0;
    }
    bool equal = obj->DerefB4() == value;
    if (invert) {
        equal = !equal;
    }
    result = equal;
    return result;
}

// FUNCTION: LEGOINDY 0x00585a30
i32 Unk00585720Obj::DerefB4() {
    return *(i32 *)GetB4Addr();
}

void Unk00585ae0(Unk00585720Obj *obj);

// FUNCTION: LEGOINDY 0x00585a50
void Unk_00585a50(i32 id) {
    Unk00585720Obj *obj = 0;
    for (u32 i = 0; i < 0x100; i++) {
        Unk00585ac0Obj *entry = (Unk00585ac0Obj *)&((Unk0058f760Entry *)Unk_005858d0())[i].b;
        obj = (Unk00585720Obj *)entry->GetF4();
        if (obj && *(i32 *)obj == id) {
            break;
        }
        obj = 0;
    }
    Unk00585ae0(obj);
}

// FUNCTION: LEGOINDY 0x00585ac0
i32 Unk00585ac0Obj::GetF4() {
    return f4;
}

#pragma optimize("", on)

struct Unk00585c00Obj {
    char pad[0x5b8];
    i32 f5b8;
    i32 GetF5b8();
};

#pragma optimize("", off)

void Unk_00586220(i32 a);
// GLOBAL: LEGOINDY 0x00a8e860
extern unsigned __int64 g_unk00a8e860;

// FUNCTION: LEGOINDY 0x00585ae0
void Unk00585ae0(Unk00585720Obj *obj) {
    while (obj && obj->IsB4NotThree()) {
        Unk_00586220(1);
        g_unk00a8e860++;
    }
}

// FUNCTION: LEGOINDY 0x00585b20
i32 Unk00585720Obj::IsB4NotThree() {
    return DerefB4() != 3;
}

// FUNCTION: LEGOINDY 0x00585b40
void Unk_00585b40(void) {
    Unk00585720Obj *obj;
    Unk00585ac0Obj *entry;
    u32 i;
    for (i = 0; i < 0x100; i++) {
        entry = (Unk00585ac0Obj *)&((Unk0058f760Entry *)Unk_005858d0())[i].b;
        obj = (Unk00585720Obj *)entry->GetF4();
        Unk00585ae0(obj);
    }
}

// FUNCTION: LEGOINDY 0x00585b90
void Unk_00585b90(i32 id) {
    Unk00585720Obj *obj;
    Unk00585ac0Obj *entry;
    u32 i;
    for (i = 0; i < 0x100; i++) {
        entry = (Unk00585ac0Obj *)&((Unk0058f760Entry *)Unk_005858d0())[i].b;
        obj = (Unk00585720Obj *)entry->GetF4();
        if (obj && *(i32 *)((Unk00585c00Obj *)obj)->GetF5b8() == id && obj->IsB4NotThree()) {
            Unk00585ae0(obj);
        }
    }
}

// FUNCTION: LEGOINDY 0x00585c00
i32 Unk00585c00Obj::GetF5b8() {
    return f5b8;
}

#pragma optimize("", on)
// GLOBAL: LEGOINDY 0x00a32040
extern u8 g_unk00a32040;

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00585c20
void Unk_00585c20(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

// FUNCTION: LEGOINDY 0x00585cc0
u32 Unk_00585cc0(void) {
    return g_unk00a32040;
}

#pragma optimize("", on)

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00585cd0
i32 Unk_00585cd0(const char *name, i32 value) {
    do {
    } while (0);
    g_unk00a31fc0[g_unk00a32044].a = HashStringFNV(name);
    g_unk00a31fc0[g_unk00a32044].b = value;
    g_unk00a32044++;
    return 0;
}

struct Unk00585dd0Obj {
    i32 cs;
    char pad0[0x804 - 4];
    u32 f804;
    char pad1[0x5c808 - 0x808];
    u32 f5c808;
    u32 f5c80c;
    char pad2[8];
    u32 f5c818;
    u32 f5c81c;
    u32 f5c820;
    i32 Init();
};

struct Unk00586570Obj {
    char pad0[4];
    u8 f4;
    u8 f5;
    char pad6[2];
    void *f8;
    char padc[0x9c - 0xc];
    u8 f9c;
    char pad9d[0xac - 0x9d];
    i32 fac;
    char padb0[0x5b4 - 0xb0];
    i32 f5b4;
    i32 f5b8;
    u8 f5bc;
    void Init();
    void Reset();
    Unk00586570Obj();
};

struct Unk00585740Obj {
    char pad0[0x5c810];
    i32 f5c810;
    i32 f5c814;
    void Init();
};

// GLOBAL: LEGOINDY 0x00a32048
extern i32 g_unk00a32048;
// GLOBAL: LEGOINDY 0x00a8e878
extern u32 g_unk00a8e878;
// GLOBAL: LEGOINDY 0x00a8e86c
extern u32 g_unk00a8e86c[];
// GLOBAL: LEGOINDY 0x00a8e87c
extern u32 g_unk00a8e87c;
extern u32(__stdcall *g_unk02a17950)(void *, i32, i32, void *);

void Unk_00585c50(i32 *arg);

i32 NuThreadCreate(void *func, void *param, i32 priority);

// FUNCTION: LEGOINDY 0x00585d20
i32 NuStreamProcessManager_Initialize(u32 count) {
    do {
    } while (0);
    do {
    } while (0);
    if (g_unk00a32040) {
        return 0;
    }
    ((Unk00585dd0Obj *)&g_unk00a32048)->Init();
    ((Unk00585740Obj *)&g_unk00a32048)->Init();
    g_unk00a32040 = 1;
    g_unk00a8e878 = count;
    for (u32 i = 0; i < count; i++) {
        g_unk00a8e86c[i] = NuThreadCreate((void *)Unk_00585c50, &g_unk00a8e86c[i], 1);
    }
    g_unk00a8e87c = g_unk02a17950(0, 0, 8, 0);
    printf("Initialized NuStreamProcessManager [%ukB]", 0x172);
    return 0;
}

// FUNCTION: LEGOINDY 0x00585dd0
i32 Unk00585dd0Obj::Init() {
    cs = NuThreadCreateCriticalSection();
    f804 = 0;
    f5c820 = 0;
    for (u32 i = 0; i < 0xff; i++) {
        ((Unk00585990Obj *)((char *)this + i * 8 + 4))->Set(1, 0);
    }
    ((Unk00585990Obj *)((char *)this + 0x7fc))->Set(2, 0);
    f5c808 = 0;
    f5c80c = 0;
    *(u64 *)&f5c818 = 0;
    return 0;
}

// FUNCTION: LEGOINDY 0x00585e80
i32 Unk_00585e80(void) {
    g_unk00a32040 = 0;
    return 0;
}

#pragma optimize("", on)

struct Unk00585fb0Obj {
    i32 first;
    i32 GetFirst();
};

#pragma optimize("", off)

struct Unk00585e90Obj {
    char pad0[0x804];
    u32 f804;
    char pad1[0x5c820 - 0x808];
    u32 f5c820;
    void Drain();
    i32 Step();
};

// FUNCTION: LEGOINDY 0x00585e90
void Unk00585e90Obj::Drain() {
    for (u32 i = f804; i != f5c820; i = (i + 1) % 0x100) {
        Unk00585ac0Obj *e = &((Unk00585ac0Obj *)((char *)Unk_005858d0() + 4))[i];
        Unk00585720Obj *o = (Unk00585720Obj *)e->GetF4();
        Unk00585ae0(o);
    }
}

// FUNCTION: LEGOINDY 0x00585f00
i32 Unk00585e90Obj::Step() {
    Unk00585fb0Obj *e = (Unk00585fb0Obj *)((char *)this + f5c820 * 8 + 4);
    switch (e->GetFirst()) {
        case 1:
            return 0;
        case 2:
            f5c820 = 0;
            return 1;
        case 3:
            Drain();
            f5c820 = f5c820 + 1;
            return 1;
        case 4:
            f5c820 = f5c820 + 1;
            return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00585fb0
i32 Unk00585fb0Obj::GetFirst() {
    return first;
}

#pragma optimize("", on)
// GLOBAL: LEGOINDY 0x00a8e87c
extern u32 g_unk00a8e87c;
extern void(__stdcall *g_unk02a17954)(u32, i32, i32);

#pragma optimize("", off)
// GLOBAL: LEGOINDY 0x00a8e868
extern i32 g_unk00a8e868;

// FUNCTION: LEGOINDY 0x00585fc0
i32 Unk_00585fc0(i32 *out) {
    i32 claimed = 0;
    *out = 0;
    Unk00585fb0Obj *cur;
    NuThreadCriticalSectionBegin(*Unk_005858d0());
    while (((Unk00585e90Obj *)Unk_005858d0())->Step()) {
    }
    cur = (Unk00585fb0Obj *)((char *)Unk_005858d0() + ((Unk00585e90Obj *)Unk_005858d0())->f5c820 * 8 + 4);
    if (cur->GetFirst() == 0) {
        *out = ((Unk00585ac0Obj *)cur)->GetF4();
        g_unk00a8e868 = g_unk00a8e868 + 1;
        claimed = 1;
    }
    NuThreadCriticalSectionEnd(*Unk_005858d0());
    return claimed;
}

struct Unk00586060Obj {
    i32 cs;
    char pad0[0x804 - 4];
    u32 f804;
    char pad1[0x5c824 - 0x808];
    i32 threads[3];
    u32 f5c830;
    i32 Fn(i32 a, Unk005868b0Obj *b);
};

// FUNCTION: LEGOINDY 0x00586060
i32 Unk00586060Obj::Fn(i32 a, Unk005868b0Obj *b) {
    u32 idx;
    idx = f804;
    f804 = f804 + 1;
    if (f804 == 0xff) {
        f804 = 0;
    }
    if (((Unk005859d0Obj *)((char *)this + f804 * 8 + 4))->Compare(3, 1)) {
        NuThreadCriticalSectionEnd(cs);
        Unk00585ae0((Unk00585720Obj *)((Unk00585ac0Obj *)((char *)this + f804 * 8 + 4))->GetF4());
        NuThreadCriticalSectionBegin(cs);
    }
    ((Unk00585990Obj *)((char *)this + idx * 8 + 4))->Set(a, b);
    ((Unk00585990Obj *)((char *)this + f804 * 8 + 4))->Set(1, 0);
    for (u32 i = 0; i < f5c830; i++) {
        NuThreadSignalSend(threads[i]);
    }
    NuThreadCriticalSectionEnd(cs);
    return 0;
}

// FUNCTION: LEGOINDY 0x00586180
i32 Unk_00586180(Unk00585720Obj *p) {
    *(i32 *)p = *(i32 *)((char *)Unk_005858d0() + 0x5c808);
    p->SetB4(1);
    (*(i32 *)((char *)Unk_005858d0() + 0x5c808))++;
    ((Unk00586060Obj *)Unk_005858d0())->Fn(0, (Unk005868b0Obj *)p);
    return *(i32 *)p;
}

// FUNCTION: LEGOINDY 0x005861e0
i32 Unk_005861e0(void) {
    return ((Unk00586060Obj *)Unk_005858d0())->Fn(3, 0);
}

// FUNCTION: LEGOINDY 0x00586200
void Unk_00586200(void) {
    g_unk02a17954(g_unk00a8e87c, 1, 0);
}

#pragma optimize("", on)
extern void(__stdcall *g_unk02a17918)(u32, i32);

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586220
void Unk_00586220(i32 a) {
    g_unk02a17918(g_unk00a8e87c, a);
}

#pragma optimize("", on)

extern "C" int sprintf(char *dst, const char *fmt, ...);

extern "C" u32 strlen(const char *s);
#pragma intrinsic(strlen)

void Unk_00586470(char *);

struct Unk00590320Block {
    u32 w[128];
};

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586240
void NuStreamProcessManager_DebugPrintCommandList(void) {
    // /Od assigns stack slots by name: keep these names.
    u32 headId;
    i32 sentCount;
    i32 size_;
    char page_[0x200];
    char logLen[0x2800];

    logLen[0] = 0;
    headId = ((Unk00585e90Obj *)Unk_005858d0())->f5c820;
    for (u32 y = 0; y < 0x100; y++) {
        Unk00585ac0Obj *commandLen = (Unk00585ac0Obj *)((char *)Unk_005858d0() + y * 8 + 4);
        i32 refs_;
        i32 secondEnd;
        if (y == headId) {
            if (commandLen->GetF4() != 0) {
                refs_ = ((Unk00585720Obj *)commandLen->GetF4())->DerefB4();
            } else {
                refs_ = 0;
            }
            sprintf(logLen, "%s%u*%u|", logLen, ((Unk00585fb0Obj *)commandLen)->GetFirst(), refs_);
        } else {
            if (commandLen->GetF4() != 0) {
                secondEnd = ((Unk00585720Obj *)commandLen->GetF4())->DerefB4();
            } else {
                secondEnd = 0;
            }
            sprintf(logLen, "%s%u:%u|", logLen, ((Unk00585fb0Obj *)commandLen)->GetFirst(), secondEnd);
        }
    }
    Unk_005858d0();
    sprintf(logLen, "%s[%u - pc: %u na: %u]\n", logLen, Unk_005858e0(2, 0), headId, ((Unk00586060Obj *)Unk_005858d0())->f804);
    size_ = strlen(logLen);
    sentCount = 0;
    while (size_ > 0) {
        *(Unk00590320Block *)page_ = *(Unk00590320Block *)(logLen + sentCount);
        page_[0x1ff] = 0;
        Unk_00586470(page_);
        sentCount += 0x200;
    }
}

// FUNCTION: LEGOINDY 0x00586470
void Unk_00586470(char *) {
}

#pragma optimize("", on)

struct Unk00586500Obj {
    i32 f0;
    i32 f4;
    Unk00586500Obj();
};

struct Unk5864b0 {
    int pad0;
    Unk00586500Obj a[0x100];
    int pad804;
    Unk00586570Obj b[0x100];
    Unk5864b0();
};

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586480
void Unk_00586480(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

// Built without inlining: the arrays go through the compiler's helper.
#pragma inline_depth(0)

// FUNCTION: LEGOINDY 0x005864b0
Unk5864b0::Unk5864b0() {
}

#pragma inline_depth()
#pragma optimize("", on)

struct Unk00586710Obj {
    i32 f0;
    i32 f4;
    i32 f8;
    i32 *GetF8Addr();
};

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586500
Unk00586500Obj::Unk00586500Obj() {
    f0 = 1;
    f4 = 0;
}

// FUNCTION: LEGOINDY 0x00586530
void Unk00586570Obj::Init() {
    Reset();
    f5b8 = 0;
    f5bc = 0;
    f8 = (char *)this + 0x134;
}

// FUNCTION: LEGOINDY 0x00585740
void Unk00585740Obj::Init() {
    f5c810 = 0;
    f5c814 = 0;
    for (u32 i = 0; i < 0x100; i++) {
        ((Unk00586570Obj *)((char *)this + 0x808 + i * 0x5c0))->Init();
        Unk_005856a0((Unk005856a0Obj *)((char *)this + 0x808 + i * 0x5c0));
    }
}

// GLOBAL: LEGOINDY 0x00a32048
extern i32 g_unk00a32048;
// GLOBAL: LEGOINDY 0x00a8e858
extern Unk00586570Obj *g_unk00a8e858;

// FUNCTION: LEGOINDY 0x00585930
Unk00586570Obj *Unk00585930(void) {
    Unk00586570Obj *o = 0;
    NuThreadCriticalSectionBegin(g_unk00a32048);
    o = g_unk00a8e858;
    g_unk00a8e858 = (Unk00586570Obj *)o->f5b4;
    o->Reset();
    return o;
}

// FUNCTION: LEGOINDY 0x00586570
void Unk00586570Obj::Reset() {
    f9c = 0;
    f4 = 0;
    f5 = 0;
    fac = 0;
}

struct Unk00586730Obj {
    u8 pad[5];
    u8 f5;
    u32 GetF5();
};

struct Unk00586670W {
    i32 v;
};

struct Unk00590750Ent {
    Unk00586670W f0;
    i32 pad4;
    i32 f8;
    char padc[0xc];
    Unk00586670W f18;
};

// FUNCTION: LEGOINDY 0x005865a0
void Unk005865d0Obj::SelectFirst() {
    f9c = 1;
    Select(*(i32 *)Unk_00585680(0));
}

// FUNCTION: LEGOINDY 0x005865d0
void Unk005865d0Obj::Select(i32 key) {
    f5bc = (f5b8 && f5b8->a == key) ? 1 : 0;
    if (!f5bc) {
        f5b8 = Unk_00585610(key);
        do {
        } while (0);
    }
    fa8 = 0;
    fb0 = 0;
    fa4 = 0x40000;
}

// FUNCTION: LEGOINDY 0x00586670
u32 Unk00586670(Unk00590750Ent ***dst, Unk00586730Obj *obj) {
    *dst = (Unk00590750Ent **)((Unk00586710Obj *)obj)->GetF8Addr();
    u32 n = obj->GetF5();
    for (u32 i = 0; i < n; i++) {
        (*dst)[i]->f0 = (*dst)[i]->f18;
        if ((*dst)[i]->f8) {
            (*dst)[i]->f8 = (*dst)[i]->f8 + (i32)(*dst)[i];
        }
    }
    return n;
}

// FUNCTION: LEGOINDY 0x00586710
i32 *Unk00586710Obj::GetF8Addr() {
    return &f8;
}

#pragma optimize("", on)

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586730
u32 Unk00586730Obj::GetF5() {
    return f5;
}

#pragma optimize("", on)

#pragma optimize("", off)

struct Unk586750Item {
    char pad0[4];
    i32 f4;
    char pad8[0x20 - 8];
    i32 f20;
    i32 f24;
    char pad28[4];
    i32 f2c;
    char pad30[0x3c - 0x30];
    u32 f3c;
};

struct Unk586750Obj : Unk00586730Obj {
    char pad6[2];
    Unk586750Item *items[1];
    void InitItems();
    void RunInit(i32 flag);
};

// FUNCTION: LEGOINDY 0x00586750
void Unk586750Obj::InitItems() {
    i32 unused = 0;
    for (u32 i = 0; i < GetF5(); i++) {
        Unk586750Item *item = items[i];
        item->f20 = item->f4;
        item->f24 = item->f20;
        item->f2c = 1;
        item->f3c = i;
    }
}

// FUNCTION: LEGOINDY 0x005867c0
void Unk586750Obj::RunInit(i32 flag) {
    Unk00590750Ent **p[1];
    if (!*((u8 *)this + 0x9c)) {
        InitItems();
    }
    u32 n = Unk00586670(&p[0], this);
    ((Unk00585720Obj *)this)->SetB4(2);
    typedef void (*Fn)(Unk00590750Ent **, u32);
    ((Fn)((i32 *)((Unk00585c00Obj *)this)->GetF5b8())[1])(p[0], n);
    ((Unk00585720Obj *)this)->SetB4(3);
    Unk_00586200();
    if (flag) {
        ((Unk005868b0Obj *)this)->Call();
    }
}

void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout);

// FUNCTION: LEGOINDY 0x00585c50
void Unk_00585c50(i32 *arg) {
    i32 thread = *arg;
    Unk586750Obj *job = 0;
    while (Unk_00585cc0()) {
        job = 0;
        while (Unk_00585cc0() && !Unk_00585fc0((i32 *)&job)) {
            NuThreadSignalRecieveTimeout(thread, 1);
        }
        if (job == 0) {
            continue;
        }
        job->RunInit(0);
    }
}

// FUNCTION: LEGOINDY 0x00586840
void Unk_00586840(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

#pragma optimize("", on)

#pragma optimize("", off)

// FUNCTION: LEGOINDY 0x00586870
Unk00586570Obj::Unk00586570Obj() {
    Reset();
}

// FUNCTION: LEGOINDY 0x00586890
Unk00586570Obj *Unk_00586890(i32 key) {
    return Unk00585970(key);
}

// FUNCTION: LEGOINDY 0x005868b0
void Unk005868b0Obj::Call() {
    Unk_005856a0((Unk005856a0Obj *)this);
}

struct Unk005868d0Obj {
    char pad0[4];
    u8 flag;
    void Fn();
};

void Unk_00586180(Unk005868d0Obj *p);

// FUNCTION: LEGOINDY 0x005868d0
void Unk005868d0Obj::Fn() {
    if (flag) {
        Unk_005861e0();
    }
    Unk_00586180(this);
}

// ATL's template. Its i32 body is written out below, because the compiler takes
// the optimize pragma for a template instance from the end of the file.
template <typename N> N AtlAlignUp(N n, u32 nAlign);

template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign);

struct Unk005909e0Chunk {
    i32 size;     // 0x0
    char *data;   // 0x4
    i32 dataSize; // 0x8
};

struct Unk005909e0Block {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    i32 f18;
    i32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
};

struct Unk00586900Obj {
    u8 unknown_00[5];
    u8 index; // 0x5
    u16 unknown_06;
    Unk005909e0Block *blocks[9]; // 0x8
    Unk005909e0Chunk chunks[9];  // 0x2c
    char *end;                   // 0x98
    u8 unknown_9c[0x5bc - 0x9c];
    u8 locked; // 0x5bc
    void Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g);
};

// FUNCTION: LEGOINDY 0x00586900
void Unk00586900Obj::Add(i32 a, u32 b, u32 c, void *src, i32 size, u8 f, u8 g) {
    Unk005909e0Block *block;
    i32 ident;
    Unk005909e0Chunk *chunk;
    chunk = &chunks[index];
    ident = b;
    block = blocks[index];
    if (locked == 0) {
        chunk->size = AtlAlignUp<i32>(0x40, 0x10);
        block->f0 = 0;
        block->f10 = 0;
        block->f34 = f;
        block->f38 = g;
        chunk->data = (char *)block + chunk->size;
        chunk->dataSize = AtlAlignUp<i32>(size, 0x10);
        if (index != 0) {
            blocks[index - 1]->f10 = (char *)block - (char *)blocks[index - 1];
        }
        blocks[index] = block;
        end = (char *)blocks[index] + chunk->size + chunk->dataSize;
        if (index + 1 < 9) {
            blocks[index + 1] = (Unk005909e0Block *)end;
        }
    }
    block->f28 = 0;
    block->f30 = c;
    block->f4 = ident;
    *(i64 *)&block->f18 = a;
    block->f8 = chunk->size;
    if (src != 0) {
        memcpy(chunk->data, src, size);
    }
    index++;
}

template <typename N> N AtlAlignUp(N n, u32 nAlign);

// FUNCTION: LEGOINDY 0x00586a90
template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign) {
    return (i32)((n + (nAlign - 1)) & ~(i32)(nAlign - 1));
}

// FUNCTION: LEGOINDY 0x00586ab0
void Unk_00586ab0(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

#pragma optimize("", on)

// FUNCTION: LEGOINDY 0x00586ae0
void Unk_00586ae0(void) {
}

// FUNCTION: LEGOINDY 0x00586af0
void Unk_00586af0(void) {
}

// FUNCTION: LEGOINDY 0x00586b00
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
struct ThingRemoveData;
struct ThingLevelData;
struct ThingResetData;

struct ThingProcessData {
    u32 u00;
    i32 paused; // 0x04
};
struct ThingRenderData;

class BaseThing {
  public:
    virtual ~BaseThing();                                       // 0
    virtual void Vfn1() = 0;                                    // 1
    virtual i32 RemoveDependancies(ThingRemoveData *data);      // 2
    virtual void EnterLevel(ThingLevelData *data);              // 3
    virtual void ExitLevel(ThingLevelData *data);               // 4
    virtual void Reset(ThingResetData *data);                   // 5
    virtual void Process(ThingProcessData *data);               // 6
    virtual void ProcessEvenWhenPaused(ThingProcessData *data); // 7
    virtual void ProcessOnlyWhenPaused(ThingProcessData *data); // 8
    virtual void Render(ThingRenderData *data);                 // 9
    virtual void Display(ThingRenderData *data);                // 10
    virtual void Effects(ThingRenderData *data);                // 11

    u32 u04; // 0x04
    // 0x08: bit 0 no RemoveDependancies, 1 no EnterLevel, 2 no ExitLevel,
    // 3 no Reset
    u32 flags; // 0x08
    i32 timed; // 0x0c, wrap the calls in timing bars

    i32 IsActionEnabled(i32 action);
};

class ThingManager {
  public:
    ThingManager();
    virtual ~ThingManager();
    virtual BaseThing *AddThing(BaseThing *thing);
    virtual BaseThing *AddThingAfterThis(BaseThing *thing);
    virtual void RemoveTemporaryThings();
    virtual i32 RemoveDependanciesThings(ThingRemoveData *data);
    virtual void ResetThings(ThingResetData *data);
    virtual void EnterLevelThings(ThingLevelData *data);
    virtual void ExitLevelThings(ThingLevelData *data);
    virtual void ProcessThings(ThingProcessData *data);
    virtual void RenderThings(ThingRenderData *data);
    virtual void DisplayThings(ThingRenderData *data);
    virtual void EffectsThings(ThingRenderData *data);
    void RenderTimingBars() const;
    void EnableActions(u32 id, u32 flags, i32 clear);

    BaseThing *things[0x40]; // 0x004
    i32 count;               // 0x104
    i32 permanent;           // 0x108, things below this survive
    i32 pending;             // 0x10c
    i32 timer;               // 0x110
    i32 show_timing;         // 0x114
};

void NuTimeBarSlotBegin(i32 timer, i32 colour, const char *label);

i32 NuTimeBarSlotEnd(i32 timer, i32 colour);

i32 NuTimeBarCreateSet(i32 *colours);

void NuTimeBarSetRender(i32 set);
// GLOBAL: LEGOINDY 0x00a8ea6c
ThingManager *theThingManager;

struct Flag254View {
    char pad0[0x254];
    char flag;
    int GetBit();
    int GetBit2();
};

struct Unk_00586b40_s {
    u8 unk_00[0xc];
    i32 value; // 0xc
    i32 Get();
};

// A set flag bit switches the action off.
// FUNCTION: LEGOINDY 0x00586b20
i32 BaseThing::IsActionEnabled(i32 action) {
    return (flags & (1 << action)) == 0;
}

// FUNCTION: LEGOINDY 0x00586b40
i32 Unk_00586b40_s::Get() {
    return value;
}

struct Unk00586b50Node {
    Unk00586b50Node *next;
    i32 size;
};

// The free list and per-size counts of the small block allocator.
struct Unk00586b50Obj {
    char pad0[8];
    Unk00586b50Node *head; // 0x8
    i32 counts[139];       // 0xc, block size (i + 1) * 0x20
    char pad238[0x250 - 0x238];
    i32 extra; // 0x250
    i32 FreeBytes();
};

// FUNCTION: LEGOINDY 0x00586b50
i32 Unk00586b50Obj::FreeBytes() {
    i32 total = extra;
    i32 size = 0x20;
    for (i32 *count = counts; size < 140 * 0x20; size += 0x20, count++) {
        if (*count) {
            total += *count * size;
        }
    }
    for (Unk00586b50Node *n = head; n; n = n->next) {
        total += n->size;
    }
    return total;
}

// FUNCTION: LEGOINDY 0x00586b90
void __stdcall Unk_00586b90(i32 a) {
}

// FUNCTION: LEGOINDY 0x00586ba0
int Flag254View::GetBit() {
    return flag ? 0x10 : 0;
}

// FUNCTION: LEGOINDY 0x00586bb0
int Flag254View::GetBit2() {
    return flag ? 0x10 : 0;
}

class VtblZero4 {
  public:
    VtblZero4();
    virtual void Vf0();
    int a, b, c;
};

void NuQFntPushPrintMode(u32 mode);

void NuQFntPopPrintMode(void);

void NuQFntPushCoordinateSystem(i32 mode);

void NuQFntPopCoordinateSystem(void);

void NuQFntSet(vufnt_s *font);

void NuQFntSetScale(vufnt_s *font, f32 x_scale, f32 y_scale);

void NuQFntSetPointSize(vufnt_s *fontp, f32 width, f32 height);
struct QFntFile_s;

void NuQFntMove2d(QFntFile_s *font, f32 x, f32 y, f32 z);

void NuQFntSetColour2d(vufnt_s *font, u32 colour);

void NuQFntPrint2dU(vufnt_s *font, char *text);

float NuQFntGetLengthScale(void);

float NuQFntGetHeightScale(void);

struct FreeNode00590df0 {
    FreeNode00590df0 *next;
    u32 size;
};

// GLOBAL: LEGOINDY 0x00833f88
extern char g_unk00833f88[];

struct Alloc00590df0 {
    char pad0[4];
    FreeNode00590df0 *tail;
    FreeNode00590df0 *head;
    char pad0c[0x248];
    char flag;

    int Bit() {
        if (flag) {
            return 0x10;
        }
        return 0;
    }

    int Bit2() {
        if (flag) {
            return 0x10;
        }
        return 0;
    }

    char *Alloc(i32 n);
    i32 Free(char *ptr, i32 n);
};

// FUNCTION: LEGOINDY 0x00586bc0
i32 Alloc00590df0::Free(char *ptr, i32 n) {
    FreeNode00590df0 *cur = head;
    i32 m = n - 1 > 0 ? n - 1 : 0;
    i32 b1 = Bit();
    u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + Bit2();
    const i32 &hdr = Bit() + Bit2();
    FreeNode00590df0 *node = (FreeNode00590df0 *)(ptr - hdr);
    FreeNode00590df0 *end;
    FreeNode00590df0 *nx;
    u32 sz;
    FreeNode00590df0 *&first = head;
    if (first == 0 || (end = (FreeNode00590df0 *)((char *)node + size)) < cur) {
        node->next = first;
        head = node;
        node->size = size;
        return size - Bit() * 2 - Bit2();
    }
    end = (FreeNode00590df0 *)((char *)node + size);
    if (end == first) {
        sz = cur->size;
        node->next = cur->next;
        head = node;
        sz += size;
        node->size = sz;
        return sz - Bit() * 2 - Bit2();
    }
    nx = cur->next;
    do {
        if (node == (FreeNode00590df0 *)((char *)cur + cur->size) && end == nx) {
            sz = nx->size + cur->size + size;
            cur->next = nx->next;
            cur->size = sz;
            return sz - Bit() * 2 - Bit2();
        }
        if (node == (FreeNode00590df0 *)((char *)cur + cur->size)) {
            sz = cur->size + size;
            cur->size = sz;
            return sz - Bit() * 2 - Bit2();
        }
        if (nx != 0) {
            if (end == nx) {
                sz = nx->size;
                node->next = nx->next;
                cur->next = node;
                sz += size;
                node->size = sz;
                return sz - Bit() * 2 - Bit2();
            }
            if (end < nx) {
                cur->next = node;
                node->next = nx;
                node->size = size;
                break;
            }
        } else {
            cur->next = node;
            node->next = 0;
            node->size = size;
            break;
        }
        cur = nx;
        nx = nx->next;
    } while (cur != 0);
    return size - Bit() * 2 - Bit2();
}

// FUNCTION: LEGOINDY 0x00586d10
char *Alloc00590df0::Alloc(i32 n) {
    i32 m = n - 1 > 0 ? n - 1 : 0;
    i32 b1 = Bit();
    u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + Bit2();
    FreeNode00590df0 *cur = head;
    FreeNode00590df0 *prev = 0;
    while (cur != 0) {
        u32 have = cur->size;
        if (have > size) {
            if (prev != 0) {
                prev->next = (FreeNode00590df0 *)((char *)cur + size);
                prev->next->next = cur->next;
                prev->next->size = have - size;
            } else {
                head = (FreeNode00590df0 *)((char *)cur + size);
                head->next = cur->next;
                head->size = have - size;
            }
            break;
        }
        if (have == size) {
            if (prev != 0) {
                prev->next = cur->next;
            } else {
                head = cur->next;
            }
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (head == 0) {
        tail = 0;
    }
    if (cur != 0) {
        NuMemCpy((char *)cur + Bit(), g_unk00833f88, Bit());
        NuMemCpy((char *)cur - Bit2() + size, g_unk00833f88, Bit());
        return (char *)cur + Bit() + Bit2();
    }
    return 0;
}

struct MemTypeEntry {
    i32 size;
    char *name;
    MemTypeEntry *next;
};

struct MemFreeNode {
    MemFreeNode *next;
    i32 size;
};

struct MemoryManager {
    char pad0[8];
    MemFreeNode *freeList;
    i32 pools[0x90];
    i32 initialSize;
    i32 remaining;
    char showTypes;
    char pad1[0x484 - 0x255];
    MemTypeEntry *head;
    void RenderTypes();
    void RenderMemory();
    void DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour);
};

// FUNCTION: LEGOINDY 0x00586e40
void MemoryManager::DrawText(f32 x, f32 y, char *text, f32 scale, u32 colour) {
    if (text) {
        x = x * 640.0 * 16.0 / 640.0;
        y = y * 224.0 * 16.0 * 0.001953125;
        NuQFntPushPrintMode(2);
        NuQFntPushCoordinateSystem(1);
        NuQFntSet(0);
        NuQFntSetScale(0, scale, scale);
        NuQFntSetPointSize(0, scale, scale);
        NuQFntMove2d(0, x, y, 0.0f);
        NuQFntSetColour2d(0, 0x80000000);
        NuQFntPrint2dU(0, text);
        x += NuQFntGetLengthScale() * 2;
        y = y - NuQFntGetHeightScale();
        NuQFntMove2d(0, x, y, 0.0f);
        NuQFntSetColour2d(0, colour);
        NuQFntPrint2dU(0, text);
        NuQFntPopCoordinateSystem();
        NuQFntPopPrintMode();
    }
    return;
}

// FUNCTION: LEGOINDY 0x00586f60
void MemoryManager::RenderTypes() {
    if (showTypes) {
        i32 unknownCount = 0;
        i32 unknownTotal = 0;
        i32 counts[128];
        MemTypeEntry *types[128];
        char text[100];
        memset(counts, 0, 0x200);
        i32 numTypes = 0;
        i32 total = 0;
        for (MemTypeEntry *e = head; e != 0; e = e->next) {
            i32 raw = e->size;
            if (!(raw & 0x80000000)) {
                for (i32 j = 0; j < numTypes; j++) {
                    if (e->name == types[j]->name) {
                        counts[j]++;
                        goto counted;
                    }
                }
                counts[numTypes] = 1;
                types[numTypes] = e;
                numTypes++;
            } else {
                unknownCount++;
                unknownTotal += raw * 2 >> 1;
            }
        counted:
            total += 0x30 + (raw * 2 >> 1);
        }
        sprintf(text, "Unknown -- %i = %ib = %iK", unknownCount, unknownTotal, unknownTotal / 1024);
        DrawText(315.0f, 30.0f, text, 1.0f, 0xff00ff00);
        f32 y = 45.0f;
        for (i32 k = 0; k < numTypes; k++) {
            i32 size = types[k]->size * 2 >> 1;
            i32 sum = counts[k] * size;
            sprintf(text, "%s -- %i x %ib = %i = %iK", types[k]->name, counts[k], size, sum, sum / 1024);
            DrawText(315.0f, y, text, 1.0f, 0xff00ff00);
            y = y + 15.0;
        }
        sprintf(text, "Total Memory Alloted - %ib = %iK", total, total / 1024);
        y = y + 15.0;
        DrawText(315.0f, y, text, 1.0f, 0xff00ff00);
    }
}

// FUNCTION: LEGOINDY 0x005871b0
VtblZero4::VtblZero4() : a(0), b(0), c(0) {
}

// FUNCTION: LEGOINDY 0x005871d0
i32 BaseThing::RemoveDependancies(ThingRemoveData *data) {
    return 1;
}

// FUNCTION: LEGOINDY 0x005871e0
void BaseThing::EnterLevel(ThingLevelData *data) {
}

// FUNCTION: LEGOINDY 0x005871f0
void BaseThing::ExitLevel(ThingLevelData *data) {
}

// FUNCTION: LEGOINDY 0x00587200
void BaseThing::Reset(ThingResetData *data) {
}

// FUNCTION: LEGOINDY 0x00587210
void BaseThing::Process(ThingProcessData *data) {
}

// FUNCTION: LEGOINDY 0x00587220
void BaseThing::ProcessEvenWhenPaused(ThingProcessData *data) {
}

// FUNCTION: LEGOINDY 0x00587230
void BaseThing::ProcessOnlyWhenPaused(ThingProcessData *data) {
}

// FUNCTION: LEGOINDY 0x00587240
void BaseThing::Render(ThingRenderData *data) {
}

// FUNCTION: LEGOINDY 0x00587250
void BaseThing::Display(ThingRenderData *data) {
}

// FUNCTION: LEGOINDY 0x00587260
void BaseThing::Effects(ThingRenderData *data) {
}

// FUNCTION: LEGOINDY 0x00587270
BaseThing::~BaseThing() {
}
struct UnkListObj;

struct UnkLink {
    UnkListObj *next;
    UnkListObj *prev;
};

struct UnkListObj : UnkLink {
    virtual ~UnkListObj();
};

struct UnkList00587c40 {
    UnkListObj *head;
    UnkListObj *tail;
    int count;
    void Clear();
    void InsertAfter(UnkListObj *entry, UnkListObj *position);
};

struct UnkList00587d10 {
    UnkListObj *head;
    UnkListObj *tail;
    int count;
    void FUN_005884b0(UnkListObj *entry, UnkListObj *position);
    void Clear();
    void InsertAfter(UnkListObj *entry, UnkListObj *position);
};

struct Unk00591b20Buf {
    int len;
    int cap;
    char *buf;
    void Append(const char *s);
};

struct Unk00587970Obj {
    i32 len;
    i32 cap;
    char *data;
    void Fn(const char *s);
    u8 Differs(const char *s);
    i32 Equals(const char *s);
    i32 Equals(const Unk00587970Obj &other);
    void Append(char c);
    void Set(const Unk00587970Obj *src);

    Unk00587970Obj() {
    }

    Unk00587970Obj(i32 size, char *mem);
    Unk00587970Obj(i32 size, char *mem, const char *s);
    Unk00587970Obj(i32 size, char *mem, const Unk00587970Obj &src);
};

struct Unk_00587950_s {
    u8 unk_00[0x8];
    i32 value; // 0x8
    i32 Get();
};

// SYNTHETIC: LEGOINDY 0x005872d0 ThingManager::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x00587950
i32 Unk_00587950_s::Get() {
    return value;
}

struct Unk_00587960_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00587960
i32 Unk_00587960_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x00587970
void Unk00587970Obj::Fn(const char *s) {
    memset(data, 0, cap);
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
}

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x005879b0
i32 Unk00587970Obj::Equals(const char *s) {
    return NuStrCmp(data, s) == 0;
}

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x005879d0
i32 Unk00587970Obj::Equals(const Unk00587970Obj &other) {
    return NuStrCmp(data, other.data) == 0;
}

// FUNCTION: LEGOINDY 0x005879f0
u8 Unk00587970Obj::Differs(const char *s) {
    return NuStrCmp(data, s) != 0;
}

// FUNCTION: LEGOINDY 0x00587a10
void Unk00587970Obj::Append(char c) {
    if (len + 1 < cap) {
        data[len] = c;
        len++;
        data[len] = 0;
    }
}

// FUNCTION: LEGOINDY 0x00587a40
void Unk00591b20Buf::Append(const char *s) {
    while (len + 1 < cap) {
        char c = *s;
        if (!c) {
            break;
        }
        buf[len] = c;
        len++;
        s++;
    }
    buf[len] = 0;
}

// FUNCTION: LEGOINDY 0x00587a80
void Unk00587970Obj::Set(const Unk00587970Obj *src) {
    Fn(src->data);
}

struct Unk00587ae0Obj {
    i32 len;
    i32 cap;
    char *data;
    char tail[0x20];
    Unk00587ae0Obj *Copy(Unk00587ae0Obj *src);
};

struct Unk_00587ac0_s {
    u8 unk_00[0x38];
    i32 value; // 0x38
    i32 *Get();
};

// FUNCTION: LEGOINDY 0x00587ac0
i32 *Unk_00587ac0_s::Get() {
    return &value;
}

struct Unk_00587ad0_s {
    u8 unk_00[0x64];
    i32 value; // 0x64
    void Set(i32 v);
};

// FUNCTION: LEGOINDY 0x00587ad0
void Unk_00587ad0_s::Set(i32 v) {
    value = v;
}

// FUNCTION: LEGOINDY 0x00587ae0
Unk00587ae0Obj *Unk00587ae0Obj::Copy(Unk00587ae0Obj *src) {
    char *s = src->data;
    memset(data, 0, cap);
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
    for (i32 i = 0; i < 0x20; i++) {
        tail[i] = src->tail[i];
    }
    return this;
}

struct Unk00587b90Obj {
    i32 len;
    i32 cap;
    char *data;
    char tail[0x100];
    Unk00587b90Obj *Copy(Unk00587b90Obj *src);
    void Read(struct Unk00587b60Reader *reader);
};

struct Unk00587b60Reader {
    virtual void Vfn0();
    virtual void Vfn1();
    virtual void Vfn2();
    virtual void Vfn3();
    virtual void Vfn4();
    virtual void Vfn5();
    virtual void Field(const char *name, void *value); // 6
};

struct Unk_00587b40_s {
    u8 unk_00[0x38];
    i32 value; // 0x38
    i32 Get();
    u8 *Unk_00587b80();
};

// FUNCTION: LEGOINDY 0x00587b40
i32 Unk_00587b40_s::Get() {
    return value == 0;
}

// GLOBAL: LEGOINDY 0x00a8ea60
extern char g_Unk00a8ea60;

// FUNCTION: LEGOINDY 0x00587b50
char Unk_00587b50() {
    return g_Unk00a8ea60;
}

// FUNCTION: LEGOINDY 0x00587b60
void Unk00587b90Obj::Read(Unk00587b60Reader *reader) {
    reader->Field("name", tail);
}

// FUNCTION: LEGOINDY 0x00587b80
u8 *Unk_00587b40_s::Unk_00587b80() {
    if (value == 0) {
        return &unk_00[0xc];
    }
    return (u8 *)value + 0x38;
}

// FUNCTION: LEGOINDY 0x00587b90
Unk00587b90Obj *Unk00587b90Obj::Copy(Unk00587b90Obj *src) {
    char *s = src->data;
    memset(data, 0, cap);
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
    for (i32 i = 0; i < 0x100; i++) {
        tail[i] = src->tail[i];
    }
    return this;
}

struct Unk_00587c10_s {
    u8 unk_00[0x110];
    i32 file; // 0x110
    u8 unk_114[0x224 - 0x114];
    i32 field_224; // 0x224
    u8 unk_228[0x4];
    i32 field_22c; // 0x22c
    i32 ReadChar();
    i32 Unk_00587c10();
};

unsigned char NuFileReadUnsignedChar(int file);

// FUNCTION: LEGOINDY 0x00587bf0
i32 Unk_00587c10_s::ReadChar() {
    field_224++;
    return (char)NuFileReadUnsignedChar(file);
}

// FUNCTION: LEGOINDY 0x00587c10
i32 Unk_00587c10_s::Unk_00587c10() {
    return field_224 - field_22c;
}

struct Unk_00587c20_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_00587c20_s();
};

// FUNCTION: LEGOINDY 0x00587c20
Unk_00587c20_s::Unk_00587c20_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

struct Unk_00587c30_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00587c30
i32 Unk_00587c30_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x00587c40
void UnkList00587c40::Clear() {
    if (head) {
        for (UnkLink *l = head; l;) {
            UnkLink *cur = l;
            l = cur->next;
            delete (UnkListObj *)cur;
        }
    }
    count = 0;
    head = 0;
    tail = 0;
}

struct Unk_00587c90_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00587c90
i32 Unk_00587c90_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x00587ca0
void UnkList00587c40::InsertAfter(UnkListObj *entry, UnkListObj *position) {
    if (position) {
        entry->prev = position;
        entry->next = position->next;
        if (position->next) {
            position->next->prev = entry;
        } else {
            tail = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = 0;
        entry->prev = tail;
        if (tail) {
            tail->next = entry;
        }
        tail = entry;
        if (!head) {
            head = entry;
        }
        count++;
    }
}

// FUNCTION: LEGOINDY 0x00587d10
void UnkList00587d10::Clear() {
    if (head) {
        for (UnkLink *l = head; l;) {
            UnkLink *cur = l;
            l = cur->next;
            delete (UnkListObj *)cur;
        }
    }
    count = 0;
    head = 0;
    tail = 0;
}

struct UnkPool00587eb0 {
    int used;
    int peak;
    int pad8;
    int counts[147]; // 0x0c, one per bucket
    void *buckets[0x238 / 4 + 1];
    int FUN_00586bc0(void *p, int sz);
    void Free(int n);
};

struct Unk_00587d60_s {
    i32 value; // 0x0
    i32 Get();
};

// FUNCTION: LEGOINDY 0x00587d60
i32 Unk_00587d60_s::Get() {
    return value;
}

struct Unk_00587d90_s {
    i32 value; // 0x0
    i32 Get();
};

struct Unk_00587d70Node {
    i32 a;
    i32 b;

    Unk_00587d70Node() : a(0), b(0) {
    }
};

// Placement-constructs its node: the original null-checks it.
struct Unk_00587d70_s {
    char node[sizeof(Unk_00587d70Node)];
    Unk_00587d70_s();
};

// FUNCTION: LEGOINDY 0x00587d70
Unk_00587d70_s::Unk_00587d70_s() {
    new (node) Unk_00587d70Node;
}

// FUNCTION: LEGOINDY 0x00587d90
i32 Unk_00587d90_s::Get() {
    return value;
}

struct Unk_00587dc0_s {
    i32 items[0x100]; // 0x000
    i32 unk400;
    i32 next; // 0x404
    Unk_00587dc0_s();
    void Add(i32 item);
    i32 Remove();
    bool IsEmpty();
};

// FUNCTION: LEGOINDY 0x00587da0
Unk_00587dc0_s::Unk_00587dc0_s() {
    next = 0;
    unk400 = 0;
}

// FUNCTION: LEGOINDY 0x00587dc0
void Unk_00587dc0_s::Add(i32 item) {
    items[next] = item;
    next++;
    if (next >= 0x100) {
        next = 0;
    }
}

// FUNCTION: LEGOINDY 0x00587df0
i32 Unk_00587dc0_s::Remove() {
    i32 item = items[unk400];
    unk400++;
    if (unk400 >= 0x100) {
        unk400 = 0;
    }
    return item;
}

// FUNCTION: LEGOINDY 0x00587e20
bool Unk_00587dc0_s::IsEmpty() {
    return unk400 == next;
}

// FUNCTION: LEGOINDY 0x00587e40
void UnkList00587d10::InsertAfter(UnkListObj *entry, UnkListObj *position) {
    if (position) {
        entry->prev = position;
        entry->next = position->next;
        if (position->next) {
            position->next->prev = entry;
        } else {
            tail = entry;
        }
        position->next = entry;
        count++;
    } else {
        entry->next = 0;
        entry->prev = tail;
        if (tail) {
            tail->next = entry;
        }
        tail = entry;
        if (!head) {
            head = entry;
        }
        count++;
    }
}

// FUNCTION: LEGOINDY 0x00587eb0
void UnkPool00587eb0::Free(int n) {
    int i = 0;
    for (int k = 0; k < 139; k++) {
        while (buckets[k]) {
            void *p = buckets[k];
            buckets[k] = *(void **)p;
            int r = FUN_00586bc0(p, (k + 1) * 0x20);
            if (r > peak) {
                peak = r;
            }
            used--;
            counts[k]--;
            if (++i == n) {
                break;
            }
        }
    }
}

struct Unk00591ff0Block {
    i32 size : 31;
};

struct Unk00587f10Obj {
    char pad0[0x254];
    bool guards;

    u32 HeadGuardSize() {
        if (guards) {
            return 0x10;
        }
        return 0;
    }

    u32 TailGuardSize() {
        if (guards) {
            return 0x10;
        }
        return 0;
    }

    void CheckGuards(Unk00591ff0Block *block);
};

// FUNCTION: LEGOINDY 0x00587f10
void Unk00587f10Obj::CheckGuards(Unk00591ff0Block *block) {
    char *data = (char *)block + (HeadGuardSize() + TailGuardSize());
    char *end = data + block->size;
    if (memcmp(data - 0x10, "BAADFOODBAADFOOD", HeadGuardSize()) != 0) {
    }
    if (memcmp(end, "BAADFOODBAADFOOD", TailGuardSize()) != 0) {
    }
}

// FUNCTION: LEGOINDY 0x00587fa0
void MemoryManager::RenderMemory() {
    char text[100];
    i32 initSize = initialSize + remaining;
    sprintf(text, "InitSize = %i = %iK", initSize, initSize / 1024);
    DrawText(25.0f, 120.0f, text, 1.0f, 0xff00ff00);
    sprintf(text, "Remaining = %i = %iK", remaining, remaining / 1024);
    DrawText(25.0f, 135.0f, text, 1.0f, 0xff00ff00);
    f32 y = 165.0f;
    i32 total = 0;
    for (i32 index = 0; index < 0x8b; index++) {
        if (pools[index] != 0) {
            i32 size = (index + 1) * 0x20;
            i32 bytes = pools[index] * size;
            sprintf(text, "Pool(%i) = %ib * %i = %i = %iK", index, size, pools[index], bytes, bytes / 1024);
            DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
            y = y + 15.0;
            total += bytes;
        }
    }
    f32 fInit = (f32)initSize;
    sprintf(text, "Total In Pools = %i = %iK = %i%%", total, total / 1024, (i32)(total / fInit * 100.0));
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    y = y + 15.0;
    MemFreeNode *node = freeList;
    total = 0;
    i32 freeCount = 0;
    i32 largest = 0;
    i32 smallest = 0;
    if (node != 0) {
        largest = node->size;
        smallest = largest;
        do {
            i32 s = node->size;
            if (s > largest) {
                largest = s;
            }
            if (s < smallest) {
                smallest = s;
            }
            node = node->next;
            total += s;
            freeCount++;
        } while (node != 0);
    }
    y = y + 15.0;
    sprintf(text, "Total In Free Memory = %i = %iK = %i%% ( %i )", total, total / 1024, (i32)(total / fInit * 100.0), freeCount);
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    sprintf(text, "Largest = %ib = %iK -- Smallest = %ib = %iK", largest, largest / 1024, smallest, smallest / 1024);
    y = y + 15.0;
    DrawText(25.0f, y, text, 1.0f, 0xff00ff00);
    RenderTypes();
}

// SYNTHETIC: LEGOINDY 0x005882c0 BaseThing::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x005882e0
Unk00587970Obj::Unk00587970Obj(i32 size, char *mem) {
    cap = size;
    data = mem;
    Fn("");
}

// FUNCTION: LEGOINDY 0x00587280
ThingManager::ThingManager() {
    timer = NuTimeBarCreateSet(0);
    show_timing = 0;
    theThingManager = this;
    count = 0;
    permanent = 0;
    pending = 0;
}

// FUNCTION: LEGOINDY 0x005872c0
ThingManager::~ThingManager() {
}

// FUNCTION: LEGOINDY 0x005872f0
BaseThing *ThingManager::AddThing(BaseThing *thing) {
    if (thing != 0 && count < 0x40) {
        things[count] = thing;
        count++;
    }
    count += pending;
    pending = 0;
    return thing;
}

// FUNCTION: LEGOINDY 0x00587330
BaseThing *ThingManager::AddThingAfterThis(BaseThing *thing) {
    if (thing != 0) {
        pending++;
        i32 index = count + pending;
        if (index < 0x40) {
            things[index] = thing;
        }
        return thing;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00587360
void ThingManager::EnableActions(u32 id, u32 flags, i32 clear) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != NULL && things[i]->u04 == id) {
            if (clear != 0) {
                things[i]->flags &= ~flags;
            } else {
                things[i]->flags |= flags;
            }
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x005873c0
void ThingManager::RenderTimingBars() const {
    if (show_timing) {
        NuTimeBarSetRender(timer);
    }
}

// FUNCTION: LEGOINDY 0x005873e0
void ThingManager::RemoveTemporaryThings() {
    for (i32 i = count - 1; i >= permanent; i--) {
        delete things[i];
        things[i] = 0;
    }
    count = permanent;
}

// FUNCTION: LEGOINDY 0x00587450
i32 ThingManager::RemoveDependanciesThings(ThingRemoveData *data) {
    i32 ok = 1;
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~things[i]->flags & 1)) {
            ok &= things[i]->RemoveDependancies(data);
        }
    }
    return ok;
}

// FUNCTION: LEGOINDY 0x005874a0
void ThingManager::ResetThings(ThingResetData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 3) & 1)) {
            if (things[i]->timed) {
                NuTimeBarSlotBegin(timer, 4, "Res");
            }
            things[i]->Reset(data);
            if (things[i]->timed) {
                NuTimeBarSlotEnd(timer, 4);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x00587520
void ThingManager::EnterLevelThings(ThingLevelData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 1) & 1)) {
            things[i]->EnterLevel(data);
        }
    }
}

// FUNCTION: LEGOINDY 0x00587570
void ThingManager::ExitLevelThings(ThingLevelData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 2) & 1)) {
            things[i]->ExitLevel(data);
        }
    }
}

// FUNCTION: LEGOINDY 0x005875c0
void ThingManager::ProcessThings(ThingProcessData *data) {
    i32 i;
    for (i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 5) & 1)) {
            if (things[i]->timed) {
                NuTimeBarSlotBegin(timer, 0, "PROC");
            }
            things[i]->ProcessEvenWhenPaused(data);
            if (things[i]->timed) {
                NuTimeBarSlotEnd(timer, 0);
            }
        }
    }
    if (data->paused) {
        for (i = 0; i < count; i++) {
            if (things[i] != 0 && (~(things[i]->flags >> 6) & 1)) {
                if (things[i]->timed) {
                    NuTimeBarSlotBegin(timer, 0, "PROC");
                }
                things[i]->ProcessOnlyWhenPaused(data);
                if (things[i]->timed) {
                    NuTimeBarSlotEnd(timer, 0);
                }
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (things[i] != 0 && (~(things[i]->flags >> 4) & 1)) {
                if (things[i]->timed) {
                    NuTimeBarSlotBegin(timer, 0, "PROC");
                }
                things[i]->Process(data);
                if (things[i]->timed) {
                    NuTimeBarSlotEnd(timer, 0);
                }
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x00587730
void ThingManager::RenderThings(ThingRenderData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 7) & 1)) {
            if (things[i]->timed) {
                NuTimeBarSlotBegin(timer, 1, "Rnd");
            }
            things[i]->Render(data);
            if (things[i]->timed) {
                NuTimeBarSlotEnd(timer, 1);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x005877b0
void ThingManager::DisplayThings(ThingRenderData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 8) & 1)) {
            if (things[i]->timed) {
                NuTimeBarSlotBegin(timer, 3, "Dis");
            }
            things[i]->Display(data);
            if (things[i]->timed) {
                NuTimeBarSlotEnd(timer, 3);
            }
        }
    }
}

struct Unk005878b0Image {
    i32 offset; // 0x0
    u32 width;  // 0x4
    i32 height; // 0x8
};

// Mirrors each 8-bit image left to right, in place.
// FUNCTION: LEGOINDY 0x005878b0
void Unk_005878b0(u8 *base, Unk005878b0Image *images, i32 count) {
    for (i32 i = 0; i < count; i++) {
        u32 width = images[i].width;
        for (i32 y = 0; y < images[i].height; y++) {
            u8 *row = base + images[i].offset + y * width;
            for (u32 x = 0; x < width / 2; x++) {
                u8 t = row[x];
                row[x] = row[width - 1 - x];
                row[width - 1 - x] = t;
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x00587830
void ThingManager::EffectsThings(ThingRenderData *data) {
    for (i32 i = 0; i < count; i++) {
        if (things[i] != 0 && (~(things[i]->flags >> 9) & 1)) {
            if (things[i]->timed) {
                NuTimeBarSlotBegin(timer, 5, "Fx");
            }
            things[i]->Effects(data);
            if (things[i]->timed) {
                NuTimeBarSlotEnd(timer, 5);
            }
        }
    }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
// Not paired with a LIJ1 address: the functions here need it.
void Unk_InlineUser_unk_005871d0(f32 *v, f32 a, i32 i) {
    NuVec4Set(v, a, a, a, a);
}

struct ChainNode {
    char pad0[8];
    ChainNode *next;
    ChainNode *prev;
};

struct ChainOwner {
    char pad0[0x254];
    u8 enabled;
    char pad255[0x484 - 0x255];
    ChainNode *head;
    ChainNode *cur;
    ChainNode *sub;
    void WalkChain();
    void Unlink(char *arg, i32 unused);
};

// GLOBAL: LEGOINDY 0x00a8ea68
extern i32 g_unk00a8ea68;

struct Unk005884c0Str {
    i32 len;
    i32 cap;
    char *data;
    i32 buf[8];
    Unk005884c0Str();
    Unk005884c0Str(const char *s);
    Unk005884c0Str(const Unk005884c0Str &o);
};

struct Unk5883d0Name {
    char pad0[8];
    const char *name;
};

struct Unk5883d0Node {
    char pad0[4];
    Unk5883d0Node *next;
    char pad8[4];
    Unk5883d0Name inl;
    char pad14[0x38 - 0x18];
    char *f38;
    Unk5883d0Node *child;
    Unk5883d0Node *Find(Unk005884c0Str key);
    void Attach(const char *name, UnkList00587d10 *list);
};

struct Unk5883d0Queue {
    Unk5883d0Node *a[256];
    i32 head;
    i32 tail;
};

struct Unk_005883c0_s {
    i32 field_00; // 0x0
    i32 field_04; // 0x4
    i32 field_08; // 0x8
    Unk_005883c0_s();
};

// from lb1 gameapi/unk_005871d0.cpp

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x00588330
Unk00587970Obj::Unk00587970Obj(i32 size, char *mem, const char *s) {
    cap = size;
    data = mem;
    Fn(s);
}

// FUNCTION: LEGOINDY 0x00588370
Unk00587970Obj::Unk00587970Obj(i32 size, char *mem, const Unk00587970Obj &src) {
    cap = size;
    data = mem;
    Fn(src.data);
}

// FUNCTION: LEGOINDY 0x005883c0
Unk_005883c0_s::Unk_005883c0_s() {
    field_00 = 0;
    field_04 = 0;
    field_08 = 0;
}

// FUNCTION: LEGOINDY 0x005883d0
Unk5883d0Node *Unk5883d0Node::Find(Unk005884c0Str key) {
    Unk5883d0Queue q;
    q.head = 0;
    q.a[0] = this;
    q.tail = 1;
    do {
        Unk5883d0Node *n = q.a[q.head];
        q.head++;
        if (q.head >= 256) {
            q.head = 0;
        }
        Unk5883d0Name *nm = !n->f38 ? &n->inl : (Unk5883d0Name *)(n->f38 + 0x38);
        if (NuStrCmp(nm->name, key.data) == 0) {
            return n;
        }
        for (Unk5883d0Node *c = n->child; c; c = c->next) {
            q.a[q.tail] = c;
            q.tail++;
            if (q.tail >= 256) {
                q.tail = 0;
            }
        }
    } while (q.head != q.tail);
    return 0;
}

// FUNCTION: LEGOINDY 0x005884b0
void UnkList00587d10::FUN_005884b0(UnkListObj *entry, UnkListObj *position) {
    InsertAfter(entry, position);
}

// FUNCTION: LEGOINDY 0x005884c0
Unk005884c0Str::Unk005884c0Str() {
    cap = 0x20;
    data = (char *)buf;
    memset(buf, 0, sizeof(buf));
    len = NuStrLen("");
    NuStrNCpy(data, "", len + 1);
}

struct Unk005885c0Str {
    i32 len;
    i32 cap;
    char *data;
    char buf[0x100];
    Unk005885c0Str(const char *s);
    Unk005885c0Str(const Unk005885c0Str &o);
};

// from lb1 gameapi/unk_005871d0.cpp

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x00588510
Unk005884c0Str::Unk005884c0Str(const char *s) {
    cap = 0x20;
    data = (char *)buf;
    memset(buf, 0, sizeof(buf));
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOINDY 0x00588560
Unk005884c0Str::Unk005884c0Str(const Unk005884c0Str &o) {
    cap = 0x20;
    data = (char *)buf;
    const char *s = o.data;
    memset(buf, 0, sizeof(buf));
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
}

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x00588610
Unk005885c0Str::Unk005885c0Str(const Unk005885c0Str &o) {
    cap = 0x100;
    data = buf;
    const char *s = o.data;
    memset(buf, 0, 0x100);
    len = NuStrLen(s);
    NuStrNCpy(data, s, len + 1);
}

// FUNCTION: LEGOINDY 0x00588660
void ChainOwner::WalkChain() {
    if (enabled && g_unk00a8ea68) {
        ChainNode *node = head;
        while (node) {
            cur = node;
            ChainNode *n = node->next;
            while (n) {
                sub = n;
                n = n->next;
            }
            node = node->next;
        }
    }
}

struct Unk00588760 {
    virtual ~Unk00588760();
    char pad4[0x38];
    UnkList00587c40 list;
};

struct Unk005886b0Node {
    int a;
    int b;

    Unk005886b0Node() : a(0), b(0) {
    }
};

// The list links are placement-constructed: the original null-checks them.
struct Unk005886b0Link {
    char node[sizeof(Unk005886b0Node)];

    Unk005886b0Link() {
        new (node) Unk005886b0Node;
    }
};

struct Unk005886b0 : Unk005886b0Link {
    virtual ~Unk005886b0();
    Unk005884c0Str str;
    int f38;
    int f3c;
    int f40;
    int f44;
    Unk005886b0(const char *s);
};

// FUNCTION: LEGOINDY 0x005886b0
Unk005886b0::Unk005886b0(const char *s) {
    f3c = 0;
    f40 = 0;
    f44 = 0;
    Unk005884c0Str tmp(s);
    ((Unk00587ae0Obj *)&str)->Copy((Unk00587ae0Obj *)&tmp);
    f38 = 0;
}

// FUNCTION: LEGOINDY 0x00588750
Unk00588760::~Unk00588760() {
    list.Clear();
}

struct ChainNodeW {
    u32 low : 31;
    u32 hi : 1;
    i32 val;
    ChainNode *next;
    ChainNode *prev;
};

struct ChainOwner2 : ChainOwner {
    void Link(char *arg, u32 mask, i32 val, i32 set);
};

struct Unk005888e0Node {
    char pad0[4];
    Unk005888e0Node *prev;
    Unk005888e0Node *next;
    char padc[0x3c];
    void *owner;
    Unk005888e0Node *Init(void *a);
    Unk005888e0Node(void *a);
};

struct Unk005888e0List {
    char pad0[0x3c];
    Unk005888e0Node *head;
    Unk005888e0Node *tail;
    int count;
    Unk005888e0Node *Add(void *a);
    Unk005888e0Node *AddNode(void *a);
};

// SYNTHETIC: LEGOINDY 0x00588760 Unk00588760::`scalar deleting dtor'

// FUNCTION: LEGOINDY 0x00588850
Unk005888e0Node *Unk005888e0List::AddNode(void *a) {
    Unk005888e0Node *n = new Unk005888e0Node(a);
    n->owner = this;
    n->prev = 0;
    n->next = tail;
    if (tail) {
        tail->prev = n;
    }
    if (head) {
        tail = n;
    } else {
        tail = n;
        head = n;
    }
    count++;
    return n;
}

struct Unk00588790Obj : Unk005886b0Link {
    virtual ~Unk00588790Obj();
    virtual void v1();
    virtual void v2(Unk00588790Obj *o);
    Unk005884c0Str str;
    Unk00588790Obj *f38;
    int f3c;
    int f40;
    int f44;
    Unk00588790Obj(Unk00588790Obj *p);
};

// GLOBAL: LEGOINDY 0x0081e3b1
extern const char g_Unk0081e3b1[];

// FUNCTION: LEGOINDY 0x00588790
Unk00588790Obj::Unk00588790Obj(Unk00588790Obj *p) {
    f3c = 0;
    f40 = 0;
    f44 = 0;
    Unk005884c0Str tmp(g_Unk0081e3b1);
    ((Unk00587ae0Obj *)&str)->Copy((Unk00587ae0Obj *)&tmp);
    f38 = p;
    if (p && !g_Unk00a8ea60) {
        p->v2(this);
    }
}

// FUNCTION: LEGOINDY 0x005888e0
Unk005888e0Node *Unk005888e0List::Add(void *a) {
    Unk005888e0Node *n = (Unk005888e0Node *)operator new(0x4c);
    if (n) {
        n = n->Init(a);
    } else {
        n = 0;
    }
    n->owner = this;
    n->prev = 0;
    n->next = tail;
    if (tail) {
        tail->prev = n;
    }
    if (!head) {
        tail = n;
        head = n;
    } else {
        tail = n;
    }
    count++;
    return n;
}

struct Unk00588a20Tmp {
    i32 len;
    i32 cap;
    char *data;
    u32 tail[64];
};

struct Unk00588d10Obj {
    char pad0[0x110];
    i32 file; // 0x110
    char pad1[0x220 - 0x114];
    i32 line; // 0x220
    i32 col;  // 0x224
    char pad2[4];
    Unk00587b90Obj buf; // 0x22c
    void FUN_00588a20(Unk00587b90Obj *out);
    void FUN_00588d00(Unk00587b90Obj *out);
    void Find(i32 *out, char **list);
    void ParseInt(i32 *out);
    void ParseFloat(f32 *out);
    bool Eof();
    i32 ReadChar();

    char *ReadWord() {
        FUN_00588a20(0);
        return buf.data;
    }

    f32 ReadFloat();
    i32 ReadInt();
    void ReadFloat2(f32 *out);
    i32 Load(char *path);
};

char NuFilePeekCharUnk006b5880(int file);

unsigned char NuFileReadUnsignedChar(int file);

// Not paired with a LIJ1 address: the functions here need it.
inline bool Unk00588d10Obj::Eof() {
    return NuFilePeekCharUnk006b5880(file) < 0;
}

// Not paired with a LIJ1 address: the functions here need it.
inline i32 Unk00588d10Obj::ReadChar() {
    col++;
    return (char)NuFileReadUnsignedChar(file);
}

// Not paired with a LIJ1 address: the functions here need it.
static inline void Unk00592b00Assign(Unk00587b90Obj *dst, const char *s) {
    memset(dst->data, 0, dst->cap);
    dst->len = NuStrLen(s);
    NuStrNCpy(dst->data, s, dst->len + 1);
}

// The original has a /GS cookie here although the buffer is an int array.
#pragma strict_gs_check(push, on)
#pragma strict_gs_check(pop)

// UnkList00587d10::InsertAfter without a position, inlined here.
static __forceinline void UnkListAppend_588930(UnkList00587d10 *list, UnkListObj *entry) {
    entry->next = 0;
    entry->prev = list->tail;
    if (list->tail) {
        list->tail->next = entry;
    }
    list->tail = entry;
    if (!list->head) {
        list->head = entry;
    }
    list->count++;
}

// Unk005884c0Str with its buffer as text: the original guards this one with a stack cookie.
struct Unk00588930Key {
    i32 len;
    i32 cap;
    char *data;
    char buf[0x20];

    Unk005884c0Str &Str() {
        return *(Unk005884c0Str *)this;
    }

    Unk00588930Key(const char *s) {
        this->Str().Unk005884c0Str::Unk005884c0Str(s);
    }
};

// from lb1 gameapi/unk_005871d0.cpp
// FUNCTION: LEGOINDY 0x00588930
void Unk5883d0Node::Attach(const char *name, UnkList00587d10 *list) {
    if (g_Unk00a8ea60) {
        Unk00588930Key key(name);
        Unk5883d0Node *found = Find(key.Str());
        if (found) {
            list->Clear();
            for (Unk5883d0Node *c = found->child; c; c = c->next) {
                *(char **)(c->f38 + 0x64) = f38;
                UnkListAppend_588930(list, (UnkListObj *)c->f38);
            }
        }
    } else {
        Unk005888e0Node *node = ((Unk005888e0List *)this)->Add((void *)name);
        for (UnkListObj *e = list->head; e; e = (UnkListObj *)e->next) {
            ((Unk005888e0List *)node)->AddNode(e);
        }
    }
}

// FUNCTION: LEGOINDY 0x00588a20
void Unk00588d10Obj::FUN_00588a20(Unk00587b90Obj *out) {
    bool done;
    i32 c;
    Unk00588a20Tmp tmp;
    tmp.cap = 0x100;
    tmp.data = (char *)tmp.tail;
    memset(tmp.data, 0, 0x100);
    tmp.len = NuStrLen("");
    NuStrNCpy(tmp.data, "", tmp.len + 1);
    Unk00587b90Obj *b = &buf;
    b->Copy((Unk00587b90Obj *)&tmp);
    if (file != 0 && !Eof()) {
        done = false;
        // The read stands before the loop and at its end. The compiler folds the
        // two into one after it has chosen registers and placed the loop padding.
        c = ReadChar();
        for (;;) {
            if (c == '"') {
                c = ReadChar();
                while (c != '"') {
                    if (b->len + 1 < b->cap) {
                        b->data[b->len] = c;
                        b->len++;
                        b->data[b->len] = 0;
                    }
                    c = ReadChar();
                }
                c = ReadChar();
            }
            if (c == ' ' || c == ',' || c <= 13 || c == ';') {
                if (b->len > 0) {
                    done = true;
                } else if (c == ',') {
                    done = true;
                }
            } else if (b->len + 1 < b->cap) {
                b->data[b->len] = c;
                b->len++;
                b->data[b->len] = 0;
            }
            if (c == '\n') {
                line++;
                col = 0;
            }
            if (Eof() || done) {
                break;
            }
            c = ReadChar();
        }
    }
    if (out != 0) {
        Unk00592b00Assign(out, buf.data);
    }
}

// FUNCTION: LEGOINDY 0x00588c10
f32 Unk00588d10Obj::ReadFloat() {
    return NuAToF(ReadWord());
}

// FUNCTION: LEGOINDY 0x00588c30
i32 Unk00588d10Obj::ReadInt() {
    return NuAToI(ReadWord());
}

struct Unk00592d30Child {
    virtual void v0();
    virtual void v1(void *owner);
};

struct Unk00588c50Node {
    char pad0[0x38];
    Unk00592d30Child *child;
};

struct Unk00588c50Key {
    char pad0[8];
    const char *name;
};
struct Unk00588c50Obj;

struct Unk00588c50Lookup {
    Unk00588c50Node *Find(void *a);
    Unk005888e0Node *Add(void *a);
};

struct Unk00588c50Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void *Lookup(Unk00588c50Key *k, i32 z);
    char pad4[0x334];
    char defnode[0x14];
    const char *defname;
    Unk00588c50Node *Get(Unk00588c50Key *k, Unk005888e0List *list);
};

// FUNCTION: LEGOINDY 0x00588c50
Unk00588c50Node *Unk00588c50Obj::Get(Unk00588c50Key *k, Unk005888e0List *list) {
    Unk00588c50Node *n;
    void *r = Lookup(k, 0);
    if (r) {
        n = ((Unk00588c50Lookup *)list)->Find(r);
        if (n) {
            goto done;
        }
    }
    if (NuStrCmp(k->name, defname) == 0) {
        n = (Unk00588c50Node *)defnode;
    } else {
        k = (Unk00588c50Key *)k->name;
        n = (Unk00588c50Node *)list->Add(k);
    }
done:
    if (n->child) {
        n->child->v1(this);
    }
    return n;
}

// FUNCTION: LEGOINDY 0x00588cc0
void Unk00588d10Obj::ReadFloat2(f32 *out) {
    out[0] = ReadFloat();
    out[1] = ReadFloat();
}

// FUNCTION: LEGOINDY 0x00588d00
void Unk00588d10Obj::FUN_00588d00(Unk00587b90Obj *out) {
    FUN_00588a20(out);
}

// FUNCTION: LEGOINDY 0x00588d10
void Unk00588d10Obj::Find(i32 *out, char **list) {
    FUN_00588a20(0);
    for (i32 i = 0; *list[i]; i++) {
        char *s = list[i];
        if (NuStrCmp(buf.data, s) == 0) {
            *out = i;
            return;
        }
    }
}

// FUNCTION: LEGOINDY 0x00588d70
void Unk00588d10Obj::ParseInt(i32 *out) {
    *out = NuAToI(ReadWord());
}

// FUNCTION: LEGOINDY 0x00588da0
void Unk00588d10Obj::ParseFloat(f32 *out) {
    *out = NuAToF(ReadWord());
}

struct Unk00588e70Obj {
    char pad0[0x11c];
    i32 f11c;
    char pad1[0x220 - 0x120];
    i32 f220;
    i32 f224;
    char pad2[0x22c - 0x228];
    i32 f22c;
    char pad3[0x234 - 0x230];
    const char *name;
    void FUN_00588a20(i32 b);
    void Set(const char *s);
    void Pack(u32 *out);
};

void Unk_00586ae0(i32 a, i32 b, i32 c, const char *d, const char *e);

int NuAToI(const char *s);

// FUNCTION: LEGOINDY 0x00588dd0
void Unk00588e70Obj::Pack(u32 *out) {
    FUN_00588a20(0);
    const char *t = name;
    int a = NuAToI(t);
    FUN_00588a20(0);
    t = name;
    int b = NuAToI(t);
    FUN_00588a20(0);
    t = name;
    int c = NuAToI(t);
    FUN_00588a20(0);
    t = name;
    int d = NuAToI(t);
    *out = (((((a << 8) | (d & 0xff)) << 8) | (c & 0xff)) << 8) | (b & 0xff);
}

// FUNCTION: LEGOINDY 0x00588e70
void Unk00588e70Obj::Set(const char *s) {
    FUN_00588a20(0);
    if (NuStrCmp(name, s) != 0) {
        Unk_00586ae0(f11c, f220, f224 - f22c, s, name);
    }
}

// FUNCTION: LEGOINDY 0x00588ed0
void ChainOwner2::Link(char *arg, u32 mask, i32 val, i32 set) {
    if (enabled) {
        ChainNodeW *node = (ChainNodeW *)(arg - 0x20);
        node->low = mask;
        node->val = val;
        if (set) {
            node->hi = 1;
        } else {
            node->hi = 0;
        }
        node->next = head;
        node->prev = 0;
        if (head) {
            head->prev = (ChainNode *)node;
        }
        head = (ChainNode *)node;
        WalkChain();
    }
}

// FUNCTION: LEGOINDY 0x00588f40
void ChainOwner::Unlink(char *arg, i32 unused) {
    if (enabled) {
        ChainNode *next = *(ChainNode **)(arg - 0x18);
        ChainNode *node = (ChainNode *)(arg - 0x20);
        if (next) {
            next->prev = node->prev;
        }
        if (node->prev) {
            node->prev->next = node->next;
            cur = node;
            WalkChain();
        } else {
            head = node->next;
            cur = node;
            WalkChain();
        }
    }
}

struct Unk005890a0Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00588e70(i32 a);
    void FUN_00588a20(i32 b);
    void Fn(i32 a, i32 b);
};

f32 NuAToF(char *string);

struct Unk00589040Obj {
    virtual void Slot0();
    virtual bool Slot1();
    char pad0[0x234 - 4];
    char *name;
    void FUN_00588e70(i32 a);
    void FUN_00588a20(i32 b);
    void Fn(i32 a, f32 *out);
};

struct Unk00593080Child {
    virtual void v0();
    virtual void v1();
    virtual void v2(void *owner);
};

struct Unk00588fa0Node {
    char pad0[0x38];
    Unk00593080Child *child;
};

struct Unk00588fa0Obj {
    virtual void Slot0();
    char pad0[0x22c - 4];
    char listarea[8];
    const char *name;
    void FUN_00588a20(i32 b);
    void Fn(void *list);
};

// FUNCTION: LEGOINDY 0x00588fa0
void Unk00588fa0Obj::Fn(void *list) {
    FUN_00588a20(0);
    Unk00588fa0Node *node = (Unk00588fa0Node *)((Unk00588c50Obj *)this)->Get((Unk00588c50Key *)listarea, (Unk005888e0List *)list);
    FUN_00588a20(0);
    while (NuStrCmp(name, "begin") == 0) {
        Fn(node);
        FUN_00588a20(0);
        if (NuStrCmp(name, "end") == 0 && node->child != 0) {
            node->child->v2(node);
        }
    }
}

// FUNCTION: LEGOINDY 0x00589040
void Unk00589040Obj::Fn(i32 a, f32 *out) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588a20(0);
        char *n0 = name;
        out[0] = NuAToF(n0);
        FUN_00588a20(0);
        char *n1 = name;
        out[1] = NuAToF(n1);
    }
}

// FUNCTION: LEGOINDY 0x005890a0
void Unk005890a0Obj::Fn(i32 a, i32 b) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588a20(b);
    }
}

struct Unk00589180Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00588e70(i32 a);
    void FUN_00588dd0(i32 b);
    void Fn(i32 a, i32 b);
};

struct Unk00589100Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00588e70(i32 a);
    void FUN_00588a20(i32 b);
    char pad[0x230];
    const char *text;
    void Fn(i32 a, i32 *out);
};

int NuAToI(const char *s);

// FUNCTION: LEGOINDY 0x00589100
void Unk00589100Obj::Fn(i32 a, i32 *out) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588a20(0);
        const char *t = text;
        *out = NuAToI(t);
    }
}

struct Unk00589140Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00588e70(i32 a);
    void FUN_00588a20(i32 b);
    char pad[0x230];
    char *text;
    void Fn(i32 a, f32 *out);
};

f32 NuAToF(char *string);

// FUNCTION: LEGOINDY 0x00589140
void Unk00589140Obj::Fn(i32 a, f32 *out) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588a20(0);
        char *t = text;
        *out = NuAToF(t);
    }
}

// FUNCTION: LEGOINDY 0x00589180
void Unk00589180Obj::Fn(i32 a, i32 b) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588dd0(b);
    }
}

struct Unk005890d0Obj {
    virtual void Slot0();
    virtual bool Slot1();
    void FUN_00588e70(i32 a);
    void FUN_00588d10(i32 b, i32 c);
    void Fn(i32 a, i32 b, i32 c);
};

// FUNCTION: LEGOINDY 0x005890d0
void Unk005890d0Obj::Fn(i32 a, i32 b, i32 c) {
    if (Slot1()) {
        FUN_00588e70(a);
        FUN_00588d10(b, c);
    }
}

int NuFileOpen(char *path, int mode);

void NuFileClose(int file);

struct Unk005891b0Str : Unk00587b90Obj {
    // FUNCTION: LEGOINDY 0x005885c0
    Unk005891b0Str(const char *s) {
        cap = 0x100;
        data = tail;
        memset(data, 0, cap);
        len = NuStrLen(s);
        NuStrNCpy(data, s, len + 1);
    }
};

// FUNCTION: LEGOINDY 0x005891b0
i32 Unk00588d10Obj::Load(char *path) {
    ((UnkList00587c40 *)((char *)this + 0x374))->Clear();
    file = NuFileOpen(path, 0);
    if (!file) {
        Unk005891b0Str full(*(const char **)(pad0 + 0xc));
        ((Unk00591b20Buf *)&full)->Append(path);
        file = NuFileOpen(full.data, 0);
    }
    if (file) {
        g_Unk00a8ea60 = 1;
        line = 1;
        col = 0;
        Unk005891b0Str name(path);
        ((Unk00587b90Obj *)((char *)this + 0x114))->Copy(&name);
        while (NuFilePeekCharUnk006b5880(file) >= 0) {
            FUN_00588a20(0);
            while (buf.len > 0) {
                if (NuStrCmp(buf.data, "begin") == 0) {
                    ((Unk00588fa0Obj *)this)->Fn((char *)this + 0x338);
                }
                FUN_00588a20(0);
            }
        }
        NuFileClose(file);
    }
    return file;
}
