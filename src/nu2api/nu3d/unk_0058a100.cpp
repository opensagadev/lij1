// nu2api/nu3d/unk_0058a100.cpp: ported from lb1 (tools/mapping/port.py).
// nu2api/nu3d, file unknown: NuFmvStreamPCBink (RTTI vtable 0x86873c; Mac
// NuFmvStreamPCBink::*). Bink is called through function pointers.

#include "lb1/nu2api/nu2api_types.h"
#include "lb1/nu2api/nucore/nuthread.h"
#include <d3d9.h>
#include <string.h>
// Bink is imported from binkw32.dll (IAT 0x2a17c6c..0x2a17ca4).
struct FMVBINK_s;
extern "C" {
    __declspec(dllimport) void __stdcall BinkSetVolume(FMVBINK_s *bink, u32 track, i32 volume);

    __declspec(dllimport) void __stdcall BinkClose(FMVBINK_s *bink);

    __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(FMVBINK_s *bink, void *buffers);

    __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(FMVBINK_s *bink, void *buffers);

    __declspec(dllimport) void __stdcall BinkPause(FMVBINK_s *bink, i32 pause);

    __declspec(dllimport) void __stdcall BinkGoto(FMVBINK_s *bink, u32 frame, i32 flags);

    __declspec(dllimport) i32 __stdcall BinkDoFrame(FMVBINK_s *bink);

    __declspec(dllimport) i32 __stdcall BinkShouldSkip(FMVBINK_s *bink);

    __declspec(dllimport) void __stdcall BinkNextFrame(FMVBINK_s *bink);

    __declspec(dllimport) i32 __stdcall BinkWait(FMVBINK_s *bink);

    __declspec(dllimport) u32 __stdcall BinkGetRects(FMVBINK_s *bink, u32 flags);

    __declspec(dllimport) i32 __stdcall BinkCopyToBuffer(FMVBINK_s *bink, void *dest, i32 pitch, u32 height, u32 x, u32 y, u32 flags);

    __declspec(dllimport) i32 __stdcall BinkCopyToBufferRect(FMVBINK_s *bink, void *dest, i32 pitch, u32 height, u32 x, u32 y, u32 src_x,
                                                             u32 src_y, u32 src_w, u32 src_h, u32 flags);
}

// Raw view of the BINK handle.
struct FMVBINK_s {
    u32 width;  // 0x00
    u32 height; // 0x04
    u32 frames; // 0x08
    u32 frame;  // 0x0c
    u8 pad010[0x34 - 0x10];

    struct {
        i32 x, y, w, h;
    } rects[8]; // 0x34, FrameRects

    u8 pad0b4[0xd0 - 0xb4];
    u32 num_tracks; // 0xd0
    u8 pad0d4[0x250 - 0xd4];
    u32 *track_ids; // 0x250
};

// Raw view of the material the FMV draws into.
#include "lb1/nu2api/nu3d/numtl.h"
struct NuFmvBuffer;

// NuFile device (function table; get_path at 0x22c).
struct NuFileDevice_s {
    u8 pad00[0x22c];
    void (*get_path)(NuFileDevice_s *dev, char *out, char const *name, i32 size);
};

NuFileDevice_s *NuFileGetDeviceFromPath(char const *name);
// GLOBAL: LEGOINDY 0x00970768
extern NuFileDevice_s *g_unk00970768; // default file device

void NuMtlUpdate(numtl_s *mtl);
struct nunativetex_s;

i32 NuTexRegisterDimensions(nunativetex_s *tex); // texture -> tid

i32 NuSoundGetUnk009e2eb8(void); // the DirectSound object
#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif
extern "C" {
    __declspec(dllimport) FMVBINK_s *__stdcall BinkOpen(char const *name, u32 flags);

    __declspec(dllimport) i32 __stdcall BinkSetSoundSystem(void *open, u32 param);

    __declspec(dllimport) void *__stdcall BinkOpenDirectSound(u32 param);

    __declspec(dllimport) void __stdcall BinkSetSoundTrack(u32 total, u32 *tracks);
}
void NudxFw_D3DBeginCriticalSection(); // render lock

void NudxFw_D3DEndCriticalSection(); // render unlock

