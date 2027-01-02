// gameapi/unk_00585590.cpp: ported from lb1.
#include "gameapi/job_unk.h"

// This file was built without optimisation, the header's inline functions included.
#pragma optimize("", off)
#pragma inline_depth(0)
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdio.h>

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0097a6a4 = 50.0f;
char *EdLevelFileExtension = ".led";
f32 BezierLineTolerance = 0.01f;
i32 BezierLineMaxDepth = 2;
f32 g_unk0097a6b4 = 0.1f;

u32 g_unk00a31f10;
Unk0058f760Entry g_unk00a31fc0[16];
u8 g_unk00a32040;
u32 g_unk00a32044;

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

void StreamProcessInit(u32 a) {
    NuStreamProcessManager_Initialize(a);
}

i32 CallUnk_00585e80(void) {
    return Unk_00585e80();
}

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

Unk0058f760Entry *Unk_00585680(i32 index) {
    do {
    } while (0);
    return &g_unk00a31fc0[index];
}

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

void Unk00585720Obj::SetB4(i32 v) {
    *(i32 *)GetB4Addr() = v;
}

char *Unk00585720Obj::GetB4Addr() {
    return &fb4;
}

void Unk00585740Obj::Init() {
    f5c810 = 0;
    f5c814 = 0;
    for (u32 i = 0; i < 0x100; i++) {
        ((Unk00586570Obj *)((char *)this + 0x808 + i * 0x5c0))->Init();
        Unk_005856a0((Unk005856a0Obj *)((char *)this + 0x808 + i * 0x5c0));
    }
}

void DebugPrintJobStatuses(void) {
    // /Od assigns stack slots by name: keep these names.
    i32 a;
    i32 n;
    i32 active;
    i32 b;
    i32 idle;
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

i32 Unk_005858c0(void) {
    return g_unk00a8e850;
}

i32 *Unk_005858d0(void) {
    return (i32 *)&g_unk00a32048;
}

i32 Unk_005858e0(i32 value, u8 invert) {
    i32 sum = 0;
    for (u32 i = 0; i < 0x100; i++) {
        sum += ((Unk005859d0Obj *)(Unk_005858d0() + 1))[i].Compare(value, invert);
    }
    return sum;
}

Unk00586570Obj *Unk00585930(void) {
    Unk00586570Obj *o = 0;
    NuThreadCriticalSectionBegin(g_unk00a32048.pad0);
    o = g_unk00a8e858;
    g_unk00a8e858 = (Unk00586570Obj *)o->f5b4;
    o->Reset();
    return o;
}

Unk00586570Obj *Unk00585970(i32 key) {
    Unk00586570Obj *o = Unk00585930();
    ((Unk005865d0Obj *)o)->Select(key);
    return o;
}

void Unk00585990Obj::Set(i32 a, Unk005868b0Obj *b) {
    if (p) {
        p->Call();
    }
    f0 = a;
    p = b;
}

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

i32 Unk00585720Obj::DerefB4() {
    return *(i32 *)GetB4Addr();
}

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

i32 Unk00585ac0Obj::GetF4() {
    return f4;
}

void Unk00585ae0(Unk00585720Obj *obj) {
    while (obj && obj->IsB4NotThree()) {
        Unk_00586220(1);
        g_unk00a8e860++;
    }
}

i32 Unk00585720Obj::IsB4NotThree() {
    return DerefB4() != 3;
}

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

i32 Unk00585c00Obj::GetF5b8() {
    return f5b8;
}
