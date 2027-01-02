// nu2api/nu3d/unk_006d4370.cpp: ported from lb1.
// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// the PC post filters' initResources, which create their shader programs.
// Classes and slot order from RTTI (NuPostFilterGen vtable 0x89766c) and
// saga's NuPostFilterGen.h.

#include "lb1/nu2api/nucore/common.h"

#include <stdarg.h>
#include "lb1/legogame/windowoptions_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"

i32 Unk006d3a70(i32 count, va_list shaders);   // creates a program
extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model
// Shader bytecode blobs.
extern u32 g_unk0083d700[]; // shared fullscreen vertex shader
extern u32 g_unk00863c40[];
extern u32 g_unk00863d90[];
extern u32 g_unk00864050[];
extern u32 g_unk00864260[];
extern u32 g_unk00864518[];
extern u32 g_unk008646a8[];
extern u32 g_unk00864740[];
extern u32 g_unk008649c0[];
extern u32 g_unk00864a68[];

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

extern u8 g_unk00920824;
extern i32 g_unk009cc3f8;
extern u8 g_unk009cc421;

void PCGraphicsError(...); // empty in the release build

struct NuEdgeAAFilterGen : NuPostFilterGen {
    virtual void initResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
    virtual void initResources();
};

// Both take a shader count and that many shader bytecode pointers.
i32 Unk006d3c00(i32 count, ...) {
    va_list args;
    va_start(args, count);
    return Unk006d3a70(count, args);
}

i32 Unk006d3a70(i32 count, va_list shaders);

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
i32 Unk006d3c20(i32 count, ...) {
    va_list args;
    va_start(args, count);
    return Unk006d3a70(count, args);
}

extern u32 g_unk0083d668[];
extern u32 g_unk0083d7b0[];
extern u32 g_unk0083d8f8[];
extern u32 g_unk0083d9a0[];
extern u32 g_unk0083dae0[];
extern u32 g_unk0083db88[];
extern u32 g_unk0083dc38[];
extern u32 g_unk0083de78[];
extern u32 g_unk0083e070[];
extern u32 g_unk0083e140[];
extern u32 g_unk0083e1f0[];
extern u32 g_unk0083e2c0[];
extern u32 g_unk0083e440[];
extern u32 g_unk0083e648[];
extern u32 g_unk0083e7a8[];
extern i32 g_unk029f3a88;
extern i32 g_unk029f3a94;
extern i32 g_unk029f3a98;
extern i32 g_unk029f3aa0;
extern i32 g_unk029f3aa4;
extern i32 g_unk029f3aa8;
extern i32 g_unk029f3aac;
extern i32 g_unk029f3ab0;
extern i32 g_unk029ddce8;
extern i32 g_unk029ddcec;
extern i32 g_unk029ddcf0;
extern i32 g_unk029ddcf4;

void Unk_006d7370(void);

void InitPostFilterPrograms(u32 *unused0, i32 unused1, u32 unused2, u32 unused3) {
    Unk_006d7370();
    g_unk029f3a88 = Unk006d3c00(2, g_unk0083d668, g_unk0083db88);
    g_unk029f3a98 = 0;
    g_unk029f3aa0 = 0;
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        g_unk029f3aa4 = Unk006d3c00(2, g_unk0083dc38, g_unk0083de78);
        g_unk029f3aa8 = Unk006d3c00(2, g_unk0083e070, g_unk0083e140);
    }
    g_unk029f3a94 = 0;
    g_unk029f3ab0 = Unk006d3c00(2, g_unk0083d668, g_unk0083dae0);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        g_unk029f3aac = Unk006d3c00(2, g_unk0083d7b0, g_unk0083d8f8);
    } else {
        g_unk029f3aac = Unk006d3c00(2, g_unk0083d9a0, g_unk0083dae0);
    }
    g_unk029ddce8 = Unk006d3c00(2, g_unk0083e2c0, g_unk0083e440);
    g_unk029ddcec = Unk006d3c00(2, g_unk0083e1f0, g_unk0083e140);
    if (PCDeviceHardwareVertexProcessingPC >= 4) {
        g_unk029ddcf0 = Unk006d3c00(2, g_unk0083d700, g_unk0083e648);
        g_unk029ddcf4 = Unk006d3c00(2, g_unk0083d700, g_unk0083e7a8);
    }
}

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