void FUN_0058b440(void *device, void *textures, bool all); // Free_Bink_textures

void Unk00529580(IDirect3DTexture9 **tex);

i32 FUN_0058b590(void *device, void *textures,
                 bool all); // Create_Bink_textures

void Unk005281c0(u32 width, u32 height, i32 levels, i32 usage, i32 format, i32 pool, IDirect3DTexture9 **out); // d3dCreateTexture

i32 NuProcessSystemEvents(void);

extern "C" void NuIsRenderingPossible();

void NudxInput_Clearflags();

void NuShaderManagerBindShader(void *shader);

void FUN_0058b830(void *textures); // Lock_Bink_textures

void FUN_0058b940(void *device, void *textures,
                  FMVBINK_s *bink); // Unlock_Bink_textures
// GLOBAL: LEGOINDY 0x00921b00
extern i32 g_unk00921b00; // app active
// GLOBAL: LEGOINDY 0x029ddcc8
extern void *g_nutex_029ddcc8;
// GLOBAL: LEGOINDY 0x029ddccc
extern void *g_nutex_029ddccc;
// GLOBAL: LEGOINDY 0x009cb780
extern CNuConsole g_nuConsole;
// GLOBAL: LEGOINDY 0x009cc4c4
extern i32 g_unk009cc4c4; // pixel shader model
// GLOBAL: LEGOINDY 0x009cbcd8
extern void *g_unk009cbcd8; // the D3D device

// Bink's BINKTEXTURESET (0xd8 bytes).
struct BINKTEXTURESET_s {
    u8 pad00[0x40];
    u32 total_frames; // 0x40, BINKFRAMEBUFFERS
    u32 ya_width;     // 0x44
    u32 ya_height;    // 0x48
    u32 crcb_width;   // 0x4c
    u32 crcb_height;  // 0x50
    u8 pad54[0xb8 - 0x54];
    IDirect3DTexture9 *tex[8]; // 0xb8
};

// Texture descriptor the FMV planes are mapped to (0x80 bytes, as in
// nutex_pc.cpp).
struct NuTex {
    i32 width;  // 0x00
    i32 height; // 0x04
    u8 pad08[0x18 - 0x8];
    u32 u18;
    u32 u1c;
    u32 u20;
    u32 u24;
    u32 u28;
    u32 b2c : 5; // 0x2c
    u32 b2c_rest : 27;
    u32 u30;
    u32 u34;
    u32 u38;
    u32 u3c;
    u32 u40;
    u32 u44;
    u32 u48;
    u32 u4c;
    u32 u50;
    u32 u54;
    u8 pad58[0x74 - 0x58];
    u32 u74;
    u32 u78;
    IDirect3DTexture9 *d3dtex; // 0x7c
};

// Mac typeinfo: NuFmvStream (and NuFmvBuffer) have one public base at offset
// 4; NuFmvRefCountedObject is the only candidate. Non-polymorphic, so MSVC
// runs its constructor before the vfptr store.
struct NuFmvRefCountedObject {
    // FUNCTION: LEGOINDY 0x0058a010
    NuFmvRefCountedObject() {
        open = 0;
    }

    u8 open; // 0x04
};

// vtable 0x8686f4; the other members are in unk_0058b090.cpp.
struct NuFmvBuffer : public NuFmvRefCountedObject {
    NuFmvBuffer();
    virtual ~NuFmvBuffer();
    virtual void Unlock();
    virtual void *Alloc(i32 size, i32 align);
    virtual void Free(void *ptr);
};

class NuFmvStream : public NuFmvRefCountedObject {
  public:
    NuFmvStream();
    virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags) = 0;
    virtual bool ReOpen(char const *name);
    virtual void Close() = 0;
};

