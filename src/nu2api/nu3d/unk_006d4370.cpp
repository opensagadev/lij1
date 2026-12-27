// nu2api/nu3d/unk_006d4370.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// the PC post filters' initResources, which create their shader programs.
// Classes and slot order from RTTI (NuPostFilterGen vtable 0x89766c) and
// saga's NuPostFilterGen.h.

#include "lb1/nu2api/nucore/common.h"

#include <stdarg.h>

i32 Unk006d3a70(i32 count, va_list shaders); // creates a program
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4; // pixel shader model
// Shader bytecode blobs.
// GLOBAL: LEGOINDY 0x0083d700
extern u8 g_unk0083d700[]; // shared fullscreen vertex shader
// GLOBAL: LEGOINDY 0x00863c40
extern u8 g_unk00863c40[];
// GLOBAL: LEGOINDY 0x00863d90
extern u8 g_unk00863d90[];
// GLOBAL: LEGOINDY 0x00864050
extern u8 g_unk00864050[];
// GLOBAL: LEGOINDY 0x00864260
extern u8 g_unk00864260[];
// GLOBAL: LEGOINDY 0x00864518
extern u8 g_unk00864518[];
// GLOBAL: LEGOINDY 0x008646a8
extern u8 g_unk008646a8[];
// GLOBAL: LEGOINDY 0x00864740
extern u8 g_unk00864740[];
// GLOBAL: LEGOINDY 0x008649c0
extern u8 g_unk008649c0[];
// GLOBAL: LEGOINDY 0x00864a68
extern u8 g_unk00864a68[];

struct NuPostFilterGen {
    virtual ~NuPostFilterGen();
    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    bool enabled; // 0x04
    i32 program;  // 0x08
};

struct NuMotionAccumFilterGen : NuPostFilterGen {
    virtual void initResources();
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
    virtual void initResources();
};

struct NuSpeedBlurFilterGen : NuPostFilterGen {
    virtual void initResources();

    u8 pad0c[0x1c - 0xc];
    i32 i1c; // 0x1c
};

struct NuSpeedBlurFilter : NuSpeedBlurFilterGen {
    virtual void initResources();
};

struct NuProcessColourFilterGen : NuPostFilterGen {
    virtual void initResources();

    u8 pad0c[0x18 - 0xc];
    i32 i18; // 0x18
};

struct NuProcessColourFilter : NuProcessColourFilterGen {
    virtual void initResources();
};

struct NuSSAOFilterGen : NuPostFilterGen {
    virtual void initResources();

    i32 program2; // 0x0c
};

struct NuSSAOFilter : NuSSAOFilterGen {
    virtual void initResources();
};

// GLOBAL: LEGOINDY 0x00920824
extern u8 g_unk00920824;
// GLOBAL: LEGOINDY 0x009cc3f8
extern i32 g_unk009cc3f8;
// GLOBAL: LEGOINDY 0x009cc421
extern u8 g_unk009cc421;

void Unk_006babb0(...); // empty in the release build

struct NuEdgeAAFilterGen : NuPostFilterGen {
    virtual void initResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
    virtual void initResources();
};

// Both take a shader count and that many shader bytecode pointers.
// FUNCTION: LEGOINDY 0x006d3c00
i32 Unk006d3c00(i32 count, ...) {
    va_list args;
    va_start(args, count);
    return Unk006d3a70(count, args);
}

