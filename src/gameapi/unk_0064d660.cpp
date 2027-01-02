// gameapi/unk_0064d660.cpp: ported from lb1.
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"

#include "lb1/gameapi/fade_unk.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk0093ab20 = 5.0f;
f32 g_unk0093ab24 = 10.0f;
f32 g_unk0093ab28 = 1.0f;
f32 g_unk0093ab5c = 0.03f;
f32 g_unk0093ab60 = 0.15f;
f32 g_unk0093ab64 = 0.8f;
f32 g_unk0093ab68 = 1.5f;
f32 g_unk0093ab6c = 8.0f;
f32 g_unk0093ab70 = 0.05f;
f32 g_unk0093ab74 = 0.2f;
f32 g_unk0093ab84 = 0.5f;
f32 g_unk0093ab88 = 0.4f;
f32 g_unk0093ab8c = 2.0f;
f32 g_unk0093ab90 = 1.0f;
i32 FRAMES_TO_WAIT = 1;
i32 g_unk0093ab98 = 1;
i32 g_unk0093ab9c = 20;
f32 g_unk0093aba0 = 0.005f;
f32 g_unk0093aba4 = 720.0f;
f32 SPINFADETIME = 1.0f;
i32 g_unk0093ac68[4] = {-32, -12, 10260, 3592};

// Mac: FadeSystem; starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);
    void Update();

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};
struct nuvec_s;

// Raw view of the current area (((FDWORLD_s *)WORLD) + 0x12c).
struct FDAREA_s {
    u8 pad00[0x64];
    u32 flags; // 0x64
};

struct FDWORLD_s {
    u8 pad000[0x12c];
    FDAREA_s *area; // 0x12c
};
struct WORLDINFO_s;
extern "C" WORLDINFO_s *WORLD;
extern i32 g_unklb1x00acb070;
extern "C" i32 CUTSTOPGAME;
extern "C" FDAREA_s *TITLES_LDATA;
extern i32 g_unk00ad4a70;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

extern "C" void NeedScreenGrab(i32 a);

void DrawSpinScreen(i32 a, f32 t);

extern "C" void DrawFadeScreenWipe(void);

extern "C" void DrawStillScreen(i32 a);

extern "C" void DrawPauseScreenWipe(void);
struct numtl_s;

extern "C" void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *mtl);

extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, numtl_s *mtl);

// numtl_s view: the alpha the cross fade writes.
struct FDMTL_s {
    u8 pad00[0x70];
    f32 alpha; // 0x70
};

numtl_s *GetPauseRndrMtl(void); // returns the pause/still-screen material

extern "C" i32 NuRndrBeginScene(i32 flags);

extern "C" void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

extern "C" void NuRndrGradRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 *colours, FDMTL_s *material);

extern "C" void NuRndrEndScene();
extern "C" numtl_s *ScreenFadeMtl; // fade material

extern i32 wait_till_next_frame;
extern i32 g_unk00ac1664;
extern i32 g_unk00ac16d0;

void FUN_006f3210(i32 *pos, f32 *uv, i32 count, u32 colour, void *material);

struct Unk_lb1x00670d10_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    i32 Get();
};

extern i32 g_unk00acce00;

// from lb1 gameapi/unk_006710d0.cpp
void FadeSystem_PlayWipeSfx() {
    FDAREA_s *area = ((FDWORLD_s *)WORLD)->area;
    if (((FDWORLD_s *)WORLD)->area == 0) {
        return;
    }
    if ((((FDWORLD_s *)WORLD)->area->flags & 0x1000000) && g_unk00acce00 != 0) {
        return;
    }
    if (CUTSTOPGAME != 0) {
        return;
    }
    if (((FDWORLD_s *)WORLD)->area->flags & 0xe0) {
        return;
    }
    if (((FDWORLD_s *)WORLD)->area == (FDAREA_s *)TITLES_LDATA) {
        return;
    }
    GameAudio_PlaySfx(0x36, 0, 0, 0);
}

struct Unk_0064d270_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    i32 Get();
};

i32 Unk_0064d270_s::Get() {
    return value;
}

void Unk_0064d280(i32 value) {
    FRAMES_TO_WAIT = value;
}

