#pragma once

#include "nu2api/nucore/common.h"

/* PC_WINDOW_OPTIONS.aspect_mode (the "Widescreen" option), PC_DEVICE_BACKEND.active_aspect_mode: the aspect
 * ratio PcInputAspectRatio and PC_DEVICE_BACKEND::GetActiveAspect return for each. */
#define PC_ASPECT_4_3 0
#define PC_ASPECT_16_9 1
#define PC_ASPECT_16_10 2
#define PC_ASPECT_AUTO 3 /* the display's (PCDeviceBackend.active_aspect) */

/* The layout is LIJ1's own: the table at 0x9201e0 pairs the name of each option in the settings file with the function
 * that stores it. */
typedef struct PC_WINDOW_OPTIONS {  // size 0x480
    i32 file_version;               // 0x000
    char file_name[1024];           // 0x004
    u8 unknown_404[4];              // 0x404
    u8 unknown_408;                 // 0x408
    u8 unknown_409[3];              // 0x409
    i32 device_width;               // 0x40c
    i32 device_height;              // 0x410
    i32 client_width;               // 0x414
    i32 client_height;              // 0x418
    i32 window_x;                   // 0x41c
    i32 window_y;                   // 0x420
    i32 refresh_rate;               // 0x424
    u8 verticalsync;                // 0x428
    u8 unknown_429[3];              // 0x429
    i32 multisample;                // 0x42c
    i32 aspect_mode;                // 0x430
    i32 texturequality;             // 0x434
    u8 forcemultithreadedd3d;       // 0x438
    u8 ignorevendorpresets;         // 0x439
    u8 unknown_43a[2];              // 0x43a
    i32 sfxvolume;                  // 0x43c
    i32 musicvolume;                // 0x440
    i32 mastervolume;               // 0x444
    u8 musicenabled;                // 0x448
    u8 unknown_449[3];              // 0x449
    i32 mousesensitivity;           // 0x44c
    u8 inverty;                     // 0x450
    u8 vibration;                   // 0x451
    u8 unknown_452;                 // 0x452
    u8 bloomenabled;                // 0x453
    u8 unknown_454;                 // 0x454
    u8 unknown_455;                 // 0x455
    u8 dofenabled;                  // 0x456
    u8 unknown_457;                 // 0x457
    i32 shadowmethod;               // 0x458
    i32 desiredshadowmethod;        // 0x45c
    u8 shadowsenabled;              // 0x460
    u8 unknown_461[3];              // 0x461
    i32 dynamiclightquality;        // 0x464
    i32 desireddynamiclightquality; // 0x468
    u8 unknown_46c[2];              // 0x46c
    u8 speedblurenabled;            // 0x46e
    u8 unknown_46f;                 // 0x46f
    u8 processcolourenabled;        // 0x470
    u8 unknown_471;                 // 0x471
    u8 edgeaaenabled;               // 0x472
    u8 unknown_473;                 // 0x473
    u8 allowvendorextensions;       // 0x474
    u8 usehires;                    // 0x475
    u8 usehirespending;             // 0x476
    u8 unknown_477[5];              // 0x477
    i32 forceshadermodel;           // 0x47c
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
    void SetClientWidth(i32 value);
    void SetClientHeight(i32 value);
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
    u8 GetUnknown455();
    void SetDofEnabled(u8 value);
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
#endif
} PC_WINDOW_OPTIONS;

#ifdef __cplusplus
extern "C" {
#endif
    void StartupOpenDats(const char **names, i32 count, VARIPTR *arena);
    void PcRegisterSaveFolder(const char *company, const char *product, const char *parameter, i32 personal);
    i32 PublishWindow(HWND, i32);
#ifdef __cplusplus
    i32 PCDeviceIsAbsent(void);
#ifdef __cplusplus
}
#endif
#endif
/* NuInitHardware's variable arguments: a list of tags, each followed by the values the tag takes, ended by
 * NUAPI_SETUP_END. The parser reads the tags it knows and skips the values of the others. The names follow the
 * engine's own enum (build/reference); this build inserts two tags at 24 and 25 and two at 44 and 45, and adds
 * the tags from 61 on. Names marked "guessed" have no reference name and come from what the parser does; the NUHW_SETUP_0X macros
 * pass tags the PC parser skips and no source names. */