// GLOBAL: LEGOINDY 0x0083d668
extern u8 g_unk0083d668[];
// GLOBAL: LEGOINDY 0x0083d7b0
extern u8 g_unk0083d7b0[];
// GLOBAL: LEGOINDY 0x0083d8f8
extern u8 g_unk0083d8f8[];
// GLOBAL: LEGOINDY 0x0083d9a0
extern u8 g_unk0083d9a0[];
// GLOBAL: LEGOINDY 0x0083dae0
extern u8 g_unk0083dae0[];
// GLOBAL: LEGOINDY 0x0083db88
extern u8 g_unk0083db88[];
// GLOBAL: LEGOINDY 0x0083dc38
extern u8 g_unk0083dc38[];
// GLOBAL: LEGOINDY 0x0083de78
extern u8 g_unk0083de78[];
// GLOBAL: LEGOINDY 0x0083e070
extern u8 g_unk0083e070[];
// GLOBAL: LEGOINDY 0x0083e140
extern u8 g_unk0083e140[];
// GLOBAL: LEGOINDY 0x0083e1f0
extern u8 g_unk0083e1f0[];
// GLOBAL: LEGOINDY 0x0083e2c0
extern u8 g_unk0083e2c0[];
// GLOBAL: LEGOINDY 0x0083e440
extern u8 g_unk0083e440[];
// GLOBAL: LEGOINDY 0x0083e648
extern u8 g_unk0083e648[];
// GLOBAL: LEGOINDY 0x0083e7a8
extern u8 g_unk0083e7a8[];
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4;
// GLOBAL: LEGOINDY 0x029f3a88
extern i32 g_unk029f3a88;
// GLOBAL: LEGOINDY 0x029f3a94
extern i32 g_unk029f3a94;
// GLOBAL: LEGOINDY 0x029f3a98
extern i32 g_unk029f3a98;
// GLOBAL: LEGOINDY 0x029f3aa0
extern i32 g_unk029f3aa0;
// GLOBAL: LEGOINDY 0x029f3aa4
extern i32 g_unk029f3aa4;
// GLOBAL: LEGOINDY 0x029f3aa8
extern i32 g_unk029f3aa8;
// GLOBAL: LEGOINDY 0x029f3aac
extern i32 g_unk029f3aac;
// GLOBAL: LEGOINDY 0x029f3ab0
extern i32 g_unk029f3ab0;
// GLOBAL: LEGOINDY 0x029ddce8
extern i32 g_unk029ddce8;
// GLOBAL: LEGOINDY 0x029ddcec
extern i32 g_unk029ddcec;
// GLOBAL: LEGOINDY 0x029ddcf0
extern i32 g_unk029ddcf0;
// GLOBAL: LEGOINDY 0x029ddcf4
extern i32 g_unk029ddcf4;

void Unk_006d7370(void);

// FUNCTION: LEGOINDY 0x006d3c40
void InitPostFilterPrograms(u32 *unused0, i32 unused1, u32 unused2, u32 unused3) {
    Unk_006d7370();
    g_unk029f3a88 = Unk006d3c00(2, g_unk0083d668, g_unk0083db88);
    g_unk029f3a98 = 0;
    g_unk029f3aa0 = 0;
    if (g_unk009cc4c4 > 1) {
        g_unk029f3aa4 = Unk006d3c00(2, g_unk0083dc38, g_unk0083de78);
        g_unk029f3aa8 = Unk006d3c00(2, g_unk0083e070, g_unk0083e140);
    }
    g_unk029f3a94 = 0;
    g_unk029f3ab0 = Unk006d3c00(2, g_unk0083d668, g_unk0083dae0);
    if (g_unk009cc4c4 >= 4) {
        g_unk029f3aac = Unk006d3c00(2, g_unk0083d7b0, g_unk0083d8f8);
    } else {
        g_unk029f3aac = Unk006d3c00(2, g_unk0083d9a0, g_unk0083dae0);
    }
    g_unk029ddce8 = Unk006d3c00(2, g_unk0083e2c0, g_unk0083e440);
    g_unk029ddcec = Unk006d3c00(2, g_unk0083e1f0, g_unk0083e140);
    if (g_unk009cc4c4 >= 4) {
        g_unk029ddcf0 = Unk006d3c00(2, g_unk0083d700, g_unk0083e648);
        g_unk029ddcf4 = Unk006d3c00(2, g_unk0083d700, g_unk0083e7a8);
    }
}

