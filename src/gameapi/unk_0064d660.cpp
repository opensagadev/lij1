// gameapi/unk_0064d660.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/gameapi/gameapi_types.h"

static f32 NuCosApprox(i32 angle);

#include "lb1/gameapi/fade_unk.h"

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
extern WORLDINFO_s *WORLD;
extern i32 g_unklb1x00acb070;
extern i32 g_unk00ace878;
extern FDAREA_s *g_unk00acc92c;
// GLOBAL: LEGOINDY 0x00ad4a70
extern i32 g_unk00ad4a70;

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);

void NeedScreenGrab(i32 a);

void DrawSpinScreen(i32 a, f32 t);

extern "C" void DrawFadeScreenWipe(void);

void DrawStillScreen(i32 a);

extern "C" void DrawPauseScreenWipe(void);
struct numtl_s;

void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *mtl);

void Unk006f2780(f32 x, f32 y, f32 z, f32 w, f32 h, f32 u0, f32 v0, f32 u1, f32 v1, u32 colour, numtl_s *mtl);

// numtl_s view: the alpha the cross fade writes.
struct FDMTL_s {
    u8 pad00[0x70];
    f32 alpha; // 0x70
};

numtl_s *GetPauseRndrMtl(void); // returns the pause/still-screen material

i32 NuRndrBeginScene(i32 flags);

void NuRndrClear(i32 clear_flags, i32 background_colour, f32 alpha);

void NuRndrGradRectUV2di(i32 x, i32 y, i32 width, i32 height, f32 u0, f32 v0, f32 u1, f32 v1, i32 *colours, FDMTL_s *material);

void NuRndrEndScene();
// GLOBAL: LEGOINDY 0x0093ac68
extern i32 g_unk0093ac68[4]; // cross fade rect: x, y, width, height
// GLOBAL: LEGOINDY 0x00ac1620
extern numtl_s *g_unk00ac1620; // fade material

// FUNCTION: LEGOINDY 0x0064d1a0
static f32 NuSinApprox(i32 angle);
// GLOBAL: LEGOINDY 0x00ad4a6c
extern i32 wait_till_next_frame;
// GLOBAL: LEGOINDY 0x00ac1664
extern i32 g_unk00ac1664;
// GLOBAL: LEGOINDY 0x00ac16d0
extern i32 g_unk00ac16d0;
// GLOBAL: LEGOINDY 0x0093ab94
extern i32 FRAMES_TO_WAIT;
// GLOBAL: LEGOINDY 0x0093aba8
extern f32 SPINFADETIME;
// GLOBAL: LEGOINDY 0x0093ab98
extern i32 g_unk0093ab98; // spin wipe mode
// GLOBAL: LEGOINDY 0x0093ab9c
extern i32 g_unk0093ab9c; // spin wipe copy count
// GLOBAL: LEGOINDY 0x0093aba0
extern f32 g_unk0093aba0; // spin wipe delay between copies
// GLOBAL: LEGOINDY 0x0093aba4
extern f32 g_unk0093aba4; // spin wipe angle in degrees

void FUN_006f3210(i32 *pos, f32 *uv, i32 count, u32 colour, void *material);

struct Unk_lb1x00670d10_s {
    u8 unk_00[0x34];
    i32 value; // 0x34
    i32 Get();
};

// Not paired with a LIJ1 address: the functions here need it.
void FadeSystem_PlayWipeSfx() {
    FDAREA_s *area = ((FDWORLD_s *)WORLD)->area;
    if (((FDWORLD_s *)WORLD)->area == 0) {
        return;
    }
    if ((((FDWORLD_s *)WORLD)->area->flags & 0x1000000) && g_unklb1x00acb070 != 0) {
        return;
    }
    if (g_unk00ace878 != 0) {
        return;
    }
    if (((FDWORLD_s *)WORLD)->area->flags & 0xe0) {
        return;
    }
    if (((FDWORLD_s *)WORLD)->area == g_unk00acc92c) {
        return;
    }
    GameAudio_PlaySfx(0x40, 0, 0, 0);
}

// FUNCTION: LEGOINDY 0x0064d2e0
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

