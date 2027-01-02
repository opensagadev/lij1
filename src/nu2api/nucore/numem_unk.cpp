// nu2api/nucore/numem_unk.cpp: ported from lb1.
#include "lb1/nu2api/nucore/common.h"
#include <string.h>
#include "lb1/nu2api/nu2api_types.h"

// from saga-pc nu2api/nucore_includes.c (PCByteCopy there)
extern "C" void PCByteCopy(void *destination, const void *source, u32 count) {
    u8 *dst = (u8 *)destination;
    const u8 *src = (const u8 *)source;

    if (dst < src) {
        while (count != 0) {
            count--;
            *dst = *src;
            dst = dst + 1;
            src = src + 1;
        }
    } else {
        dst += count;
        src += count;
        while (count != 0) {
            count--;
            dst--;
            src--;
            *dst = *src;
        }
    }
}

// numem.cpp (saga) small entry points.

struct NUMEMDISCARDABLE {
    i32 capacity;  // 0x00
    i32 remaining; // 0x04
    u8 *cursor;    // 0x08
    u32 pad0c;
};

struct NUMEMEXTERNAL {
    variptr_u *cursor; // 0x00
    variptr_u end;     // 0x04
};

static NUMEMDISCARDABLE *NuAllocPool;
static NUMEMEXTERNAL *NuAllocArena;

// --- NuAlloc (matohero numem.c shape plus LB debug hooks) --------------

struct MEMBLK_HEAD {
    MEMBLK_HEAD *succ; // 0x00
    MEMBLK_HEAD *prev; // 0x04
    i32 line;          // 0x08
    i32 cnt;           // 0x0c
    i32 size;          // 0x10
    char mark[12];     // 0x14
};

struct MEMBLK_TAIL {
    char mark[12];
};

static NUMEMDISCARDABLE *NuMemSetDiscardable(NUMEMDISCARDABLE *buffer) {
    NUMEMDISCARDABLE *previous = NuAllocPool;
    NuAllocPool = buffer;
    return previous;
}

// Mac order after PCByteCopy: numeminit, NuMemGetExternal, NuMemSet128,
// NuMemCheck, NuAlloc, NuMemCreateDiscardable, NuMemCopy128.

extern "C" void *NuAlloc(int size, const char *file, int line);

extern "C" void NuFree(void *ptr, const char *file, int line);

int numeminit(void) {
    return 0;
}

NUMEMEXTERNAL *NuMemGetExternal(void) {
    return NuAllocArena;
}

void NuMemSet128(void *dst, u8 value, i32 count) {
    memset(dst, value, count << 4);
}

void NuMemCopy128(void *dst, void *src, i32 count) {
    PCByteCopy((unsigned char *)dst, (unsigned char *)src, count << 4);
}

// from lb1 nu2api/nucore/numem_gen.cpp
void NuMemCheck(void) {
}

NUMEMDISCARDABLE *NuMemCreateDiscardable(i32 size) {
    NUMEMDISCARDABLE *previous = NuMemSetDiscardable(0);
    NUMEMDISCARDABLE *pool = (NUMEMDISCARDABLE *)NuAlloc(size + sizeof(NUMEMDISCARDABLE), ".\\numem_gen.cpp", 0x7b);
    if (pool != 0) {
        NuMemSetDiscardable(previous);
        pool->capacity = size;
        pool->remaining = size;
        pool->cursor = (u8 *)(pool + 1);
    } else {
        NuMemSetDiscardable(previous);
    }
    return pool;
}

void NuMemDestroyDiscardable(NUMEMDISCARDABLE *buffer) {
    NuFree(buffer, ".\\numem_gen.cpp", 0x8a);
}

void Unk_006b90e0(void) {
}

void Unk_006b90f0(i32 unused) {
}

// from lb1 nu2api/nucore/numem_gen.cpp
i32 Unk_006b9100(void) {
    return 0;
}

// from lb1 nu2api/nucore/numem_gen.cpp
void Unk_006b9110(void) {
}

// from lb1 nu2api/nucore/numem_gen.cpp
i32 Unk_006b9120(void) {
    return 0;
}