// GLOBAL: LEGOINDY 0x00842fa8
extern u8 g_unk00842fa8[];
// GLOBAL: LEGOINDY 0x00843110
extern u8 g_unk00843110[];
// GLOBAL: LEGOINDY 0x00843378
extern u8 g_unk00843378[];
// GLOBAL: LEGOINDY 0x00843608
extern u8 g_unk00843608[];
// GLOBAL: LEGOINDY 0x00844aa8
extern u8 g_unk00844aa8[];
// GLOBAL: LEGOINDY 0x00846000
extern u8 g_unk00846000[];
// GLOBAL: LEGOINDY 0x00846b70
extern u8 g_unk00846b70[];
// GLOBAL: LEGOINDY 0x00847828
extern u8 g_unk00847828[];
// GLOBAL: LEGOINDY 0x00848b40
extern u8 g_unk00848b40[];
// GLOBAL: LEGOINDY 0x00849f18
extern u8 g_unk00849f18[];
// GLOBAL: LEGOINDY 0x0084a9d8
extern u8 g_unk0084a9d8[];
// GLOBAL: LEGOINDY 0x0084b5e8
extern u8 g_unk0084b5e8[];
// GLOBAL: LEGOINDY 0x0084ca88
extern u8 g_unk0084ca88[];
// GLOBAL: LEGOINDY 0x0084dfe0
extern u8 g_unk0084dfe0[];
// GLOBAL: LEGOINDY 0x0084eb50
extern u8 g_unk0084eb50[];
// GLOBAL: LEGOINDY 0x0084f808
extern u8 g_unk0084f808[];
// GLOBAL: LEGOINDY 0x00850bf0
extern u8 g_unk00850bf0[];
// GLOBAL: LEGOINDY 0x00852098
extern u8 g_unk00852098[];
// GLOBAL: LEGOINDY 0x00852c08
extern u8 g_unk00852c08[];
// GLOBAL: LEGOINDY 0x008538c0
extern u8 g_unk008538c0[];
// GLOBAL: LEGOINDY 0x00854880
extern u8 g_unk00854880[];
// GLOBAL: LEGOINDY 0x00855728
extern u8 g_unk00855728[];
// GLOBAL: LEGOINDY 0x008566e8
extern u8 g_unk008566e8[];
// GLOBAL: LEGOINDY 0x00857660
extern u8 g_unk00857660[];
// GLOBAL: LEGOINDY 0x008586c8
extern u8 g_unk008586c8[];
// GLOBAL: LEGOINDY 0x00859618
extern u8 g_unk00859618[];
// GLOBAL: LEGOINDY 0x0085a680
extern u8 g_unk0085a680[];
// GLOBAL: LEGOINDY 0x0085b6a0
extern u8 g_unk0085b6a0[];
// GLOBAL: LEGOINDY 0x0085c758
extern u8 g_unk0085c758[];
// GLOBAL: LEGOINDY 0x0085d6f8
extern u8 g_unk0085d6f8[];
// GLOBAL: LEGOINDY 0x0085e7b0
extern u8 g_unk0085e7b0[];
// GLOBAL: LEGOINDY 0x0085f820
extern u8 g_unk0085f820[];
// GLOBAL: LEGOINDY 0x00860980
extern u8 g_unk00860980[];
// GLOBAL: LEGOINDY 0x008619c8
extern u8 g_unk008619c8[];
// GLOBAL: LEGOINDY 0x00862b28
extern u8 g_unk00862b28[];
// GLOBAL: LEGOINDY 0x009cc420
extern u8 g_unk009cc420;
// GLOBAL: LEGOINDY 0x029ddd04
extern i32 g_unk029ddd04;
// GLOBAL: LEGOINDY 0x029f3acc
extern i32 g_unk029f3acc;
// GLOBAL: LEGOINDY 0x029f3ad0
extern i32 g_unk029f3ad0;
// GLOBAL: LEGOINDY 0x029f3ad4
extern i32 g_unk029f3ad4;
// GLOBAL: LEGOINDY 0x029f3ad8
extern i32 g_unk029f3ad8;
// GLOBAL: LEGOINDY 0x029f3adc
extern i32 g_unk029f3adc;
// GLOBAL: LEGOINDY 0x029f3ae0
extern i32 g_unk029f3ae0;
// GLOBAL: LEGOINDY 0x029f3ae4
extern i32 g_unk029f3ae4;
// GLOBAL: LEGOINDY 0x029f3aec
extern i32 g_unk029f3aec;
// GLOBAL: LEGOINDY 0x029f3af0
extern i32 g_unk029f3af0;

struct NuMainFilterGen : NuPostFilterGen {
    virtual void initResources();

    i32 f0c;
    i32 f10;
    i32 f14;
    i32 f18;
    i32 f1c;
    i32 f20;
    i32 f24;
    i32 f28;
    i32 f2c;
    i32 f30[5];
    i32 f44;
    i32 f48;
    i32 f4c;
    i32 f50;
    i32 f54[63];
    i32 f150;
    i32 f154;
    i32 f158;
    i32 f15c;
    i32 f160;
    i32 f164;
};

struct NuMainFilter : NuMainFilterGen {
    virtual void initResources();
};

struct NuDeferredFilterGen : NuPostFilterGen {
    virtual void initResources();
};

struct NuDeferredFilter : NuDeferredFilterGen {
    virtual void initResources();
};