extern PC_WINDOW_OPTIONS PcWindowOptions;

extern u32 g_unk00841990[];
extern u32 g_unk008427b8[];
extern u32 g_unk00841a88[];
extern u32 g_unk008429e0[];
extern u32 g_unk0083ff48[];
extern u32 g_unk008410c0[];
extern u32 g_unk00841280[];
extern u32 g_unk00841528[];
extern u32 g_unk008416e8[];
extern u32 g_unk00842288[];
extern u32 g_unk008424b0[];
extern u32 g_unk00840910[];
extern u32 g_unk00840a90[];
extern u32 g_unk00840ce8[];
extern u32 g_unk00840e68[];
extern u32 g_unk00841d58[];
extern u32 g_unk00841f80[];
extern u32 g_unk00840040[];
extern u32 g_unk00840200[];
extern u32 g_unk008404a8[];
extern u32 g_unk00840668[];
extern u32 g_unk00842ce8[];
extern u32 g_unk0083e960[];
extern u32 g_unk0083ec00[];
extern u32 g_unk0083eef8[];
extern u32 g_unk0083edd8[];
extern u32 g_unk0083f310[];
extern u32 g_unk0083f3f0[];
extern u32 g_unk0083f548[];
extern u32 g_unk0083f660[];
extern u32 g_unk0083f910[];
extern u32 g_unk0083fb28[];
extern u32 g_unk0083fa38[];

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void NuMainFilter::initResources() {
    NuMainFilterGen::initResources();
    if (PcWindowOptions.usehires) {
        if (g_unk009cc3f8 != 0) {
            if (!g_unk009cc421) {
                f1c = Unk006d3c00(2, g_unk00841990, g_unk008427b8);
                f24 = Unk006d3c00(2, g_unk00841a88, g_unk008429e0);
                program = Unk006d3c00(2, g_unk0083ff48, g_unk008410c0);
                f10 = Unk006d3c00(2, g_unk0083ff48, g_unk00841280);
                f14 = Unk006d3c00(2, g_unk0083ff48, g_unk00841528);
                f18 = Unk006d3c00(2, g_unk0083ff48, g_unk008416e8);
            } else {
                f1c = Unk006d3c00(2, g_unk00841990, g_unk00842288);
                f24 = Unk006d3c00(2, g_unk00841a88, g_unk008424b0);
                program = Unk006d3c00(2, g_unk0083ff48, g_unk00840910);
                f10 = Unk006d3c00(2, g_unk0083ff48, g_unk00840a90);
                f14 = Unk006d3c00(2, g_unk0083ff48, g_unk00840ce8);
                f18 = Unk006d3c00(2, g_unk0083ff48, g_unk00840e68);
            }
        } else if (!PcWindowOptions.allowvendorextensions || !g_unk009cc421) {
            f1c = Unk006d3c00(2, g_unk00841990, g_unk00841d58);
            f24 = Unk006d3c00(2, g_unk00841a88, g_unk00841f80);
            program = Unk006d3c00(2, g_unk0083ff48, g_unk00840040);
            f10 = Unk006d3c00(2, g_unk0083ff48, g_unk00840200);
            f14 = Unk006d3c00(2, g_unk0083ff48, g_unk008404a8);
            f18 = Unk006d3c00(2, g_unk0083ff48, g_unk00840668);
        } else {
            PCGraphicsError();
        }
        f44 = Unk006d3c00(2, g_unk0083dc38, g_unk00842ce8);
        if (PcWindowOptions.usehires) {
            f20 = Unk006d3c00(2, g_unk0083e960, g_unk0083ec00);
            f28 = Unk006d3c00(2, g_unk0083eef8, g_unk0083ec00);
            f150 = Unk006d3c00(2, g_unk0083e960, g_unk0083edd8);
            f154 = Unk006d3c00(2, g_unk0083eef8, g_unk0083edd8);
            f50 = Unk006d3c00(2, g_unk0083f310, g_unk0083f3f0);
            f48 = Unk006d3c00(2, g_unk0083d668, g_unk0083f548);
            f158 = 0x82;
            f15c = 0x88;
            f160 = 0x89;
            f164 = 0x8a;
            return;
        }
    }
    f20 = Unk006d3c00(2, g_unk0083f660, g_unk0083f910);
    f28 = Unk006d3c00(2, g_unk0083fb28, g_unk0083f910);
    f150 = Unk006d3c00(2, g_unk0083f660, g_unk0083fa38);
    f154 = Unk006d3c00(2, g_unk0083fb28, g_unk0083fa38);
    f158 = 0;
    f15c = 1;
    f160 = 2;
    f164 = 3;
}

