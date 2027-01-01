// gameapi/unk_00585c50.cpp: ported from lb1 (tools/mapping/port.py).
#include "gameapi/job_unk.h"

// This file was built without optimisation, the header's inline functions included.
#pragma optimize("", off)
#pragma inline_depth(0)
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <stdio.h>
#include <string.h>

SAGA_DEFINE_VUVEC_CONSTANTS()

Unk5864b0 g_unk00a32048;
i32 g_unk00a8e850;
Unk00586570Obj *g_unk00a8e858;
Unk005856a0Obj *g_unk00a8e85c;
u64 g_unk00a8e860;
i32 g_unk00a8e868;
u32 g_unk00a8e86c[3];
u32 g_unk00a8e878;
u32 g_unk00a8e87c;

void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout);
i32 NuThreadCreate(void *func, void *param, i32 priority);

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

u32 Unk_00585cc0(void) {
    return g_unk00a32040;
}

i32 Unk_00585cd0(const char *name, i32 value) {
    do {
    } while (0);
    g_unk00a31fc0[g_unk00a32044].a = HashStringFNV(name);
    g_unk00a31fc0[g_unk00a32044].b = value;
    g_unk00a32044++;
    return 0;
}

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

i32 Unk_00585e80(void) {
    g_unk00a32040 = 0;
    return 0;
}

void Unk00585e90Obj::Drain() {
    for (u32 i = f804; i != f5c820; i = (i + 1) % 0x100) {
        Unk00585ac0Obj *e = &((Unk00585ac0Obj *)((char *)Unk_005858d0() + 4))[i];
        Unk00585720Obj *o = (Unk00585720Obj *)e->GetF4();
        Unk00585ae0(o);
    }
}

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

i32 Unk00585fb0Obj::GetFirst() {
    return first;
}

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

i32 Unk_00586180(Unk00585720Obj *p) {
    *(i32 *)p = *(i32 *)((char *)Unk_005858d0() + 0x5c808);
    p->SetB4(1);
    (*(i32 *)((char *)Unk_005858d0() + 0x5c808))++;
    ((Unk00586060Obj *)Unk_005858d0())->Fn(0, (Unk005868b0Obj *)p);
    return *(i32 *)p;
}

i32 Unk_005861e0(void) {
    return ((Unk00586060Obj *)Unk_005858d0())->Fn(3, 0);
}

void Unk_00586200(void) {
    g_unk02a17954(g_unk00a8e87c, 1, 0);
}

void Unk_00586220(i32 a) {
    g_unk02a17918(g_unk00a8e87c, a);
}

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
    // NOLINTNEXTLINE(bugprone-infinite-loop)
    while (size_ > 0) {
        *(Unk00590320Block *)page_ = *(Unk00590320Block *)(logLen + sentCount);
        page_[0x1ff] = 0;
        Unk_00586470(page_);
        sentCount += 0x200;
    }
}

void Unk_00586470(char *) {
}

Unk5864b0::Unk5864b0() {
}

Unk00586500Obj::Unk00586500Obj() {
    f0 = 1;
    f4 = 0;
}

void Unk00586570Obj::Init() {
    Reset();
    f5b8 = 0;
    f5bc = 0;
    f8 = (char *)this + 0x134;
}

void Unk00586570Obj::Reset() {
    f9c = 0;
    f4 = 0;
    f5 = 0;
    fac = 0;
}