enum NUAPI_SETUP {
    NUAPI_SETUP_END = 0,
    NUAPI_SETUP_NGC_LICENSE_TEXTURE = 1,
    NUAPI_SETUP_NGC_SFX_PAKFILE = 2,
    NUAPI_SETUP_NGC_FIFO_SIZE = 3,
    NUAPI_SETUP_HOSTFS = 4,
    NUAPI_SETUP_CDDVDMODE = 5,
    NUAPI_SETUP_IOPRESET = 6, /* the file mode passed to NuFileInitEx */
    NUAPI_SETUP_EJECTDISC = 7,
    NUAPI_SETUP_STREAMSIZE = 8,
    NUAPI_SETUP_TB = 9,
    NUAPI_SETUP_SOUND = 10,  /* gate, buffer size, names, parameter */
    NUAPI_SETUP_REVERB = 11, /* two values, kept as the audio channels and capacity */
    NUAPI_SETUP_ADDITIONALDATASTREAMS = 12,
    NUAPI_SETUP_MULTITAP = 13,
    NUAPI_SETUP_PAD0 = 14,
    NUAPI_SETUP_PAD1 = 15,
    NUAPI_SETUP_PAD2 = 16,
    NUAPI_SETUP_PAD3 = 17,
    NUAPI_SETUP_VIDEOMODE = 18, /* PAL modes 2 and 8 make a 224-line height 256 */
    NUAPI_SETUP_MULTIPURPOSEBUFFER = 19,
    NUAPI_SETUP_SCREENPOS = 20,
    NUAPI_SETUP_GLASSRPLANE = 21,
    NUAPI_SETUP_DFSNAME = 22,
    NUAPI_SETUP_SFXDFSNAME = 23,
    NUAPI_SETUP_DATNAMES = 24,    /* guessed: names, count */
    NUAPI_SETUP_PARAMETER19 = 25, /* guessed: stored in NuHwParameter19 */
    NUAPI_SETUP_MAXTEXID = 26,
    NUAPI_SETUP_TEXFILTERMODE = 27,
    NUAPI_SETUP_NOSOUND = 28, /* four ignored values */
    NUAPI_SETUP_BSDEMO = 29,
    NUAPI_SETUP_FILEPARSER = 30,
    NUAPI_SETUP_ENABLE_PROFILE = 31,
    NUAPI_SETUP_FLICKERFIX = 32,
    NUAPI_SETUP_VIDEORES = 33, /* the width (ignored on PC), then the height */
    NUAPI_SETUP_SWAPMODE = 34,
    NUAPI_SETUP_SOUNDSTREAM = 35,
    NUAPI_SETUP_STREAMCHANCOUNT = 36,
    NUAPI_SETUP_MAXMTL = 37,
    NUAPI_SETUP_ZMODE = 38,
    NUAPI_SETUP_IOPSTEREOSIZE = 39,
    NUAPI_SETUP_IOPMONOSIZE = 40,
    NUAPI_SETUP_IOPDATASIZE = 41,
    NUAPI_SETUP_FRAMEBUFFERDEPTH = 42,
    NUAPI_SETUP_DEBUGTEXCAHECOLOUR = 43,
    NUAPI_SETUP_PC_TITLE = 45, /* guessed: the default title (PcSetDefaultParameter) */
    NUAPI_SETUP_PC_WINDOWTITLE = 46,
    NUAPI_SETUP_PC_REGISTRYKEY = 47,
    NUAPI_SETUP_PC_SAVEFOLDERPUBLISHER = 48,
    NUAPI_SETUP_PC_SAVEFOLDERGAMETITLE = 49,
    NUAPI_SETUP_PC_SAVEMETADATA = 50,   /* guessed: PcRegisterSaveMetadata */
    NUAPI_SETUP_PARAMETER33 = 51,       /* guessed: NuHwSetParameter33 */
    NUAPI_SETUP_PC_WINDOWED = 52,       /* windowed when the value is 1 */
    NUAPI_SETUP_PC_WINDOW = 60,         /* guessed: a window the game draws into */
    NUAPI_SETUP_ANIMATIONCOUNT = 68,    /* guessed */
    NUAPI_SETUP_OCCLUSIONCAPACITY = 76, /* guessed */
    NUAPI_SETUP_PARAMETER4F = 79,       /* guessed: stored in NuHwParameter4f */
    NUAPI_SETUP_MAXGAMEPADS = 82,       /* guessed */
    NUAPI_SETUP_ICON = 83               /* guessed */
};