// FUNCTION: LEGOINDY 0x006d4050
void NuDeferredFilter::initResources() {
    NuDeferredFilterGen::initResources();
    g_unk029f3ae4 = g_unk029ddd04 = Unk006d3c00(2, g_unk0083d700, g_unk00843110);
    if (g_unk009cc3f8 != 0) {
        if (!g_unk009cc420) {
            if (!g_unk009cc421) {
                g_unk029f3acc = Unk006d3c00(2, g_unk00842fa8, g_unk0084b5e8);
                g_unk029f3ad0 = Unk006d3c00(2, g_unk00843378, g_unk00855728);
                g_unk029f3ad4 = Unk006d3c00(2, g_unk00843378, g_unk0085d6f8);
                g_unk029f3ad8 = Unk006d3c00(2, g_unk00842fa8, g_unk0084ca88);
                g_unk029f3adc = Unk006d3c00(2, g_unk00843378, g_unk00859618);
                g_unk029f3ae0 = Unk006d3c00(2, g_unk00843378, g_unk008619c8);
                g_unk029f3aec = Unk006d3c00(2, g_unk00843378, g_unk0084dfe0);
                g_unk029f3af0 = Unk006d3c00(2, g_unk00843378, g_unk0084eb50);
            } else {
                g_unk029f3acc = Unk006d3c00(2, g_unk00842fa8, g_unk00847828);
                g_unk029f3ad0 = Unk006d3c00(2, g_unk00843378, g_unk00854880);
                g_unk029f3ad4 = Unk006d3c00(2, g_unk00843378, g_unk0085c758);
                g_unk029f3ad8 = Unk006d3c00(2, g_unk00842fa8, g_unk00848b40);
                g_unk029f3adc = Unk006d3c00(2, g_unk00843378, g_unk008586c8);
                g_unk029f3ae0 = Unk006d3c00(2, g_unk00843378, g_unk00860980);
                g_unk029f3aec = Unk006d3c00(2, g_unk00843378, g_unk00849f18);
                g_unk029f3af0 = Unk006d3c00(2, g_unk00843378, g_unk0084a9d8);
            }
            return;
        }
    } else if (!g_unk009cc420 && !g_unk009cc421) {
        g_unk029f3acc = Unk006d3c00(2, g_unk00842fa8, g_unk0084f808);
        g_unk029f3ad0 = Unk006d3c00(2, g_unk00843378, g_unk008566e8);
        g_unk029f3ad4 = Unk006d3c00(2, g_unk00843378, g_unk0085e7b0);
        g_unk029f3ad8 = Unk006d3c00(2, g_unk00842fa8, g_unk00850bf0);
        g_unk029f3adc = Unk006d3c00(2, g_unk00843378, g_unk0085a680);
        g_unk029f3ae0 = Unk006d3c00(2, g_unk00843378, g_unk00862b28);
        g_unk029f3aec = Unk006d3c00(2, g_unk00843378, g_unk00852098);
        g_unk029f3af0 = Unk006d3c00(2, g_unk00843378, g_unk00852c08);
        return;
    }
    if (g_unk00920824 && (g_unk009cc3f8 != 0 || !g_unk009cc420 || g_unk009cc421)) {
        Unk_006babb0();
        return;
    }
    g_unk029f3acc = Unk006d3c00(2, g_unk00842fa8, g_unk00843608);
    g_unk029f3ad0 = Unk006d3c00(2, g_unk00843378, g_unk008538c0);
    g_unk029f3ad4 = Unk006d3c00(2, g_unk00843378, g_unk0085b6a0);
    g_unk029f3ad8 = Unk006d3c00(2, g_unk00842fa8, g_unk00844aa8);
    g_unk029f3adc = Unk006d3c00(2, g_unk00843378, g_unk00857660);
    g_unk029f3ae0 = Unk006d3c00(2, g_unk00843378, g_unk0085f820);
    g_unk029f3aec = Unk006d3c00(2, g_unk00843378, g_unk00846000);
    g_unk029f3af0 = Unk006d3c00(2, g_unk00843378, g_unk00846b70);
}

// FUNCTION: LEGOINDY 0x006d4370
void NuMotionAccumFilter::initResources() {
    NuMotionAccumFilterGen::initResources();
    program = Unk006d3c00(2, g_unk0083d700, g_unk00863c40);
}

// FUNCTION: LEGOINDY 0x006d43a0
void NuSpeedBlurFilter::initResources() {
    NuSpeedBlurFilterGen::initResources();
    if (g_unk009cc4c4 > 1) {
        program = Unk006d3c00(2, g_unk00863d90, g_unk00864050);
        i1c = 0x80;
    } else {
        program = Unk006d3c00(2, g_unk00864260, g_unk00864518);
        i1c = 0;
    }
}

// FUNCTION: LEGOINDY 0x006d4400
void NuProcessColourFilter::initResources() {
    NuProcessColourFilterGen::initResources();
    if (g_unk009cc4c4 > 1) {
        program = Unk006d3c00(2, g_unk008646a8, g_unk00864740);
        i18 = 0x1e;
    } else {
        program = Unk006d3c00(2, g_unk008649c0, g_unk00864a68);
        i18 = 0;
    }
}