typedef struct PC_WINDOW_OPTIONS { // size 0x460
    i32 context;                   // 0x000
    char file_name[1024];          // 0x004
    i32 device_width;              // 0x404
    i32 device_height;             // 0x408
    i32 client_width;              // 0x40c
    i32 client_height;             // 0x410
    i32 window_x;                  // 0x414
    i32 window_y;                  // 0x418
    i32 refresh_rate;              // 0x41c
    i32 multisample;               // 0x420
    i32 aspect_mode;               // 0x424
    i32 sfxvolume;                 // 0x428
    i32 musicvolume;               // 0x42c
    i32 mastervolume;              // 0x430
    u8 musicenabled;               // 0x434
    u8 unknown_435[3];             // 0x435
    i32 mousesensitivity;          // 0x438
    u8 inverty;                    // 0x43c
    u8 vibration;                  // 0x43d
    u8 unknown_43e[2];             // 0x43e
    i32 bloommethod;               // 0x440
    i32 desiredbloommethod;        // 0x444
    u8 bloomenabled;               // 0x448
    u8 unknown_449[3];             // 0x449
    i32 shadowmethod;              // 0x44c
    i32 desiredshadowmethod;       // 0x450
    u8 shadowsenabled;             // 0x454
    u8 speedblursupported;         // 0x455
    u8 speedblurenabled;           // 0x456
    u8 usehires;                   // 0x457
    u8 usehirespending;            // 0x458
    u8 option459;                  // 0x459
    u8 unknown_45a[2];             // 0x45a
    i32 forceshadermodel;          // 0x45c
#ifdef __cplusplus
    PC_WINDOW_OPTIONS();
    void SetWidth(i32 value);
    void SetHeight(i32 value);
    void SetDeviceWidth(i32 value);
    void SetDeviceHeight(i32 value);
    void SetRefresh(i32 value);
    void SetMultisample(i32 value);
    void SetSfxVolume(i32 value);
    void SetMusicVolume(i32 value);
    void SetMasterVolume(i32 value);

    i32 GetSfxVolume() {
        return sfxvolume;
    }

    i32 GetMusicVolume() {
        return musicvolume;
    }

    i32 GetMasterVolume() {
        return mastervolume;
    }

    i32 GetAspectMode() {
        return aspect_mode;
    }

    void SetMusicEnabled(u8 value);
    void SetBloomMethod(i32 value);
    void SetShadowMethod(i32 value);

    i32 GetShadowMethod() {
        return shadowmethod;
    }

    i32 GetForceShaderModel() {
        return forceshadermodel;
    }

    void SetSpeedBlurSupported(u8 value);
    void Save();
    void Defaults();
    void Validate();
    void InitializePath();
    void Load();
    void SetDesiredBloomMethod(i32 value);
    void SetDesiredShadowMethod(i32 value);
    void SetSpeedBlurEnabled(u8 value);
    void SetUseHires(u8 value);
    void SetOption459(u8 value);
    void SetWindowX(i32 value);
    void SetWindowY(i32 value);
    i32 GetDeviceWidth();
    i32 GetDeviceHeight();
    i32 GetRefresh();
    i32 GetMultisample();
    i32 GetBloomMethod();
    i32 GetDesiredBloomMethod();
    i32 GetDesiredShadowMethod();
    u8 GetSpeedBlurSupported();
    i32 GetClientWidth();
    i32 GetClientHeight();
    i32 GetWindowX();
    i32 GetWindowY();
    void SetMouseSensitivity(i32 value);
    void SetInvertY(u8 value);
    void SetVibration(u8 value);
    void SetForceShaderModel(i32 value);

    void SetAspectMode(i32);
    void SetShadowsEnabled(u8);
    void SetBloomEnabled(u8);
    void SetUseHiresPending(u8);
    u8 IsBloomEnabled();
    u8 AreShadowsEnabled();
    u8 IsSpeedBlurEnabled();
    u8 IsHiresEnabled();
    u8 IsHiresPending();
    u8 fun_00509080();
    i32 FUN_0052a050();
#endif
} PC_WINDOW_OPTIONS;

extern CNuConsole g_nuConsole;

extern void (*nuwarning_handler)(char *);

extern void (*nusevere_warning_handler)(char *);

extern void (*nudebug_handler)(char *);