#define NUHW_END NUAPI_SETUP_END
#define NUHW_HOSTFS(func) NUAPI_SETUP_HOSTFS, func
#define NUHW_CDDVDMODE(func) NUAPI_SETUP_CDDVDMODE, func
#define NUHW_IOPRESET(func) NUAPI_SETUP_IOPRESET, func
#define NUHW_EJECTDISC(func) NUAPI_SETUP_EJECTDISC, func
#define NUHW_STREAMSIZE(size) NUAPI_SETUP_STREAMSIZE, size
#define NUHW_SOUND(gate, buffer_size, names, parameter) NUAPI_SETUP_SOUND, gate, buffer_size, names, parameter
#define NUHW_NOSOUND(a, b, c, d) NUAPI_SETUP_NOSOUND, a, b, c, d
/* NUHW_SOUND, or NUHW_NOSOUND with the same four values when the game runs without sound. */
#define NUHW_SOUND_OR_NOSOUND(no_sound, gate, buffer_size, names, parameter)                                                               \
    (no_sound) ? NUAPI_SETUP_NOSOUND : NUAPI_SETUP_SOUND, gate, buffer_size, names, parameter
#define NUHW_REVERB(a, b) NUAPI_SETUP_REVERB, a, b
#define NUHW_PAD0(pad) NUAPI_SETUP_PAD0, pad
#define NUHW_PAD1(pad) NUAPI_SETUP_PAD1, pad
#define NUHW_PAD2(pad) NUAPI_SETUP_PAD2, pad
#define NUHW_PAD3(pad) NUAPI_SETUP_PAD3, pad
#define NUHW_VIDEOMODE(mode) NUAPI_SETUP_VIDEOMODE, mode
#define NUHW_GLASSRPLANE(value) NUAPI_SETUP_GLASSRPLANE, value
#define NUHW_DFSNAME(name) NUAPI_SETUP_DFSNAME, name
#define NUHW_SFXDFSNAME(name) NUAPI_SETUP_SFXDFSNAME, name
#define NUHW_DAT_NAMES(names) NUAPI_SETUP_DATNAMES, names, (sizeof(names) / sizeof(names[0])) /* names, count */
#define NUHW_MAXTEXID(count) NUAPI_SETUP_MAXTEXID, count
#define NUHW_VIDEORES(width, height) NUAPI_SETUP_VIDEORES, width, height
#define NUHW_MAXMTL(count) NUAPI_SETUP_MAXMTL, count
#define NUHW_PC_TITLE(title) NUAPI_SETUP_PC_TITLE, title
#define NUHW_PC_WINDOWTITLE(title) NUAPI_SETUP_PC_WINDOWTITLE, title
#define NUHW_PC_REGISTRYKEY(key) NUAPI_SETUP_PC_REGISTRYKEY, key
#define NUHW_PC_SAVEFOLDERPUBLISHER(name) NUAPI_SETUP_PC_SAVEFOLDERPUBLISHER, name
#define NUHW_PC_SAVEFOLDERGAMETITLE(name) NUAPI_SETUP_PC_SAVEFOLDERGAMETITLE, name
#define NUHW_PC_WINDOWED(windowed) NUAPI_SETUP_PC_WINDOWED, windowed
#define NUHW_PC_WINDOW(window) NUAPI_SETUP_PC_WINDOW, window
#define NUHW_ANIMATIONCOUNT(count) NUAPI_SETUP_ANIMATIONCOUNT, count
#define NUHW_OCCLUSIONCAPACITY(capacity) NUAPI_SETUP_OCCLUSIONCAPACITY, capacity
#define NUHW_MAXGAMEPADS(count) NUAPI_SETUP_MAXGAMEPADS, count
#define NUHW_ICON(icon) NUAPI_SETUP_ICON, icon
#define NUHW_SETUP_0X46(value) 0x46, value
#define NUHW_SETUP_0X47(value) 0x47, value
#define NUHW_SETUP_0X49(value) 0x49, value
#define NUHW_SETUP_0X4B(value) 0x4b, value

#ifdef __cplusplus
extern "C" {
#endif
    extern const char NuHwDefaultConfigName[10];
    extern const char *NuHwSoundDfsName;
    extern const char *NuHwDfsName;
    extern i32 NuHwShowCommand;
    extern u32 NuHwParameter19;
    extern u32 NuHwParameter4f;
    i32 PublishWindow(HWND, i32);
    i32 PCDeviceIsAbsent(void);
    i32 NuInitHardware(VARIPTR *, VARIPTR *, i32, ...);
#ifdef __cplusplus
}
#endif
#ifdef __cplusplus

#endif
#ifdef __cplusplus
extern "C" {
#endif
    i32 PcNativeSelectLanguage(const char *);
    extern u32 PcUseUserGeoRegion;
    void NuHwSetParameter33(void *value);
    void PcSetDefaultParameter(const char *);
#ifdef __cplusplus
}
#endif