// FUNCTION: LEGOINDY 0x0064d390
void DrawCurrentScreenWithAlpha(i32 clear, f32 alpha) {
    NuRndrBeginScene(1);
    if (clear != 0) {
        NuRndrClear(0x500, 0, 1.0f);
    }
    Unk006f2780(-48.0f, -28.0f, 1.0f, 10260.0f, 3592.0f, 0.0f, 0.0f, 1.0f, 1.0f, (u32)((1.0f - alpha) * 128.0f) << 24, g_unk00ac1620);
    NuRndrEndScene();
}

// FUNCTION: LEGOINDY 0x0064d450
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

// GLOBAL: LEGOINDY 0x00a90c28
extern f32 FRAMETIME;

// FUNCTION: LEGOINDY 0x0064d480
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

// FUNCTION: LEGOINDY 0x0064d560
void FadeSystem::Draw() {
    if (current != -1 && g_unk00ad4a70 == 0 && fades[current] != 0) {
        fades[current]->DrawFade();
    }
}

// FUNCTION: LEGOINDY 0x0064d590
void FadeSystem::SetStage(char stage) {
    flags = stage;
    busy = 0;
    if (current != -1 && fades[current] != 0) {
        fades[current]->InitFade();
    }
}

// FUNCTION: LEGOINDY 0x0064d5c0
i32 FadeSystem::AddFade(FadeBase *fade) {
    if (fade == 0) {
        return 0;
    }
    i32 type = fade->GetFadeType();
    fade->Init(this);
    fades[type] = fade;
    return 1;
}

// FUNCTION: LEGOINDY 0x0064d660
void Fade::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064d670
void Fade::InitFade() {
    if (info->flags & 1) {
        info->fade = 1.0f;
        info->rate = -1.3333334f;
    } else {
        info->fade = 0.0f;
        info->rate = 2.0f;
    }
}

// FUNCTION: LEGOINDY 0x0064d6a0
void Fade::UpdateFade() {
}

// FUNCTION: LEGOINDY 0x0064d6b0
void Fade::DrawFade() {
    if (info->fade > 0.0f && g_unk00ac1620 != 0) {
        NuRndrRect2di(0, 0, 0x2800, 0xe00, (u32)(NuSinApprox((i32)((info->fade - 0.0f) * 16384.0f + 49152.0f) + 0x4000) * 128.0f) << 24,
                      g_unk00ac1620);
    }
}

// FUNCTION: LEGOINDY 0x0064d740
void BlackWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064d750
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

// FUNCTION: LEGOINDY 0x0064d7b0
void BlackWipe::UpdateFade() {
}

// FUNCTION: LEGOINDY 0x0064d7c0
void BlackWipe::DrawFade() {
    DrawFadeScreenWipe();
}

// FUNCTION: LEGOINDY 0x0064d7d0
void StillScreenWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064d7e0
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

// FUNCTION: LEGOINDY 0x0064d880
void StillScreenWipe::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0064d8b0
void StillScreenWipe::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawStillScreen(1);
        } else {
            DrawPauseScreenWipe();
        }
    }
}

// FUNCTION: LEGOINDY 0x0064d8e0
void CrossFade::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064d8f0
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

// FUNCTION: LEGOINDY 0x0064d990
void CrossFade::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0064d9c0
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

// FUNCTION: LEGOINDY 0x0064da30
void BlackCrossFade::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064da40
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

// FUNCTION: LEGOINDY 0x0064daf0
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

// FUNCTION: LEGOINDY 0x0064dac0
void BlackCrossFade::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0064db90
void StillScreen::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064dba0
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

// FUNCTION: LEGOINDY 0x0064dc10
void StillScreen::UpdateFade() {
    if (info->flags & 2) {
        g_unk00ac1664 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0064dc30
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

// FUNCTION: LEGOINDY 0x0064dc60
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
    i32 x, y, w, h;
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

// FUNCTION: LEGOINDY 0x0064dfa0
void SpinWipe::Init(FADEINFO_s *info) {
    this->info = info;
}

// FUNCTION: LEGOINDY 0x0064dfb0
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

// FUNCTION: LEGOINDY 0x0064e060
void SpinWipe::UpdateFade() {
    if (wait_till_next_frame > 0) {
        wait_till_next_frame--;
    }
    if ((info->flags & 2) && wait_till_next_frame == 0) {
        g_unk00ac1664 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0064e090
void SpinWipe::DrawFade() {
    if (wait_till_next_frame == 0) {
        if (info->flags & 2) {
            DrawSpinScreen(1, info->fade);
        } else {
            DrawFadeScreenWipe();
        }
    }
}
