// nu2api/nu3d: the two bases that every post filter has (RTTI NuPostFilterGen, vtable 0x869174, and NuPostFilter,
// vtable 0x8696d0). Slot order from saga's NuPostFilterGen.h.

#pragma once

#include "lb1/nu2api/nucore/common.h"

struct nueffecttex_s;
struct nushaderprogram_s;

class NuPostFilterGen {
  public:
    NuPostFilterGen() : enabled(false) {
    }

    virtual ~NuPostFilterGen() {
    }

    virtual void initResources();
    virtual void destroyResources();
    virtual void initTextureResources(i32 width, i32 height);
    virtual void destroyTextureResources();
    virtual void render();
    virtual void reset();
    virtual void resetAll();
    virtual bool isEnabled();

    void releaseAllResources();

    bool enabled; // 0x04
};

class NuPostFilter : public NuPostFilterGen {
  public:
    NuPostFilter() {
    }

    virtual ~NuPostFilter() {
    }

    static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, nushaderprogram_s *program,
                     nueffecttex_s *extra);
    static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);

    static nushaderprogram_s *blurSM1Program;
};