extern u32 g_unk00842fa8[];
extern u32 g_unk00843110[];
extern u32 g_unk00843378[];
extern u32 g_unk00843608[];
extern u32 g_unk00844aa8[];
extern u32 g_unk00846000[];
extern u32 g_unk00846b70[];
extern u32 g_unk00847828[];
extern u32 g_unk00848b40[];
extern u32 g_unk00849f18[];
extern u32 g_unk0084a9d8[];
extern u32 g_unk0084b5e8[];
extern u32 g_unk0084ca88[];
extern u32 g_unk0084dfe0[];
extern u32 g_unk0084eb50[];
extern u32 g_unk0084f808[];
extern u32 g_unk00850bf0[];
extern u32 g_unk00852098[];
extern u32 g_unk00852c08[];
extern u32 g_unk008538c0[];
extern u32 g_unk00854880[];
extern u32 g_unk00855728[];
extern u32 g_unk008566e8[];
extern u32 g_unk00857660[];
extern u32 g_unk008586c8[];
extern u32 g_unk00859618[];
extern u32 g_unk0085a680[];
extern u32 g_unk0085b6a0[];
extern u32 g_unk0085c758[];
extern u32 g_unk0085d6f8[];
extern u32 g_unk0085e7b0[];
extern u32 g_unk0085f820[];
extern u32 g_unk00860980[];
extern u32 g_unk008619c8[];
extern u32 g_unk00862b28[];
extern u8 g_unk009cc420;
extern i32 g_unk029ddd04;
extern i32 g_unk029f3acc;
extern i32 g_unk029f3ad0;
extern i32 g_unk029f3ad4;
extern i32 g_unk029f3ad8;
extern i32 g_unk029f3adc;
extern i32 g_unk029f3ae0;
extern i32 g_unk029f3ae4;
extern i32 g_unk029f3aec;
extern i32 g_unk029f3af0;

struct NuDeferredFilterGen : NuPostFilterGen {
    virtual void initResources();
};

struct NuDeferredFilter : NuDeferredFilterGen {
    virtual void initResources();
};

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
        PCGraphicsError();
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

void NuMotionAccumFilter::initResources() {
    NuMotionAccumFilterGen::initResources();
    program = Unk006d3c00(2, g_unk0083d700, g_unk00863c40);
}

void NuSpeedBlurFilter::initResources() {
    NuSpeedBlurFilterGen::initResources();
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        program = Unk006d3c00(2, g_unk00863d90, g_unk00864050);
        i1c = 0x80;
    } else {
        program = Unk006d3c00(2, g_unk00864260, g_unk00864518);
        i1c = 0;
    }
}

void NuProcessColourFilter::initResources() {
    NuProcessColourFilterGen::initResources();
    if (PCDeviceHardwareVertexProcessingPC > 1) {
        program = Unk006d3c00(2, g_unk008646a8, g_unk00864740);
        i18 = 0x1e;
    } else {
        program = Unk006d3c00(2, g_unk008649c0, g_unk00864a68);
        i18 = 0;
    }
}

extern u32 g_unk0083d700[];
extern u32 g_unk00864bb8[];

// from lb1 nu2api/nu3d/unk_006e8ec0.cpp
void NuEdgeAAFilter::initResources() {
    NuEdgeAAFilterGen::initResources();
    program = Unk006d3c00(2, g_unk0083d700, g_unk00864bb8);
}