void DrawStillScreenWithAlpha(i32 clear, f32 alpha) {
    FDMTL_s *mtl = (FDMTL_s *)GetPauseRndrMtl();
    mtl->alpha = alpha;
    NuRndrBeginScene(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    i32 colour = ((i32)(alpha * 128.0f) << 24) | 0x808080;
    i32 colours[4] = {colour, colour, colour, colour};
    NuRndrGradRectUV2di(g_unk0093ac68[0], g_unk0093ac68[1], g_unk0093ac68[2], g_unk0093ac68[3], 0.0f, 0.0f, 1.0f, 1.0f, colours, mtl);
    NuRndrEndScene();
}

void DrawCurrentScreenWithAlpha(i32 clear, f32 alpha) {
    NuRndrBeginScene(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    NuRndrRect(-48.0f, -28.0f, 1.0f, 10260.0f, 3592.0f, 0.0f, 0.0f, 1.0f, 1.0f, (u32)((1.0f - alpha) * 128.0f) << 24, ScreenFadeMtl);
    NuRndrEndScene();
}

void FadeSystem::Init() {
    fades[0] = 0;
    fades[1] = 0;
    fades[2] = 0;
    fades[3] = 0;
    fades[4] = 0;
    fades[5] = 0;
    fades[6] = 0;
    i34 = 1;
    current = -1;
}

extern "C" f32 FRAMETIME;

void FadeSystem::Update() {
    f32 old_fade = fade;
    i32 type = current;
    if (type == -1) {
        return;
    }

    fade = fade + rate * FRAMETIME;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }

    if (old_fade < 1.0f && fade == 1.0f) {
        busy = 1;
    } else if (busy != 0) {
        --busy;
    }

    if (fades[type] != 0) {
        fades[type]->UpdateFade();
    }
    if (fade == 0.0f || fade == 1.0f) {
        if (fade == 0.0f) {
            current = -1;
        }
        rate = 0.0f;
    }
}

void FadeSystem::Draw() {
    if (current != -1 && g_unk00ad4a70 == 0 && fades[current] != 0) {
        fades[current]->DrawFade();
    }
}

void FadeSystem::SetStage(char stage) {
    flags = stage;
    busy = 0;
    if (current != -1 && fades[current] != 0) {
        fades[current]->InitFade();
    }
}

i32 FadeSystem::AddFade(FadeBase *fade) {
    if (fade == 0) {
        return 0;
    }
    i32 type = fade->GetFadeType();
    fade->Init(this);
    fades[type] = fade;
    return 1;
}

extern i32 g_unk00ad33f0;
extern f32 g_unk00ad3758;

i32 FadeSystem::SetFade(FADETYPE const &type, u32 frames) {
    FADETYPE fade = type;
    if (fade.type != -1 && fades[fade.type] != NULL) {
        if (g_unk00ad33f0 == 1 || g_unk00ad33f0 == 2 || g_unk00ad3758 > 0.0f) {
            fade.type = 3;
        }
        current = fade.type;
        mask = frames;
        return 1;
    }
    current = -1;
    return 0;
}

void Fade::Init(FADEINFO_s *info) {
    this->info = info;
}

void Fade::InitFade() {
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
    } else {
        info->fade = 0.0f;
        info->rate = 2.0f;
    }
}

void Fade::UpdateFade() {
}

void Fade::DrawFade() {
    if (info->fade > 0.0f && ScreenFadeMtl != 0) {
        NuRndrRect2di(0, 0, 0x2800, 0xe00, (u32)(NuSinApprox((i32)((info->fade - 0.0f) * 16384.0f + 49152.0f) + 0x4000) * 128.0f) << 24,
                      ScreenFadeMtl);
    }
}

void BlackWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

void BlackWipe::InitFade() {
    i32 old = info->mask;
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
    } else {
        info->fade = 0.0f;
        info->rate = 2.0f;
    }
    do {
        info->mask = 1 << (qrand() / 0x4000);
    } while (info->mask == old);
}

void BlackWipe::UpdateFade() {
}

void BlackWipe::DrawFade() {
    DrawFadeScreenWipe();
}

void StillScreenWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

void StillScreenWipe::InitFade() {
    i32 old = info->mask;
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
        FadeSystem_PlayWipeSfx();
    } else {
        g_unk00ac1664 = 0;
        info->fade = 1.0f;
        info->rate = 2.0f;
        if (g_unk00ac16d0) {
            NeedScreenGrab(1);
        } else {
            g_unk00ac16d0 = 1;
        }
        wait_till_next_frame = FRAMES_TO_WAIT;
    }
    do {
        info->mask = 1 << (qrand() / 0x4000);
    } while (info->mask == old);
}

void StillScreenWipe::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

void StillScreenWipe::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawStillScreen(1);
        } else {
            DrawPauseScreenWipe();
        }
    }
}

void CrossFade::Init(FADEINFO_s *info) {
    this->info = info;
}

void CrossFade::InitFade() {
    i32 old = info->mask;
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
        FadeSystem_PlayWipeSfx();
    } else {
        g_unk00ac1664 = 0;
        info->fade = 1.0f;
        info->rate = 2.0f;
        if (g_unk00ac16d0) {
            NeedScreenGrab(1);
        } else {
            g_unk00ac16d0 = 1;
        }
        wait_till_next_frame = FRAMES_TO_WAIT;
    }
    do {
        info->mask = 1 << (qrand() / 0x4000);
    } while (info->mask == old);
}

void CrossFade::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

void CrossFade::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawStillScreen(1);
        } else {
            f32 alpha = NuSinApprox((i32)(info->fade * 16384.0f + 32768.0f) + 0x4000) + 1.0f;
            DrawStillScreenWithAlpha(0, alpha);
            g_unk00ac1664 = 0;
        }
    }
}

