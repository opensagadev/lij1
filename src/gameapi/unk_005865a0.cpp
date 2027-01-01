// gameapi/unk_005865a0.cpp: ported from lb1.
#include "gameapi/job_unk.h"

// This file was built without optimisation, the header's inline functions included.
#pragma optimize("", off)
#pragma inline_depth(0)
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void Unk005865d0Obj::SelectFirst() {
    f9c = 1;
    Select(*(i32 *)Unk_00585680(0));
}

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

i32 *Unk00586710Obj::GetF8Addr() {
    return &f8;
}

u32 Unk00586730Obj::GetF5() {
    return f5;
}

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

Unk00586570Obj::Unk00586570Obj() {
    Reset();
}