class NuFmvStreamPCBink : public NuFmvStream {
  public:
    NuFmvStreamPCBink();
    virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags);
    static i32 ms_OpenCriticalSection;
    virtual void Close();
    virtual void Start();
    virtual void Stop();
    virtual void SetVolume(f32 volume);

    void ReleaseTextures(bool all);
    bool TrackExists(u32 track);
    void ReleaseVideoResources();
    i32 GetNextFrame();
    void BlitSM1Texture();
    bool CreateTextures(bool all);
    void MapBinkTexturesToTIDs();
    void RestoreVideoResources();

    FMVBINK_s *bink;      // 0x08
    char const *filename; // 0x0c
    u32 first_track;      // 0x10
    u32 tracks[5];        // 0x14
    u32 track_count;      // 0x28
    numtl_s *mtl;         // 0x2c
    u8 b30;               // 0x30
    u8 b31;               // 0x31
    u8 b32;               // 0x32
    u8 pad33;
    BINKTEXTURESET_s textures; // 0x34
    u32 u10c;                  // 0x10c
    u32 u110;                  // 0x110
    u32 u114;                  // 0x114
    NuTex tex[3];              // 0x118, Y/cR/cB planes
    u32 u298;                  // 0x298
    NuTex sm1;                 // 0x29c, shader model 1 path
    u8 b31c;                   // 0x31c
    u8 pad31d[0x320 - 0x31d];
};

// GLOBAL: LEGOINDY 0x00a8ea98
extern u8 g_unk00a8ea98; // video resources released
// GLOBAL: LEGOINDY 0x00a8ea99
extern u8 g_unk00a8ea99; // video resources restored
// GLOBAL: LEGOINDY 0x00a8ea9a
static u8 g_unk00a8ea9a; // paused while inactive
// GLOBAL: LEGOINDY 0x00a8eaa0
extern NuFmvStreamPCBink g_unk00a8eaa0[2]; // the PC FMV streams
// GLOBAL: LEGOINDY 0x009327e0
i32 NuFmvStreamPCBink::ms_OpenCriticalSection = -1;

struct FmvSlot18 {
    u32 u0;
    u8 used;
    u8 pad[0x18 - 5];
};

// GLOBAL: LEGOINDY 0x00a8f0e0
extern FmvSlot18 g_unk00a8f0e0[2];

struct Unk_0058a030_s {
    u8 value; // 0x0
    Unk_0058a030_s();
    bool Acquire();
    u8 Get();
};

// FUNCTION: LEGOINDY 0x0058a020
bool Unk_0058a030_s::Acquire() {
    if (value == 1) {
        return false;
    }
    value = 1;
    return true;
}

// FUNCTION: LEGOINDY 0x0058a030
u8 Unk_0058a030_s::Get() {
    return value;
}

// FUNCTION: LEGOINDY 0x0058a040
NuFmvBuffer::NuFmvBuffer() {
}

// FUNCTION: LEGOINDY 0x0058a050
bool NuFmvAllocSlots(i32 unused, NuFmvStreamPCBink **stream, FmvSlot18 **slot) {
    if (stream) {
        *stream = 0;
        i32 i = 0;
        u8 *p = &g_unk00a8eaa0[0].open;
        do {
            if (*p != 1) {
                *p = 1;
                *stream = &g_unk00a8eaa0[i];
                break;
            }
            p += 0x320;
            i++;
        } while (p != &g_unk00a8eaa0[2].open);
    }
    if (slot) {
        *slot = 0;
        i32 i = 0;
        u8 *p = &g_unk00a8f0e0[0].used;
        do {
            if (*p != 1) {
                *p = 1;
                *slot = &g_unk00a8f0e0[i];
                break;
            }
            p += 0x18;
            i++;
        } while (p != &g_unk00a8f0e0[2].used);
    }
    return true;
}

// FUNCTION: LEGOINDY 0x0058a0d0
NuFmvStream::NuFmvStream() {
}

// FUNCTION: LEGOINDY 0x0058a0e0
void NuFmvStreamPCBink::Start() {
    b32 = 0;
}

// FUNCTION: LEGOINDY 0x0058a0f0
void NuFmvStreamPCBink::Stop() {
    b31 = 1;
}

// FUNCTION: LEGOINDY 0x0058a100
void NuFmvStreamPCBink::SetVolume(f32 volume) {
    if (bink != 0) {
        i32 v = (i32)(volume * 0.75f * 32768.0f);
        for (u32 i = 0; i != track_count; i++) {
            BinkSetVolume(bink, tracks[i], v);
        }
    }
}

