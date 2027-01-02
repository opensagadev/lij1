// nu2api/pc_options.cpp: ported from saga-pc.
#include "nu2api/nuwin32/pcapi.h"
#include <stdio.h>
#include <shlobj.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {
    PC_WINDOW_OPTIONS PcWindowOptions;
}
i32 g_unk00920830 = 90;

struct Unk_0051d6b0_s {
    u8 unk_00[0x439];
    u8 value; // 0x439
    u8 Get();
};

// from lb1 legogame/unk_00524ff0.cpp
u8 Unk_0051d6b0_s::Get() {
    return value;
}

struct Unk_0051d6c0_s {
    u8 pad0[0x408 - 0x0];
    u8 value;
    void Set(u8 v);
};

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051d6c0_s::Set(u8 v) {
    value = v;
}

struct Unk_0051d6d0_s {
    u8 pad0[0x453 - 0x0];
    u8 value;
    void Set(u8 v);
};

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051d6d0_s::Set(u8 v) {
    value = v;
}

void PC_WINDOW_OPTIONS::SetDofEnabled(u8 value) {
    dofenabled = value;
}

struct Unk_0051d6f0_s {
    u8 unk_00[0x460];
    u8 value; // 0x460
    void Set(u8 v);
};

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051d6f0_s::Set(u8 v) {
    value = v;
}

struct Unk_lb1x00525e60_s {
    u8 unk_00[0x46e];
    u8 value; // 0x600
    void Set(u8 v);
};

// from lb1 batman/nuwin32_unk.cpp
void Unk_lb1x00525e60_s::Set(u8 v) {
    value = v;
}

struct Unk_0051d710_s {
    u8 unk_00[0x475];
    u8 value47b; // 0x475
    u8 value47c; // 0x476
    void Set(u8 v);
};

// from lb1 legogame/unk_00524ff0.cpp
void Unk_0051d710_s::Set(u8 v) {
    value47b = v;
    value47c = v;
}

struct Unk_0051d730_s {
    u8 unk_00[0x477];
    u8 value; // 0x477
    void Set(u8 v);
};

// from lb1 legogame/pc/d3dCore.cpp
void Unk_0051d730_s::Set(u8 v) {
    value = v;
}

struct Unk_0051d740_s {
    u8 unk_00[0x5d4];
    i32 value; // 0x5d4
    i32 Get();
};

// from lb1 legogame/unk_00524ff0.cpp
i32 Unk_0051d740_s::Get() {
    return value;
}

struct Unk_0051d750_s {
    u8 unk_00[0x5d8];
    i32 value; // 0x5d8
    i32 Get();
};

// from lb1 legogame/unk_00524ff0.cpp
i32 Unk_0051d750_s::Get() {
    return value;
}

struct Unk_0051d760_s {
    u8 unk_00[0x65c];
    i32 value; // 0x65c
    i32 Get();
};

// from lb1 legogame/unk_00524ff0.cpp
i32 Unk_0051d760_s::Get() {
    return value;
}