void BlackCrossFade::Init(FADEINFO_s *info) {
    this->info = info;
}

void BlackCrossFade::InitFade() {
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
        FadeSystem_PlayWipeSfx();
    } else {
        g_unk00ac1664 = 0;
        info->fade = 0.0f;
        info->rate = 2.0f;
        if (g_unk00ac16d0) {
            NeedScreenGrab(1);
        } else {
            g_unk00ac16d0 = 1;
        }
        wait_till_next_frame = FRAMES_TO_WAIT;
    }
}

void BlackCrossFade::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            g_unk00ac1664 = 0;
            f32 alpha = 1.0f - (NuSinApprox((i32)(info->fade * 16384.0f + 32768.0f) + 0x4000) + 1.0f);
            DrawCurrentScreenWithAlpha(0, alpha);
        } else {
            g_unk00ac1664 = 0;
            f32 alpha = 1.0f - (NuSinApprox((i32)(info->fade * 16384.0f + 32768.0f) + 0x4000) + 1.0f);
            DrawCurrentScreenWithAlpha(0, alpha);
        }
    }
}

void BlackCrossFade::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

void StillScreen::Init(FADEINFO_s *info) {
    this->info = info;
}

void StillScreen::InitFade() {
    i32 old = info->mask;
    if (info->flags & 1) {
        info->fade = 0.0f;
        info->rate = 0.0f;
    } else {
        info->fade = 1.0f;
        info->rate = 2.0f;
        NeedScreenGrab(1);
        wait_till_next_frame = FRAMES_TO_WAIT;
    }
    do {
        info->mask = 1 << (qrand() / 0x4000);
    } while (info->mask == old);
}

void StillScreen::UpdateFade() {
    if (info->flags & 2) {
        g_unk00ac1664 = 1;
    }
}

void StillScreen::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawStillScreen(1);
        } else {
            DrawPauseScreenWipe();
        }
    } else {
        wait_till_next_frame--;
    }
}

void DrawSpinScreen(i32 clear, f32 t) {
    FDMTL_s *mtl = (FDMTL_s *)GetPauseRndrMtl();
    NuRndrBeginScene(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    NuRndrRect2di(0, 0, 0x2800, 0xe00, 0x80000000, 0);
    i32 pos[8];
    f32 uv[8] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f};
    t = NuCosApprox((i32)(t * 16384.0 + 32768.0)) + 1.0;
    i32 x;
    i32 y;
    i32 w;
    i32 h;
    for (i32 i = g_unk0093ab9c; i > 0; i--) {
        f32 f = t - (f32)i * g_unk0093aba0;
        f32 s = 1.0f - f;
        if (g_unk0093ab98 == 1) {
            x = -320 - (i32)(f * -320.0);
            y = -112 - (i32)(f * -112.0);
            w = (i32)(s * 640.0);
            h = (i32)(s * 224.0);
        } else if (g_unk0093ab98 == 2) {
            x = -320;
            y = -112;
            w = 640;
            h = 224;
        }
        i32 angle = (i32)(f * g_unk0093aba4 * 65536.0 / 360.0);
        f32 c = NuCosApprox(angle);
        f32 sn = NuSinApprox(angle);
        pos[0] = (i32)((f32)x * c - (f32)y * sn + 320.0);
        pos[1] = (i32)((f32)x * sn + (f32)y * c + 112.0);
        pos[2] = (i32)((f32)(x + w) * c - (f32)y * sn + 320.0);
        pos[3] = (i32)((f32)(x + w) * sn + (f32)y * c + 112.0);
        pos[4] = (i32)((f32)x * c - (f32)(y + h) * sn + 320.0);
        pos[5] = (i32)((f32)x * sn + (f32)(y + h) * c + 112.0);
        pos[6] = (i32)((f32)(x + w) * c - (f32)(y + h) * sn + 320.0);
        pos[7] = (i32)((f32)(x + w) * sn + (f32)(y + h) * c + 112.0);
        for (i32 k = 0; k < 8; k++) {
            pos[k] <<= 4;
        }
        mtl->alpha = 1.0f - (f32)i * 0.1f;
        FUN_006f3210(pos, uv, 4, ((0x80u / i) << 24) | 0x808080, mtl);
    }
    NuRndrEndScene();
}

void SpinWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

void SpinWipe::InitFade() {
    i32 old = info->mask;
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -2.0f;
        FadeSystem_PlayWipeSfx();
    } else {
        g_unk00ac1664 = 0;
        info->fade = 0.0f;
        info->rate = 1.0f / SPINFADETIME;
        if (g_unk00ac16d0) {
            NeedScreenGrab(1);
        } else {
            g_unk00ac16d0 = 1;
        }
        wait_till_next_frame = FRAMES_TO_WAIT;
    }
    do {
        info->mask = 1 << (qrand() / 0x4000);
    } while (info->mask == old);
}

void SpinWipe::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

void SpinWipe::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawSpinScreen(1, info->fade);
        } else {
            DrawFadeScreenWipe();
        }
    }
}