// FUNCTION: LEGOINDY 0x0058a150
bool NuFmvStreamPCBink::TrackExists(u32 track) {
    FMVBINK_s *b = bink;
    u32 n = b->num_tracks;
    for (u32 i = 0; i != n; i++) {
        if (b->track_ids[i] == track) {
            return true;
        }
    }
    return false;
}

// FUNCTION: LEGOINDY 0x0058a190
void NuFmvStreamPCBink::ReleaseTextures(bool all) {
    NudxFw_D3DBeginCriticalSection();
    if (g_unk009cc4c4 >= 4) {
        FUN_0058b440(g_unk009cbcd8, &textures, all);
    } else {
        Unk00529580(&sm1.d3dtex);
    }
    NudxFw_D3DEndCriticalSection();
}

// FUNCTION: LEGOINDY 0x0058a1e0
void NuFmvStreamPCBink::MapBinkTexturesToTIDs() {
    tex[0].b2c = 0;
    tex[0].u18 = 0;
    tex[0].u1c = 0;
    tex[0].u20 = u10c;
    tex[0].u24 = 0;
    tex[0].u28 = 0;
    tex[0].u30 = 0;
    tex[0].u34 = 0;
    tex[0].u38 = 0;
    tex[0].u3c = 0;
    tex[0].u40 = 1;
    tex[0].u44 = 0;
    tex[0].u48 = 0;
    tex[0].u4c = 0;
    tex[0].u50 = 0;
    tex[0].u54 = 0;
    tex[0].u74 = 0;
    tex[0].u78 = 0;
    tex[1] = tex[0];
    tex[2] = tex[0];
    if (g_unk009cc4c4 >= 4) {
        tex[0].width = textures.ya_width;
        tex[0].height = textures.ya_height;
        tex[0].d3dtex = textures.tex[4];
        tex[1].width = textures.crcb_width;
        tex[1].height = textures.crcb_height;
        tex[1].d3dtex = textures.tex[5];
        tex[2].width = textures.crcb_width;
        tex[2].height = textures.crcb_height;
        tex[2].d3dtex = textures.tex[6];
    } else {
        sm1.width = bink->width;
        sm1.height = bink->height;
        IDirect3DTexture9 *d3dtex = sm1.d3dtex;
        sm1 = tex[0];
        sm1.d3dtex = d3dtex;
    }
}

// FUNCTION: LEGOINDY 0x0058a320
void NuFmvStreamPCBink::ReleaseVideoResources() {
    if (bink != 0) {
        ReleaseTextures(true);
        g_unk00a8ea98 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0058a340
void NuFmvStreamPCBink::BlitSM1Texture() {
    if (bink != 0) {
        u32 n = BinkGetRects(bink, 0);
        i32 limit = (bink->width * bink->height * 75) / 100;
        i32 area = 0;
        u32 i;
        for (i = 0; i != n; i++) {
            area += bink->rects[i].w * bink->rects[i].h;
            if (area >= limit) {
                break;
            }
        }
        D3DLOCKED_RECT lr;
        if (area < limit) {
            for (i = 0; i != n; i++) {
                RECT r;
                r.left = bink->rects[i].x;
                r.right = bink->rects[i].x + bink->rects[i].w;
                r.top = bink->rects[i].y;
                r.bottom = bink->rects[i].y + bink->rects[i].h;
                lr.Pitch = 0;
                lr.pBits = 0;
                HRESULT hr = sm1.d3dtex->LockRect(0, &lr, &r, 0);
                if (hr < 0) {
                    g_nuConsole.SendD3DWarning(hr, "BlitSM1Texture");
                }
                BinkCopyToBufferRect(bink, lr.pBits, lr.Pitch, bink->height, 0, 0, bink->rects[i].x, bink->rects[i].y, bink->rects[i].w,
                                     bink->rects[i].h, 0x80080003);
                sm1.d3dtex->UnlockRect(0);
            }
        } else {
            sm1.d3dtex->LockRect(0, &lr, 0, 0x2000);
            BinkCopyToBuffer(bink, lr.pBits, lr.Pitch, bink->height, 0, 0, 0x80080003);
            sm1.d3dtex->UnlockRect(0);
        }
    }
}

// FUNCTION: LEGOINDY 0x0058a4c0
void PCFMVReleaseVideoResources() {
    for (i32 i = 0; i != 2; i++) {
        if (g_unk00a8eaa0[i].open && g_unk00a8eaa0[i].bink != 0) {
            g_unk00a8eaa0[i].ReleaseVideoResources();
        }
    }
}

// FUNCTION: LEGOINDY 0x0058a520
NuFmvStreamPCBink::NuFmvStreamPCBink() {
    bink = 0;
    b30 = 0;
    b32 = 1;
    u10c = 0;
    u110 = 0;
    u114 = 0;
    u298 = 0;
    b31c = 0;
    memset(&tex[0], 0, sizeof(NuTex));
    memset(&tex[1], 0, sizeof(NuTex));
    memset(&tex[2], 0, sizeof(NuTex));
    memset(&sm1, 0, sizeof(NuTex));
}

// FUNCTION: LEGOINDY 0x0058a5b0
void NuFmvStreamPCBink::Close() {
    if (bink != 0) {
        ReleaseTextures(false);
        BinkClose(bink);
        bink = 0;
    }
    mtl = NULL;
}

// FUNCTION: LEGOINDY 0x0058a5e0
i32 NuFmvStreamPCBink::GetNextFrame() {
    if (b31) {
        return 3;
    }
    if (b32) {
        return 1;
    }
    NuProcessSystemEvents();
    NuIsRenderingPossible();
    if (g_unk00921b00 == 0) {
        g_unk00a8ea9a = 1;
        BinkPause(bink, 1);
        while (g_unk00921b00 == 0) {
            NuProcessSystemEvents();
            NuIsRenderingPossible();
            Sleep(100);
        }
        BinkPause(bink, 0);
        return 1;
    }
    if (g_unk00a8ea9a && g_unk00a8ea98 && !g_unk00a8ea99) {
        return 1;
    }
    if (g_unk009cc4c4 >= 4) {
        FUN_0058b830(&textures);
        BinkRegisterFrameBuffers(bink, &textures.total_frames);
    }
    if (g_unk00a8ea9a && g_unk00a8ea98 && g_unk00a8ea99) {
        BinkGoto(bink, ((i32)bink->frame - 10 > 0) ? (i32)bink->frame - 10 : 0, 0);
        g_unk00a8ea98 = 0;
        g_unk00a8ea9a = 0;
        g_unk00a8ea99 = 0;
    }
    BinkDoFrame(bink);
    while (BinkShouldSkip(bink)) {
        BinkNextFrame(bink);
        BinkDoFrame(bink);
    }
    if (g_unk009cc4c4 >= 4) {
        FUN_0058b940(g_unk009cbcd8, &textures, bink);
    } else {
        BlitSM1Texture();
    }
    if (BinkWait(bink)) {
        return 1;
    }
    if (bink->frame >= bink->frames) {
        if (b30) {
            BinkGoto(bink, 0, 0);
        } else {
            b31 = 1;
            return 3;
        }
    }
    BinkNextFrame(bink);
    NudxInput_Clearflags();
    NuShaderManagerBindShader(0);
    g_nutex_029ddcc8 = 0;
    g_nutex_029ddccc = 0;
    return 1;
}

// FUNCTION: LEGOINDY 0x0058a7c0
bool NuFmvStreamPCBink::CreateTextures(bool all) {
    NudxFw_D3DBeginCriticalSection();
    if (g_unk009cc4c4 >= 4) {
        if (all) {
            memset(textures.tex, 0, sizeof(textures.tex));
            memset(&textures.total_frames, 0, 0x78);
        } else {
            memset(&textures, 0, sizeof(textures));
        }
        BinkGetFrameBuffersInfo(bink, &textures.total_frames);
        if (!FUN_0058b590(g_unk009cbcd8, &textures, all)) {
            BinkClose(bink);
        } else {
            BinkRegisterFrameBuffers(bink, &textures.total_frames);
        }
    } else {
        Unk005281c0(bink->width, bink->height, 1, 0x200, 0x15, 0, &sm1.d3dtex);
    }
    MapBinkTexturesToTIDs();
    NudxFw_D3DEndCriticalSection();
    return true;
}

// FUNCTION: LEGOINDY 0x0058a8d0
void NuFmvStreamPCBink::RestoreVideoResources() {
    if (bink != 0) {
        CreateTextures(true);
        g_unk00a8ea99 = 1;
    }
}

// FUNCTION: LEGOINDY 0x0058a8f0
void PCFMVRestoreVideoResources() {
    for (i32 i = 0; i != 2; i++) {
        if (g_unk00a8eaa0[i].open && g_unk00a8eaa0[i].bink != 0) {
            g_unk00a8eaa0[i].RestoreVideoResources();
        }
    }
}

// FUNCTION: LEGOINDY 0x0058a930
bool NuFmvStreamPCBink::Open(char const *name, i32 language, NuFmvBuffer *buffer, numtl_s *mtl, u32 flags) {
    static const i32 maxAudioTracks = 1;
    char path[260];
    bool sound = !(flags & 1);
    b30 = (flags >> 3) & 1;
    if (ms_OpenCriticalSection == -1) {
        ms_OpenCriticalSection = NuThreadCreateCriticalSection();
    }
    NuThreadCriticalSectionBegin(ms_OpenCriticalSection);
    if (!b31c) {
        if (g_unk009cc4c4 >= 4) {
            u10c = NuTexRegisterDimensions((nunativetex_s *)&tex[0]);
            u110 = NuTexRegisterDimensions((nunativetex_s *)&tex[1]);
            u114 = NuTexRegisterDimensions((nunativetex_s *)&tex[2]);
        } else {
            u298 = NuTexRegisterDimensions((nunativetex_s *)&sm1);
        }
        b31c = 1;
    }
    if (sound) {
        BinkSetSoundSystem(BinkOpenDirectSound, (u32)NuSoundGetUnk009e2eb8());
        u32 track = language * 10;
        first_track = track;
        tracks[0] = track;
        tracks[1] = track + 1;
        tracks[2] = track + 2;
        tracks[3] = track + 3;
        tracks[4] = track + 4;
        BinkSetSoundTrack(maxAudioTracks, tracks);
    }
    NuFileDevice_s *dev = NuFileGetDeviceFromPath(name);
    if (dev == NULL) {
        dev = g_unk00970768;
    }
    dev->get_path(dev, path, name, 260);
    u32 open_flags = 0x4000 | (g_unk009cc4c4 >= 4 ? 0x400 : 0);
    bink = BinkOpen(path, open_flags);
    if (bink == NULL) {
        goto fail;
    }
    if (sound) {
        if (!TrackExists(first_track)) {
            first_track = bink->track_ids[0];
            for (i32 i = 0; i != MIN((i32)bink->num_tracks, maxAudioTracks); i++) {
                tracks[i] = first_track + i;
            }
            BinkClose(bink);
            BinkSetSoundTrack(maxAudioTracks, tracks);
            bink = BinkOpen(path, open_flags);
        }
        track_count = (i32)bink->num_tracks > 0;
        if (TrackExists(tracks[1]) && TrackExists(tracks[2]) && TrackExists(tracks[3])) {
            track_count = 4;
            if (TrackExists(tracks[4])) {
                track_count = 5;
            }
        }
        track_count = MIN(track_count, (u32)maxAudioTracks);
    } else {
        track_count = 0;
        BinkSetSoundTrack(0, NULL);
    }
    if (!CreateTextures(false)) {
        BinkClose(bink);
    fail:
        NuThreadCriticalSectionEnd(ms_OpenCriticalSection);
        return false;
    }
    filename = path;
    this->mtl = mtl;
    this->mtl->unk99 = 0xa8;
    if (g_unk009cc4c4 >= 4) {
        this->mtl->shader.tids[0] = u10c;
        this->mtl->shader.tids[1] = u110;
        this->mtl->shader.tids[2] = u114;
    } else {
        this->mtl->shader.tids[0] = u298;
    }
    MapBinkTexturesToTIDs();
    this->mtl->shader.texture_unit_count = 1;
    this->mtl->shader.vertex_format = this->mtl->shader.vertex_format & ~0x3000 | 0x800;
    NuMtlUpdate(this->mtl);
    b31 = 0;
    b32 = 1;
    NuThreadCriticalSectionEnd(ms_OpenCriticalSection);
    return true;
}
