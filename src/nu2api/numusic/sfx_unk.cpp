// nu2api/numusic/sfx_unk.cpp: ported from lb1.

#include "lb1/nu2api/gamelib/crc_unk.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nufloat.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/nu2api/nusound/nusound_api.h"
#include "lb1/nu2api/numusic/numusic_types.h"
#include <string.h>

struct NUFPCOMJMP {
    char *keyword;
    void (*callback)(struct nufpar_s *parser);
};

void Unk_00550690(struct nufpar_s *);

NUFPCOMJMP audioCom[2] = {{"EndIfPlatform", Unk_00550690}, {0}};

void fnIfPlatform(struct nufpar_s *);
void fnBasePath(struct nufpar_s *);
void fnAudioAudio(struct nufpar_s *);
void fnAudioSample(struct nufpar_s *);
void fnAudioGroup(struct nufpar_s *);
void fnReverb(struct nufpar_s *);

NUFPCOMJMP g_audioCom2[7] = {{"IfPlatform", fnIfPlatform},
                             {"BasePath", fnBasePath},
                             {"Audio", fnAudioAudio},
                             {"Sample", fnAudioSample},
                             {"Group", fnAudioGroup},
                             {"Reverb", fnReverb},
                             {0}};
f32 MusicVolume = 1.0f;
f32 g_unk00931a2c = 0.8f;
extern "C" {
    const char *SfxMusicExtension = ".vag";
    u32 nusound_seed = 0x20558057;
}
char g_sfxConfigFilename[256] = "Audio/audio.cfg";
f32 g_masterVolume = 1.0f;
f32 g_audioFadeLevel = 1.0f;

typedef struct nusoundinfo_s {
    char *sfx_name; // 0x00
    u32 pad4[3];
    i16 next; // 0x10
    u16 pad12;
    u32 pad14[(0x40 - 0x14) / 4];
} NUSOUNDINFO;

extern "C" i32 NuStrNICmp(const char *a, const char *b, i32 n);
extern i16 *g_soundMap;
extern "C" NUSOUNDINFO *g_soundInfo;

// close: block layout only; orig puts the map/flag "return -1" inline and
// does not align the loop head, this moves it to the end and pads the loop.
extern "C" i32 GetSfxId(const char *name) {
    if (name == 0) {
        return -1;
    }
    NUSOUNDINFO *info = g_soundInfo;
    if (info == 0) {
        return -1;
    }
    i16 *map = g_soundMap;
    if (map == 0) {
        return -1;
    }
    if (g_crc_table == 0) {
        return -1;
    }
    i32 index = map[SfxNameHash(name) & 0xff];
    if (index != -1) {
        do {
            if (NuStrNICmp(name, info[index].sfx_name, 32) == 0) {
                return index;
            }
            info = g_soundInfo;
            index = info[index].next;
        } while (index != -1);
    }
    return -1;
}

#include "lb1/nu2api/nufile/nufpar.h"

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);
extern f32 debris_render_global_time;

void Unk_0054e1b0(const char *name);

i32 FindSfxByName(const char *name, i32 n) {
    if (g_soundInfo == 0) {
        return -1;
    }
    i32 i = 0;
    do {
        if (NuStrNICmp(name, g_soundInfo[i].sfx_name, n) == 0) {
            return i;
        }
        i++;
    } while (i < 1600);
    Unk_0054e1b0(name);
    return -1;
}

char *FUN_0054f320(i32 sfx_id) {
    if (sfx_id >= 0 && g_soundInfo != 0) {
        return g_soundInfo[sfx_id].sfx_name;
    }
    return 0;
}

extern "C" void SetSoundVolume(f32 v) {
    g_masterVolume = v;
}

f32 Unk_0054f350(void) {
    return g_masterVolume;
}

void Unk_0054f360(f32 level) {
    g_audioFadeLevel = level;
}

f32 Unk_0054f370(void) {
    return g_audioFadeLevel;
}

extern "C" i32 IsSfxLooping(i32 id) {
    if (id == -1 || g_soundInfo == 0) {
        return -1;
    }
    return (g_soundInfo[id].pad4[0] >> 15) & 1;
}

struct SfxPlayInfo {
    char *name; // 0x00

    union {
        u32 sample_flags;

        struct {
            i32 index : 15;
            u32 loop : 1;
            u32 seq : 1;
            u32 global : 1;
            u32 disabled : 1;
            u32 comment : 1;
            u32 dirty : 1;
            u32 revertable : 1;
            u32 nofade : 1;
        };
    }; // 0x04

    i32 pitch;   // 0x08
    i8 priority; // 0x0c
    u8 pad0d[5];
    i16 volume; // 0x12
    i16 group;  // 0x14
    u16 pad16;
    f32 pan;             // 0x18
    f32 pitch_rnd;       // 0x1c
    f32 volume_rnd;      // 0x20
    f32 falloff_near;    // 0x24
    f32 falloff_far;     // 0x28
    f32 buzz_timer;      // 0x2c
    i32 rumble_strength; // 0x30
    f32 rumble_sustain;  // 0x34
    f32 rumble_release;  // 0x38
    u8 pad3c[4];
};

struct SfxListenerView {
    u8 pad0[0x20];
    nuvec_s forward; // 0x20
    f32 pad2c;
    nuvec_s position; // 0x30
};

extern "C" i32 GroupBuffer_GetSample(i32 group_id, i32 sequential);

extern "C" void *NuSound3GetListener(void);

extern "C" f32 numusicGetDuckVolume();

extern "C" unsigned int NuRandIntSeeded(unsigned int *seed);

extern "C" float NuRandFloatSeeded(unsigned int *seed);

extern "C" void PCSoundPlayPositionedLoop(const float *pos, int chan, int vol, int p4, int p5, float p6, int p7, float p8, float p9);

extern "C" void PCSoundPlayPositioned(const float *pos, int chan, int vol, int p4, int p5, float p6, int p7, float p8, float p9, int p10);

extern "C" void PCSoundPlayPositionedWrapper(int p1, int p2, int p3, int p4, int p5, float p6, int p7, float p8, float p9);

extern "C" void PCSoundPlayUnpositioned(int chan, int vol, int p3, int p4, float p5, int p6, float p7, float p8, int p9);

extern "C" void PCSoundPlayUnpositionedWrapper(int p1, int p2, int p3, int p4, float p5, int p6, float p7, float p8);
extern "C" f32 nusound_fade_start;
extern "C" f32 nusound_fade_end;
extern "C" f32 nusound_special_positions[];
extern nuvec_s g_listenerLoopPosition;

#define SFX_INFO(i) (((SfxPlayInfo *)g_soundInfo)[i])

// from saga-pc gameapi/gameliball.cpp
void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch) {
    SfxListenerView *listener;
    i32 priority;
    i32 sample_id;
    i32 voice_volume;
    i32 pitch_parameter;
    i32 volume_left;
    i32 volume_right;
    i32 loop;
    i32 rumble_strength;
    f32 pan;
    f32 buzz_timer;
    f32 rumble_sustain;
    f32 rumble_release;
    f32 saved_fade_start = 0.0f;
    f32 saved_fade_end = 0.0f;
    f32 volume_scale;

    if (sfx_id == -1) {
        return;
    }

    if (g_soundInfo == 0 || SFX_INFO(sfx_id).disabled != 0 || SFX_INFO(sfx_id).comment != 0) {
        return;
    }

    priority = SFX_INFO(sfx_id).priority;
    if (SFX_INFO(sfx_id).group != -1) {
        sfx_id = GroupBuffer_GetSample(SFX_INFO(sfx_id).group, SFX_INFO(sfx_id).seq);
    }

    sample_id = SFX_INFO(sfx_id).index;
    pitch_parameter = (i32)((f64)SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
    pan = SFX_INFO(sfx_id).pan;
    loop = SFX_INFO(sfx_id).loop;
    buzz_timer = SFX_INFO(sfx_id).buzz_timer;
    rumble_sustain = SFX_INFO(sfx_id).rumble_sustain;
    rumble_strength = SFX_INFO(sfx_id).rumble_strength;
    rumble_release = SFX_INFO(sfx_id).rumble_release;

    if (SFX_INFO(sfx_id).falloff_near != 0.0f || SFX_INFO(sfx_id).falloff_far != 0.0f) {
        saved_fade_start = nusound_fade_start;
        saved_fade_end = nusound_fade_end;
        nusound_fade_start = saved_fade_start * SFX_INFO(sfx_id).falloff_near * 0.5;
        nusound_fade_end = SFX_INFO(sfx_id).falloff_far * saved_fade_end / 15.0;
    }

    listener = (SfxListenerView *)NuSound3GetListener();
    if (((u32)position < (u32)nusound_special_positions || (u32)position > (u32)nusound_special_positions + 0x30) && position != NULL) {
        if ((position->x - listener->position.x) * (position->x - listener->position.x) +
                (position->y - listener->position.y) * (position->y - listener->position.y) +
                (position->z - listener->position.z) * (position->z - listener->position.z) >
            nusound_fade_end * nusound_fade_end) {
            if (SFX_INFO(sfx_id).falloff_near != 0.0f || SFX_INFO(sfx_id).falloff_far != 0.0f) {
                nusound_fade_start = saved_fade_start;
                nusound_fade_end = saved_fade_end;
            }
            return;
        }
    }

    if (pitch != 1.0f) {
        pitch_parameter = (i32)((f64)pitch * SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
    }
    if (volume != 1.0f) {
        if (volume > 1.0f) {
            volume = 1.0f;
        }
        volume_scale = (f32)SFX_INFO(sfx_id).volume * volume;
    } else {
        volume_scale = (f32)SFX_INFO(sfx_id).volume;
    }
    if (SFX_INFO(sfx_id).nofade == 0) {
        volume_scale *= g_audioFadeLevel;
        volume_scale *= numusicGetDuckVolume();
    }
    voice_volume = (i32)(volume_scale * g_masterVolume);

    if (SFX_INFO(sfx_id).pitch_rnd != 0.0f) {
        f32 pitch_variation = NuRandFloatSeeded(&nusound_seed) * SFX_INFO(sfx_id).pitch_rnd;
        if ((NuRandIntSeeded(&nusound_seed) & 1u) != 0) {
            pitch_variation = 1.0f + pitch_variation;
        } else {
            pitch_variation = (f32)(1.0 - (f64)pitch_variation * 0.5);
        }
        pitch_parameter = (i32)(pitch_parameter * pitch_variation);
        if (SFX_INFO(sfx_id).loop) {
            pitch_parameter = -pitch_parameter;
        }
    }
    if (SFX_INFO(sfx_id).volume_rnd != 0.0f) {
        f32 volume_factor = 1.0f + NuRandFloatSeeded(&nusound_seed) * SFX_INFO(sfx_id).volume_rnd;
        voice_volume = (i32)((f64)volume_factor * (f64)voice_volume);
    }

    if ((u32)sample_id <= 1599u) {
        if (position != NULL) {
            if (loop != 0) {
                PCSoundPlayPositionedLoop((const float *)position, sample_id, voice_volume, voice_volume, pitch_parameter, buzz_timer,
                                          rumble_strength, rumble_sustain, rumble_release);
            } else if (priority != 0) {
                PCSoundPlayPositioned((const float *)position, sample_id, voice_volume, voice_volume, pitch_parameter, buzz_timer,
                                      rumble_strength, rumble_sustain, rumble_release, priority);
            } else {
                PCSoundPlayPositionedWrapper((i32)position, sample_id, voice_volume, voice_volume, pitch_parameter, buzz_timer,
                                             rumble_strength, rumble_sustain, rumble_release);
            }
        } else {
            volume_left = pan < 0.0f ? voice_volume : (i32)((1.0f - pan) * voice_volume);
            volume_right = pan > 0.0f ? voice_volume : (i32)((1.0f + pan) * voice_volume);
            if (loop == 0) {
                if (priority != 0) {
                    PCSoundPlayUnpositioned(sample_id, volume_left, volume_right, pitch_parameter, buzz_timer, rumble_strength,
                                            rumble_sustain, rumble_release, priority);
                } else {
                    PCSoundPlayUnpositionedWrapper(sample_id, volume_left, volume_right, pitch_parameter, buzz_timer, rumble_strength,
                                                   rumble_sustain, rumble_release);
                }
            } else {
                listener = (SfxListenerView *)NuSound3GetListener();
                g_listenerLoopPosition = listener->position;
                NuVecAdd(&g_listenerLoopPosition, &g_listenerLoopPosition, &listener->forward);
                PCSoundPlayPositionedLoop((const float *)&g_listenerLoopPosition, sample_id, volume_left, volume_right, pitch_parameter,
                                          buzz_timer, rumble_strength, rumble_sustain, rumble_release);
            }
        }
    }

    if (SFX_INFO(sfx_id).falloff_near != 0.0f || SFX_INFO(sfx_id).falloff_far != 0.0f) {
        nusound_fade_start = saved_fade_start;
        nusound_fade_end = saved_fade_end;
    }
}

// from saga legoapi/audio/sfx.cpp
extern "C" void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume) {
    i32 id = GetSfxId(name);
    if (id != -1) {
        PlaySfxByIdEx(id, position, volume, 1.0f);
    }
}

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" f32 NuFParGetFloat(NUFPAR *parser);

extern "C" i32 NuFParPushCom(NUFPAR *parser, void *commands);

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" void *fun_00698b40(NUFPAR *parser, void *buffer, void *ptr);

extern "C" void *fun_00698b10(void *buffer, void *ptr);

typedef struct SoundGroup {
    i16 first_sample;
    i16 sample_count;
    i16 field_0x4;
    i16 field_0x6;
} SoundGroup;

typedef struct reverbdef_s {
    char name[0x20]; // 0x00
    void *effect;    // 0x20
} REVERBDEF;

static f32 g_audioVersion;
extern i32 num_reverb_defs;
extern REVERBDEF reverb_defs[];
extern char reverb_buffer[];
extern char plathitid[];
extern char g_audioBasePath[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PlaySfxAndSetPitch(char *name, NUVEC *position, f32 pitch) {
    i32 sfx_id = GetSfxId(name);
    if (sfx_id != -1) {
        PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PlaySfxAndSetVolumeAndPitch(char *name, NUVEC *position, f32 volume, f32 pitch) {
    i32 sfx_id = GetSfxId(name);
    if (sfx_id != -1) {
        PlaySfxByIdEx(sfx_id, position, volume, pitch);
    }
}

struct SfxEntryView {
    char *name; // 0x00
    u32 flags;  // 0x04
    i32 f08;    // 0x08
    u8 f0c;     // 0x0c
    u8 pad0d[3];
    i16 f10;         // 0x10
    u16 f12;         // 0x12
    u16 f14;         // 0x14
    u16 f16;         // 0x16
    f32 f18;         // 0x18
    f32 f1c;         // 0x1c
    f32 f20;         // 0x20
    f32 f24;         // 0x24
    f32 f28;         // 0x28
    f32 f2c;         // 0x2c
    i32 f30;         // 0x30
    f32 f34;         // 0x34
    f32 f38;         // 0x38
    const char *f3c; // 0x3c
};

extern SfxEntryView *g_soundInfoDefaults;
static i32 g_soundNameIndex = 0;
extern char g_soundNames[];

void SfxResetEntry(i32 id) {
    if (g_soundInfo == 0) {
        return;
    }
#define SFXE ((SfxEntryView *)g_soundInfo)[id]
    SFXE.flags |= 0x7fff;
    SFXE.name = g_soundNames + g_soundNameIndex * 32;
    SFXE.f08 = 0x5622;
    SFXE.f0c = 0;
    SFXE.f18 = 0.0f;
    SFXE.flags &= 0xffbfffff;
    SFXE.f12 = 0x3fff;
    SFXE.f1c = 0.0f;
    SFXE.f20 = 0.0f;
    SFXE.f14 = 0xffff;
    SFXE.flags &= 0xffff7fff;
    SFXE.flags &= 0xfffeffff;
    SFXE.flags &= 0xfffdffff;
    SFXE.flags &= 0xfffbffff;
    SFXE.flags &= 0xffefffff;
    SFXE.f24 = 0.0f;
    SFXE.f28 = 0.0f;
    SFXE.f2c = 0.0f;
    SFXE.f30 = 0;
    SFXE.f34 = 0.0f;
    SFXE.f38 = 0.0f;
    SFXE.f16 = 0;
    SFXE.flags &= 0xffdfffff;
    g_soundInfoDefaults[id] = SFXE;
#undef SFXE
}

void fnAudioAudio(NUFPAR *fpar) {
    g_audioVersion = NuFParGetFloat(fpar);
}

extern SFX_FILE_INFO *g_sfxFileInfo;
extern "C" i32 SfxFileCount;
static i32 g_numSfxNames = 0;
extern char g_sfxFilenameSlots[][64];
static i32 g_sfxEntIdx = 0;
extern i32 g_sfxRefCounts[];

__declspec(noinline) u32 SfxNameHash(const char *str) {
    u32 reg = 0;
    u32 i = 0;
    u32 top;
    char c;

    while (str[i] != '\0') {
        top = reg >> 24;
        c = str[i++];
        if (c >= 'a' && c <= 'z') {
            c -= 'a' - 'A';
        }
        top ^= c;
        reg = (reg << 8) ^ g_crc_table[top];
    }
    return reg;
}

void fnAudioSample(NUFPAR *fpar) {
    u32 hash;
    i32 i;
    f32 pan;
    f32 pitch_rnd;
    f32 volume_rnd;
    f32 falloff_near;
    f32 falloff_far;
    f32 buzz_timer;
    f32 rumble_sustain;
    f32 rumble_release;
    i32 priority;
    i32 volume;
    i32 rumble_strength;
    i32 category;
    char path[256];

    if (g_soundInfo == 0) {
        return;
    }
#define SFXE ((SfxEntryView *)g_soundInfo)[g_soundNameIndex]
    SfxResetEntry(g_soundNameIndex);
    while (NuFParGetWord(fpar) != 0) {
        if (NuStrICmp(fpar->word_buf, "disable") == 0) {
            SFXE.flags |= 0x40000;
        } else if (NuStrICmp(fpar->word_buf, "comment") == 0) {
            SFXE.flags |= 0x80000;
        } else if (NuStrICmp(fpar->word_buf, "name") == 0) {
            NuFParGetWord(fpar);
            NuStrNCpy(g_soundNames + g_soundNameIndex * 32, fpar->word_buf, 0x20);

            SFXE.name = g_soundNames + g_soundNameIndex * 32;
            hash = SfxNameHash(g_soundNames + g_soundNameIndex * 32) & 0xff;

            if (g_soundMap[hash] != -1) {
                SFXE.f10 = g_soundMap[hash];
                g_soundMap[hash] = g_soundNameIndex;
            } else {
                g_soundMap[hash] = g_soundNameIndex;
                SFXE.f10 = -1;
            }
        } else if (NuStrICmp(fpar->word_buf, "fname") == 0) {
            NuFParGetWord(fpar);
            NuStrCpy(path, g_audioBasePath);
            NuStrCat(path, fpar->word_buf);
            NuStrCat(path, ".wav");

            if ((SFXE.flags & 0xc0000) == 0) {
                i = 0;
                for (; i < g_sfxEntIdx; i++) {
                    if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
                        SFXE.flags = (SFXE.flags & ~0x7fffu) | (i & 0x7fff);
                        SFXE.f3c = g_sfxFileInfo[i].filename;
                        g_sfxRefCounts[i]++;
                        break;
                    }
                }
                if (i == g_sfxEntIdx) {
                    g_sfxFileInfo[g_sfxEntIdx].filename = g_sfxFilenameSlots[g_numSfxNames];
                    g_sfxFileInfo[g_sfxEntIdx].pitch = 0x75a;
                    g_sfxFileInfo[g_sfxEntIdx].index = i - SfxFileCount + 0x1000;
                    g_sfxFileInfo[g_sfxEntIdx].static_sample = 0;
                    NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
                    g_sfxRefCounts[g_sfxEntIdx] = 1;
                    SFXE.f3c = g_sfxFileInfo[g_sfxEntIdx].filename;
                    SFXE.flags = (SFXE.flags & ~0x7fffu) | (g_sfxEntIdx & 0x7fff);
                    g_sfxEntIdx++;
                }
            } else {
                SFXE.flags = (SFXE.flags & ~0x7fffu) | (-1 & 0x7fff);
                i = 0;
                for (; i < g_sfxEntIdx; i++) {
                    if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
                        SFXE.f3c = g_sfxFileInfo[i].filename;
                        g_sfxRefCounts[i]++;
                        break;
                    }
                }
                if (i == g_sfxEntIdx) {
                    NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
                    SFXE.f3c = g_sfxFilenameSlots[g_numSfxNames - 1];
                }
            }
        } else if (NuStrICmp(fpar->word_buf, "pitch") == 0) {
            SFXE.f08 = NuFParGetInt(fpar);
        } else if (NuStrICmp(fpar->word_buf, "pan") == 0) {
            pan = NuFParGetFloat(fpar);
            if (pan < -1.0f) {
                pan = -1.0f;
            } else if (pan > 1.0f) {
                pan = 1.0f;
            }
            SFXE.f18 = pan;
        } else if (NuStrICmp(fpar->word_buf, "pri") == 0) {
            priority = NuFParGetInt(fpar);
            SFXE.f0c = priority < -128 ? -128 : priority > 127 ? 127 : priority;
        } else if (NuStrICmp(fpar->word_buf, "loop") == 0) {
            SFXE.flags |= 0x8000;
        } else if (NuStrICmp(fpar->word_buf, "pitch_rnd") == 0) {
            pitch_rnd = NuFParGetFloat(fpar);
            if (pitch_rnd < 0.0f) {
                pitch_rnd = 0.0f;
            } else if (pitch_rnd > 1.0f) {
                pitch_rnd = 1.0f;
            }
            SFXE.f1c = pitch_rnd;
        } else if (NuStrICmp(fpar->word_buf, "volume") == 0) {
            volume = NuFParGetInt(fpar);
            SFXE.f12 = volume < 0 ? 0 : volume > 0x3fff ? 0x3fff : volume;
        } else if (NuStrICmp(fpar->word_buf, "nofade") == 0) {
            SFXE.flags |= 0x400000;
        } else if (NuStrICmp(fpar->word_buf, "volume_rnd") == 0) {
            volume_rnd = NuFParGetFloat(fpar);
            if (volume_rnd < -1.0f) {
                volume_rnd = -1.0f;
            } else if (volume_rnd > 0.0f) {
                volume_rnd = 0.0f;
            }
            SFXE.f20 = volume_rnd;
        } else if (NuStrICmp(fpar->word_buf, "near") == 0) {
            falloff_near = NuFParGetFloat(fpar);
            if (falloff_near < 0.0f) {
                falloff_near = 0.0f;
            }
            if (falloff_near > 250.0) {
                falloff_near = 250.0f;
            }
            SFXE.f24 = falloff_near;
        } else if (NuStrICmp(fpar->word_buf, "far") == 0) {
            falloff_far = NuFParGetFloat(fpar);
            if (falloff_far < 0.0f) {
                falloff_far = 0.0f;
            }
            if (falloff_far > 250.0) {
                falloff_far = 250.0f;
            }
            SFXE.f28 = falloff_far;
        } else if (NuStrICmp(fpar->word_buf, "global") == 0) {
            SFXE.flags |= 0x20000;
        } else if (NuStrICmp(fpar->word_buf, "rumble") == 0) {
            buzz_timer = NuFParGetFloat(fpar);
            rumble_strength = NuFParGetInt(fpar);
            if (buzz_timer < 0.0f) {
                buzz_timer = 0.0f;
            } else if (buzz_timer > 5.0f) {
                buzz_timer = 5.0f;
            }
            SFXE.f2c = buzz_timer;
            SFXE.f30 = rumble_strength < 0 ? 0 : rumble_strength > 0xff ? 0xff : rumble_strength;
            rumble_sustain = NuFParGetFloat(fpar);
            if (rumble_sustain < 0.0f) {
                rumble_sustain = 0.0f;
            } else if (rumble_sustain > 5.0f) {
                rumble_sustain = 5.0f;
            }
            SFXE.f34 = rumble_sustain;
            rumble_release = NuFParGetFloat(fpar);
            if (rumble_release < 0.0f) {
                rumble_release = 0.0f;
            } else if (rumble_release > 5.0f) {
                rumble_release = 5.0f;
            }
            SFXE.f38 = rumble_release;
        } else if (NuStrICmp(fpar->word_buf, "fcat") == 0) {
            category = NuFParGetInt(fpar);
            SFXE.f16 = category < 0 ? 0 : category > 0xffff ? 0xffff : category;
        }
    }
    SFXE.flags &= ~0x100000u;
    SFXE.flags |= 0x200000u;
    PCByteCopy(&g_soundInfoDefaults[g_soundNameIndex], &SFXE, 0x40);
    g_soundNameIndex++;
#undef SFXE
}

extern "C" i32 GroupBuffer_MakeGroup(i32 sfx_id);
extern "C" i32 NuSound3GroupSampleCount;
extern "C" i16 NuSound3GroupSampleIds[1200];

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct SFX_GROUP { // size 0x8
    i16 first_sample;      // 0x0
    i16 sample_count;      // 0x2
    i16 cursor;            // 0x4
    i16 unknown_0006;      // 0x6
} SFX_GROUP;

extern "C" SFX_GROUP NuSound3Groups[240];

// from lb1 nu2api/numusic/sfx_unk.c
void fnAudioGroup(NUFPAR *fpar) {
    i32 first = 1;
    i32 group_id = -1;

    while (NuFParGetWord(fpar) != 0) {
        i32 sfx_id = GetSfxId(fpar->word_buf);
        if (first) {
            if (sfx_id == -1) {
                return;
            }
            group_id = GroupBuffer_MakeGroup(sfx_id);
            first = 0;
        } else {
            sfx_id = GetSfxId(fpar->word_buf);
            if (sfx_id != -1 && NuSound3GroupSampleCount != 512) {
                NuSound3GroupSampleIds[NuSound3GroupSampleCount++] = sfx_id;
                ((SoundGroup *)NuSound3Groups)[group_id].sample_count++;
                ((SoundGroup *)NuSound3Groups)[group_id].field_0x4 = 0;
            }
        }
    }
}

void fnReverb(NUFPAR *fpar) {
    NuFParGetWord(fpar);
    if (num_reverb_defs < 0x40) {
        NuStrNCpy(reverb_defs[num_reverb_defs].name, fpar->word_buf, 0x20);
        void *effect = fun_00698b40(fpar, reverb_buffer, plathitid);
        if (effect != 0 || (effect = fun_00698b10(reverb_buffer, plathitid)) != 0) {
            reverb_defs[num_reverb_defs++].effect = effect;
        }
    }
}

REVERBDEF *FUN_00550620(i32 index) {
    if (index >= 0 && index < num_reverb_defs) {
        return &reverb_defs[index];
    }
    return 0;
}

void *FUN_00550640(const char *name) {
    for (i32 i = 0; i < num_reverb_defs; i++) {
        if (NuStrICmp(reverb_defs[i].name, name) == 0) {
            return reverb_defs[i].effect;
        }
    }
    return 0;
}

extern "C" void NuFParPopCom(NUFPAR *parser);

void Unk_00550690(NUFPAR *fpar) {
    NuFParPopCom(fpar);
}

void fnIfPlatform(NUFPAR *fpar) {
    i32 match = 0;
    NuFParGetWord(fpar);
    while (fpar->word_buf[0] != '\0' && fpar->word_buf[0] != ';') {
        if (NuStrICmp(fpar->word_buf, "WINPC") == 0) {
            match = 1;
        }
        NuFParGetWord(fpar);
    }
    if (!match) {
        NuFParPushCom(fpar, audioCom);
    }
}

void fnBasePath(NUFPAR *fpar) {
    NuFParGetWord(fpar);
    NuStrCpy(g_audioBasePath, fpar->word_buf);
}

#define NUSOUND3_TAG_END 1 /* ends the list */

#define NUSOUND3_TAG_NONE 0 /* no value */

#define NUSOUND3_TAG_VOLUME 6 /* both channels */

#define NUSOUND3_TAG_SAMPLE 3 /* a single sample (first, and last = first + 1) */

#define NUSOUND3_TAG_STREAM 2 /* the stream index */

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct music_playback_s { // size 0x24
    i16 state;                    // 0x00
    i16 requested_track;          // 0x02
    i16 primary_stream;           // 0x04
    i16 current_track;            // 0x06
    i16 transition_frames;        // 0x08
    i16 queued_track;             // 0x0a
    i16 secondary_stream;         // 0x0c
    i16 resume_frames;            // 0x0e
    u8 pause_requested;           // 0x10
    u8 restore_requested;         // 0x11
    u8 stream_ready;              // 0x12
    u8 stream_ready_secondary;    // 0x13
    f32 seek_offset;              // 0x14
    f32 transition;               // 0x18
    u16 update_delay;             // 0x1c
    i16 resume_track;             // 0x1e
    void *track_data;             // 0x20
} MUSICPLAYBACK;

MUSICPLAYBACK Music = {0, -1, 0, -1, 0, -1, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0, -1};

i32 NuSound3PlayStereoV(i32 token, ...);

extern "C" void NuSound3Update(void);

extern "C" void NuSound3StopStereoStream(i32 index);
extern "C" i32 NOMUSIC;
extern "C" i32 NOSOUND;

extern "C" void NuSound3SetSFXPitch(i32 pitch);

extern "C" void NuSound3StopSFX(void);

typedef struct sfxent_s {
    i32 a, b, c, d, e, f, g;
} SFXENT;

extern char g_reverbBase[];
extern char *g_reverbBufPtr;
extern i32 g_sfxEntIdx;
extern "C" i32 NOSOUND;
extern char g_sfxClear[];

extern "C" NUFPAR *NuFParCreate(char *filename);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParInterpretWord(NUFPAR *parser);

extern "C" void NuFParDestroy(NUFPAR *parser);

extern "C" void NuSound3SetSampleTable(SFX_FILE_INFO *e, i32 a, i32 b);

extern "C" void NuSound3SetRequestTable(char *p, i32 n);

void LoadAudioConfig(char *filename, i32 a, i32 b) {
    NUFPAR *fpar;
    i32 count;
    g_reverbBufPtr = g_reverbBase;
    num_reverb_defs = 0;
    fpar = NuFParCreate(filename);
    if (fpar != 0) {
        NuFParPushCom(fpar, g_audioCom2);
        while (NuFParGetLine(fpar) != 0) {
            NuFParGetWord(fpar);
            if (*fpar->word_buf != 0) {
                NuFParInterpretWord(fpar);
            }
        }
        NuFParDestroy(fpar);
    }
    count = g_sfxEntIdx;
    g_sfxFileInfo[count].filename = 0;
    g_sfxFileInfo[count].pitch = 0;
    g_sfxFileInfo[count].static_sample = 0;
    g_sfxFileInfo[count].index = -1;
    NuSound3SetSampleTable(g_sfxFileInfo, a, b);
    memset(g_sfxClear, 0, 0xc8);
    if (NOSOUND == 0) {
        NuSound3SetRequestTable(g_sfxClear, 100);
    }
    NuSound3Update();
}

extern SFX_FILE_INFO *SfxFileTable;
extern "C" u16 g_globalSfxBits[];
extern "C" u16 SfxBits[];

void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file) {
    i32 i;
    i32 sample;
    cursor->addr = (cursor->addr + 3) & ~3u;
    g_soundMap = (i16 *)cursor->void_ptr;
    cursor->addr += 0x200;
    g_sfxFileInfo = (SFX_FILE_INFO *)((cursor->addr + 3) & ~3u);
    cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(SFX_FILE_INFO);
    memset(g_sfxFileInfo, 0, 1600 * sizeof(SFX_FILE_INFO));
    g_soundInfo = (NUSOUNDINFO *)((cursor->addr + 3) & ~3u);
    cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
    memset(g_soundInfo, 0, 1600 * sizeof(NUSOUNDINFO));
    g_soundInfoDefaults = (SfxEntryView *)((cursor->addr + 3) & ~3u);
    cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
    memset(g_soundInfoDefaults, 0, 1600 * sizeof(NUSOUNDINFO));
    CRC_Init(cursor, end);
    for (i = 0; i < 256; ++i) {
        g_soundMap[i] = -1;
    }
    g_sfxEntIdx = 0;
    g_soundNameIndex = 0;
    for (i = 0; i < SfxFileCount; ++i) {
        g_sfxFileInfo[i] = SfxFileTable[i];
        g_sfxFileInfo[i].index = i;
        NuStrCpy(g_sfxFilenameSlots[i], g_sfxFileInfo[i].filename);
        ++g_sfxEntIdx;
        ++g_numSfxNames;
        g_sfxFileInfo[i].filename = g_sfxFilenameSlots[i];
    }
    g_sfxFileInfo[i].filename = 0;
    g_sfxFileInfo[i].pitch = 0;
    g_sfxFileInfo[i].static_sample = 0;
    g_sfxFileInfo[i].index = -1;
    NuStrCpy(g_sfxConfigFilename, file);
    LoadAudioConfig((char *)file, (i32)cursor, end.addr);
    memset(g_globalSfxBits, 0, 200);
    if (g_soundInfo != 0) {
        for (i = 0; i < g_soundNameIndex; ++i) {
            if (g_soundInfo[i].pad4[0] & 0x20000) {
                sample = ((i32)(g_soundInfo[i].pad4[0] << 17)) >> 17;
                g_globalSfxBits[sample >> 4] |= (u16)(1 << (sample & 15));
            }
        }
    }
    PCByteCopy(SfxBits, g_globalSfxBits, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PauseGameAudio(i32 ignored) {
    if (NOSOUND == 0) {
        NuSound3StopSFX();
        NuSound3SetSFXPitch(0);
    }
}

#include <stddef.h>
// TCS layout, from saga-pc legoapi/render/core/gameliball.h

extern "C" i32 SfxFileCount;
extern SFX_FILE_INFO *SfxFileTable;

void Unk_00550ac0(void) {
}

i32 Unk_00550ad0(void) {
    return g_sfxEntIdx;
}

i32 Unk_00550ae0(void) {
    return g_soundNameIndex;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void SfxSetFileTable(SFX_FILE_INFO *records) {
    i32 index;

    SfxFileTable = records;
    SfxFileCount = 0;
    if (records == NULL) {
        return;
    }

    index = 0;
    while (records[index].filename != NULL) {
        NuStrLen(records[index].filename);
        index++;
        SfxFileCount++;
    }
}

// from saga-pc gameapi/gameliball.cpp
void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        NuSound3StopStereoStream(stream);
        NuSound3Update();
        NuSound3PlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track, NUSOUND3_TAG_VOLUME, volume,
                            one_shot != 0 ? 12 : NUSOUND3_TAG_NONE, NUSOUND3_TAG_END);
        NuSound3Update();
        Music.secondary_stream = (i16)stream;
        Music.transition_frames = 0;
    }
}

#define NUSOUND3_TAG_START_OFFSET 10 /* a double */

#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13

#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12

#define MUSIC_PLAYBACK_DUAL_STREAM 11

#define MUSIC_PLAYBACK_STOPPED 0

#define MUSIC_PLAYBACK_PLAYING 4

static void MusicPlayStream(i32 stream, i32 track, i32 volume, f32 seek_offset, i32 one_shot) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        NuSound3StopStereoStream(stream);
        NuSound3Update();
        NuSound3PlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track, NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                            seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE, NUSOUND3_TAG_END);
        NuSound3Update();
        Music.secondary_stream = (i16)stream;
        Music.transition_frames = 0;
    }
}

i32 Unk_00550c10(void) {
    return Music.current_track;
}

i32 Unk_00550c20(void) {
    return Music.queued_track;
}

extern f32 g_unk00931b9c;

void Unk_00550c30(f32 value) {
    g_unk00931b9c = value;
}

extern "C" i32 NOSOUND;
extern "C" i32 NOMUSIC;

void NuSoundUnk0052bb70(int which, int vol);

// from saga-pc gameapi/gameliball.cpp
void SetMusicVolume(f32 volume) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        MusicVolume = volume;
        if (Music.state == MUSIC_PLAYBACK_PLAYING) {
            NuSoundUnk0052bb70(Music.primary_stream, (i32)((f32)SfxFileTable[Music.current_track].index * volume));
        }
    }
}

void Unk_00550ca0(f32 value) {
    g_unk00931a2c = value;
}

i32 Unk_00550cb0(void) {
    return Music.requested_track;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void ResetPreSeek(void) {
    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM) {
        Music.current_track = -1;
    } else {
        Music.queued_track = -1;
        Music.requested_track = -1;
        Music.pause_requested = 0;
    }
    Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void MusicPreSeek(i32 track) {
    if (NOSOUND != 0 || NOMUSIC != 0 || track < 0) {
        return;
    }
    if (track <= SfxFileCount - 1 && (Music.state == MUSIC_PLAYBACK_PLAYING || Music.state == MUSIC_PLAYBACK_STOPPED) &&
        (Music.requested_track != track || Music.pause_requested != 0)) {
        Music.resume_track = (i16)track;
        Music.queued_track = (i16)track;
        Music.requested_track = (i16)track;
        (&Music.stream_ready)[Music.primary_stream] = 0;
        if (Music.transition_frames < 0x40 && Music.state != MUSIC_PLAYBACK_STOPPED) {
            Music.pause_requested = 1;
        } else {
            Music.pause_requested = 0;
            MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
            Music.seek_offset = 0.0f;
        }
    }
    if (track <= SfxFileCount - 1 &&
        (Music.state == MUSIC_PLAYBACK_DUAL_STREAM || Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
         Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) &&
        (Music.current_track != track || Music.pause_requested != 0)) {
        Music.current_track = (i16)track;
        Music.queued_track = (i16)track;
        Music.requested_track = (i16)track;
        Music.state = MUSIC_PLAYBACK_DUAL_STREAM;
        (&Music.stream_ready)[Music.primary_stream] = 0;
        if (Music.transition_frames >= 0x40) {
            Music.pause_requested = 0;
            MusicPlayStream(Music.primary_stream, track, 0, Music.seek_offset, 1);
            Music.seek_offset = 0.0f;
            Music.transition_frames = 0;
        } else {
            Music.pause_requested = 1;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void MusicPreSeekNow(i32 track) {
    if (track < 0 || track > SfxFileCount - 1) {
        return;
    }
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    Music.pause_requested = 0;
    MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
    Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void MusicSeekOffset(i32 track, f32 seek_offset) {
    if (seek_offset < 0.0f) {
        seek_offset = Music.seek_offset;
    }
    if (track < 0) {
        return;
    }
    if (track <= SfxFileCount - 1 && (Music.state == MUSIC_PLAYBACK_DUAL_STREAM || Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
                                      Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING)) {
        if (Music.current_track != track || Music.pause_requested != 0) {
            Music.current_track = (i16)track;
            Music.queued_track = (i16)track;
            Music.requested_track = -1;
            Music.state = MUSIC_PLAYBACK_DUAL_STREAM;
            (&Music.stream_ready)[Music.primary_stream] = 0;
            if (Music.transition_frames >= 0x40) {
                Music.pause_requested = 0;
                MusicPlayStream(Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume), seek_offset, 1);
                Music.seek_offset = 0.0f;
                Music.transition_frames = 0;
            } else {
                Music.pause_requested = 1;
            }
        }
        return;
    }
    if (track <= SfxFileCount - 1) {
        Music.current_track = (i16)track;
        Music.queued_track = (i16)track;
        Music.requested_track = (i16)track;
        Music.state = MUSIC_PLAYBACK_PLAYING;
        Music.pause_requested = 0;
        Music.transition_frames = 0;
        (&Music.stream_ready)[Music.primary_stream] = 0;
        MusicPlayStream(Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume), seek_offset, 1);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void SoundStopMusic(void) {
    if (NOSOUND == 0 && NOMUSIC == 0) {
        NuSound3StopStereoStream(0);
        NuSound3StopStereoStream(1);

        Music.transition = 0.0f;
        Music.state = MUSIC_PLAYBACK_STOPPED;
        Music.requested_track = -1;
        Music.current_track = -1;
        Music.queued_track = -1;
        Music.primary_stream = 0;
        Music.transition_frames = 0;
        Music.pause_requested = 0;
        Music.resume_frames = 0;
        Music.stream_ready = 0;
        Music.stream_ready_secondary = 0;
        Music.update_delay = 0;
        Music.restore_requested = 0;
        Music.resume_track = -1;
    }
}

extern "C" i32 NuSoundGetStereoStreamStatus(i32 stream);

extern "C" void NuSound3FlushLoops(void);

void NuSoundMgrUnk0052c5e0(void);

void FUN_00551170(void) {
    SoundStopMusic();
    NuSound3FlushLoops();
    NuSoundMgrUnk0052c5e0();
    NuSound3Update();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 PlayingCutMusic(void) {
    u8 *delay = &(&Music.stream_ready)[1 - Music.primary_stream];
    if (*delay != 0) {
        --*delay;
        return 0;
    }
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return 0;
    }
    return NuSoundGetStereoStreamStatus(1 - Music.primary_stream) != 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void ClearLinkedCutSceneMusic(void *context) {
    if (context == NULL || context == Music.track_data) {
        Music.track_data = NULL;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void SetLinkedCutSceneMusic(void *context, i32 state) {
    Music.track_data = context;
    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM || Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
        Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        Music.state = state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING : MUSIC_PLAYBACK_DUAL_STREAM;
    }
}

#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10

#define MUSIC_PLAYBACK_CROSSFADE_FAST 9

#define MUSIC_PLAYBACK_CROSSFADE_START 8

#define MUSIC_PLAYBACK_CROSSFADE 7

#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6

#define MUSIC_PLAYBACK_SWAP_FADE 5

extern "C" void NuSound3ResumeStereoStream(i32 index);
extern i32 PCStereoChannel1B;

extern "C" void NuSound3PauseStereoStream(i32 index);

int NuSoundUnk0052bb30(int which);

extern "C" void NuSound3CancelCheckStereo(void);

int NuSoundUnk0052bb50(int which);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 PlayCutMusic(i32 track, i32 state, void *context) {
    i32 started = 0;
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return 0;
    }
    if (track >= 0 && track <= SfxFileCount - 1) {
        Music.transition_frames = 0;
        Music.queued_track = (i16)track;
        (&Music.stream_ready)[1 - Music.primary_stream] = 6;
        NuSound3CancelCheckStereo();
        NuSoundUnk0052bb50(Music.primary_stream);
        NuSoundUnk0052bb70(Music.primary_stream, (i32)((f32)SfxFileTable[track].index * g_unk00931a2c));
        if (Music.requested_track == track && Music.pause_requested == 0 && NuSoundGetStereoStreamStatus(1 - Music.primary_stream) != 2) {
            NuSoundUnk0052bb30(1 - Music.primary_stream);
            NuSoundUnk0052bb70(1 - Music.primary_stream, (i32)((f32)SfxFileTable[track].index * g_unk00931a2c));
            NuSound3Update();
        } else {
            started = 1;
            PlayAMusic(1 - Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * g_unk00931a2c), 0);
        }
        Music.transition = 1.0f;
        Music.requested_track = -1;
        Music.pause_requested = 0;
        if (state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
            Music.state = MUSIC_PLAYBACK_DUAL_STREAM_PENDING;
        } else if (state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
            Music.state = MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
        } else {
            Music.state = Music.state != MUSIC_PLAYBACK_STOPPED ? MUSIC_PLAYBACK_DUAL_STREAM : MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
        }
        Music.track_data = context;
    }
    return started;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PlayAltGameMusic(i32 track) {
    Music.update_delay = 1;
    if (Music.requested_track == track && Music.pause_requested == 0) {
        NuSoundUnk0052bb30(1 - Music.primary_stream);
        NuSoundUnk0052bb70(1 - Music.primary_stream, (i32)((f32)SfxFileTable[track].index * MusicVolume));
        NuSound3Update();
        Music.resume_track = -1;
    } else {
        PlayAMusic(1 - Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PauseGameMusic(void) {
    if (NOMUSIC == 0 && NOSOUND == 0 && PCStereoChannel1B != -1 && Music.state != MUSIC_PLAYBACK_DUAL_STREAM &&
        Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP && Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        NuSound3CancelCheckStereo();
        NuSound3PauseStereoStream(Music.primary_stream);
        switch (Music.state) {
            case MUSIC_PLAYBACK_SWAP_FADE:
            case MUSIC_PLAYBACK_SWAP_FADE_FAST:
            case MUSIC_PLAYBACK_CROSSFADE:
            case MUSIC_PLAYBACK_CROSSFADE_START:
            case MUSIC_PLAYBACK_CROSSFADE_FAST:
            case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
                NuSound3PauseStereoStream(1 - Music.primary_stream);
                break;
        }
    }
    Music.restore_requested = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void RestoreGameMusic(void) {
    if ((NOMUSIC == 0 || NOSOUND == 0) && PCStereoChannel1B != -1) {
        if (Music.transition_frames <= 0x18) {
            Music.restore_requested = 1;
            return;
        }
        if (Music.state != MUSIC_PLAYBACK_DUAL_STREAM && Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
            Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
            NuSound3ResumeStereoStream(Music.primary_stream);
            switch (Music.state) {
                case MUSIC_PLAYBACK_SWAP_FADE:
                case MUSIC_PLAYBACK_SWAP_FADE_FAST:
                case MUSIC_PLAYBACK_CROSSFADE:
                case MUSIC_PLAYBACK_CROSSFADE_START:
                case MUSIC_PLAYBACK_CROSSFADE_FAST:
                case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
                    NuSound3ResumeStereoStream(1 - Music.primary_stream);
                    break;
            }
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void StopAltGameMusic(void) {
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(1 - Music.primary_stream);
    Music.update_delay = 0;
    Music.queued_track = -1;
    Music.requested_track = -1;
    if (Music.resume_track >= 0) {
        MusicPreSeek(Music.resume_track);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PauseGameCut(void) {
    struct music_playback_s *music;
    if (NOMUSIC != 0 || NOSOUND != 0 || PCStereoChannel1B == -1) {
        return;
    }

    music = &Music;
    if (music->state != MUSIC_PLAYBACK_DUAL_STREAM && music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        return;
    }
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void RestoreGameCut(void) {
    MUSICPLAYBACK *music = &Music;

    if (NOMUSIC != 0 && NOSOUND != 0) {
        return;
    }
    if (PCStereoChannel1B == -1) {
        return;
    }
    if (music->state != MUSIC_PLAYBACK_DUAL_STREAM && music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
        return;
    }
    NuSound3ResumeStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PauseGameSfx(void) {
    NuSound3StopSFX();
    NuSound3FlushLoops();
    NuSound3SetSFXPitch(0);
}

extern int PCStereoChannel1B;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void PlayMusic(i32 track, i32 mode) {
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return;
    }
    if (track < 0 || track > SfxFileCount - 1) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
        Music.restore_requested = 0;
        Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
        Music.queued_track = Music.current_track;
        Music.current_track = (i16)track;
        Music.transition = 0.0f;
        return;
    }
    Music.queued_track = Music.current_track;
    Music.current_track = (i16)track;
    Music.transition_frames = 0;
    if (Music.state != MUSIC_PLAYBACK_STOPPED && mode != 1 && PCStereoChannel1B != -1) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
        (&Music.stream_ready)[Music.primary_stream] = 0;
        if (Music.requested_track == track && Music.pause_requested == 0) {
            Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
            NuSoundUnk0052bb30(Music.primary_stream);
            NuSoundUnk0052bb70(Music.primary_stream, 0);
            NuSound3Update();
        } else {
            Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST_START : MUSIC_PLAYBACK_CROSSFADE_START;
            PlayAMusic(Music.primary_stream, track, 0, 0);
        }
        Music.pause_requested = 0;
        Music.transition = 0.0f;
        Music.restore_requested = 0;
        Music.requested_track = -1;
        return;
    }
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.requested_track == track && Music.state != MUSIC_PLAYBACK_DUAL_STREAM) {
        Music.primary_stream = (i16)(1 - Music.primary_stream);
    }
    NuSound3StopStereoStream(1 - Music.primary_stream);
    if (Music.requested_track == track && Music.pause_requested == 0 && NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
        NuSoundUnk0052bb30(Music.primary_stream);
        NuSoundUnk0052bb70(Music.primary_stream, (i32)((f32)SfxFileTable[track].index * MusicVolume));
        NuSound3Update();
    } else {
        PlayAMusic(Music.primary_stream, track, (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
    }
    Music.pause_requested = 0;
    Music.transition = 1.0f;
    Music.restore_requested = 0;
    Music.state = MUSIC_PLAYBACK_PLAYING;
    Music.requested_track = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void SwapMusic(i32 mode) {
    i32 previous_track;
    i32 track;
    if (NOSOUND != 0 || NOMUSIC != 0) {
        return;
    }
    previous_track = Music.current_track;
    Music.primary_stream = (i16)(1 - Music.primary_stream);
    Music.current_track = Music.queued_track;
    Music.queued_track = (i16)previous_track;
    track = Music.current_track;
    NuSoundUnk0052bb30(Music.primary_stream);
    if (mode == 1) {
        NuSoundUnk0052bb70(Music.primary_stream, (i32)((f32)SfxFileTable[track].index * MusicVolume));
        NuSoundUnk0052bb50(1 - Music.primary_stream);
        NuSoundUnk0052bb70(1 - Music.primary_stream, 0);
        Music.transition = 1.0f;
        Music.state = MUSIC_PLAYBACK_PLAYING;
    } else {
        if (Music.state == 5 || Music.state == 6) {
            Music.transition = 1.0f - Music.transition;
        } else {
            Music.transition = 0.0f;
        }
        NuSoundUnk0052bb70(Music.primary_stream, (i32)((f32)SfxFileTable[track].index * Music.transition));
        Music.state = mode == 3 ? 6 : 5;
    }
    NuSound3Update();
}

extern "C" void NuSound3SetStreamVolume(i32 stream, i32 vol);

struct INSTNUGCUTSCENE {
    char pad0[0x88];
    u32 flags_88;
};

#define NUGCUTSCENE_INST_PLAYING 2

void SoundUpdate(f32 frame_time) {
    if (Music.update_delay != 0 || frame_time == 0.0f) {
        return;
    }
    switch (Music.state) {
        case MUSIC_PLAYBACK_CROSSFADE_START:
        case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
            if (NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
                Music.state = MUSIC_PLAYBACK_CROSSFADE;
            }
            break;
        case MUSIC_PLAYBACK_SWAP_FADE:
        case MUSIC_PLAYBACK_SWAP_FADE_FAST:
        case MUSIC_PLAYBACK_CROSSFADE:
        case MUSIC_PLAYBACK_CROSSFADE_FAST:
            if (Music.state == MUSIC_PLAYBACK_CROSSFADE_FAST || Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
                Music.transition = frame_time + frame_time + Music.transition;
            } else {
                Music.transition = frame_time * 0.2f + Music.transition;
            }
            if (Music.transition >= 1.0f) {
                Music.transition = 1.0f;
                if (Music.state == MUSIC_PLAYBACK_SWAP_FADE || Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
                    NuSound3PauseStereoStream(1 - Music.primary_stream);
                } else {
                    NuSound3StopStereoStream(1 - Music.primary_stream);
                }
                Music.state = MUSIC_PLAYBACK_PLAYING;
                Music.transition_frames = 0;
            }
            if (Music.current_track != -1) {
                NuSound3SetStreamVolume(Music.primary_stream,
                                        (i32)((f32)SfxFileTable[Music.current_track].index * Music.transition * MusicVolume));
            }
            if (Music.queued_track != -1) {
                NuSound3SetStreamVolume(1 - Music.primary_stream,
                                        (i32)((f32)SfxFileTable[Music.queued_track].index * (1.0f - Music.transition) * MusicVolume));
            }
            break;
        case MUSIC_PLAYBACK_DUAL_STREAM:
        case MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP:
        case MUSIC_PLAYBACK_DUAL_STREAM_PENDING:
            if ((Music.track_data != NULL && (((INSTNUGCUTSCENE *)Music.track_data)->flags_88 & NUGCUTSCENE_INST_PLAYING) != 0) ||
                NuSoundGetStereoStreamStatus(1 - Music.primary_stream) == 2) {
                Music.resume_frames = 0;
            } else {
                if (Music.resume_frames < 0x40) {
                    Music.resume_frames++;
                }
                if (Music.resume_frames > 8 && Music.current_track != -1 && Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING &&
                    NuSoundGetStereoStreamStatus(Music.primary_stream) != 2 && Music.pause_requested == 0) {
                    if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
                        Music.state = MUSIC_PLAYBACK_STOPPED;
                        NuSound3StopStereoStream(1 - Music.primary_stream);
                        NuSound3StopStereoStream(Music.primary_stream);
                    } else {
                        Music.state = MUSIC_PLAYBACK_PLAYING;
                        NuSound3StopStereoStream(1 - Music.primary_stream);
                        NuSound3ResumeStereoStream(Music.primary_stream);
                    }
                    Music.transition = 1.0f;
                    NuSound3SetStreamVolume(Music.primary_stream, (i32)((f32)SfxFileTable[Music.current_track].index * MusicVolume));
                    NuSound3Update();
                    Music.transition_frames = 0;
                    Music.requested_track = -1;
                }
            }
            if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
                if (Music.transition_frames < 0x80) {
                    Music.transition_frames++;
                }
                if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
                    MusicPreSeek(Music.requested_track);
                }
            }
            break;
        case MUSIC_PLAYBACK_PLAYING:
            if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
                if (Music.transition_frames < 0x80) {
                    Music.transition_frames++;
                }
                if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
                    MusicPreSeek(Music.requested_track);
                }
                if (Music.transition_frames > 0x18 && Music.restore_requested != 0) {
                    RestoreGameMusic();
                    Music.restore_requested = 0;
                }
            }
            break;
    }
}

i32 Unk_00551eb0(void) {
    return Music.state;
}

i32 Unk_00551ec0(void) {
    return 0;
}

extern void(__stdcall *g_unk02a178fc)(void *);

static __declspec(noinline) void Unk_00551ed0(void *p) {
    g_unk02a178fc(p);
}

// Keeps Unk_00551ed0 alive and static until its caller is in this file.
void Unk_InlineUser_00551ed0(void *p) {
    Unk_00551ed0(p);
}

// from saga-pc gameapi/gameliball.cpp
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
    f64 four_ac;
    f64 b_squared;
    f32 root;
    if (a == 0.0f) {
        if (b == 0.0f) {
            return 0;
        }
        *first = *second = -c / b;
        return 1;
    }
    four_ac = 4.0 * a * c;
    b_squared = (f64)b * b;
    if (four_ac > b_squared) {
        return 0;
    }
    if (four_ac == b_squared) {
        *first = *second = -b / (a * 2.0f);
        return 1;
    }
    root = NuFsqrt(b_squared - four_ac);
    *first = (-b - root) / (a * 2.0f);
    *second = (root - b) / (a * 2.0f);
    return 1;
}

#include <stdlib.h>

#include "lb1/nu2api/numusic/debris_types.h"
extern volatile i32 g_unk00a236e4;

extern "C" __declspec(dllimport) void __stdcall Sleep(ULONG ms);

void FUN_00551fe0() {
    while (g_unk00a236e4 != 0) {
        Sleep(1);
    }
    g_unk00a236e4 = 1;
}

// write it here

void Unk_00552010(void) {
    g_unk00a236e4 = 0;
}

struct Unk0055bb80Entry {
    char pad0[0x185];
    char flag;
    char pad1[0x330 - 0x186];
};

void FUN_00552ff0(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x = particle->position.x * (f64)2.0f;
    particle->momentum.z = particle->position.z * (f64)2.0f;
}

// from saga-pc gameapi/gameliball.cpp
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x = particle->position.x * (f64)5.4f;
    particle->momentum.y = particle->position.y * (f64)5.4f;
    particle->momentum.z = particle->position.z * (f64)5.4f;
}

// from saga-pc gameapi/gameliball.cpp
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x = -particle->position.x;
    particle->momentum.z = -particle->position.z;
}

void FUN_00553060(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x = particle->position.x * (f64)4.0f;
    particle->momentum.z = particle->position.z * (f64)4.0f;
}

void FUN_00553080(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x = particle->position.x * (f64)16.0f;
    particle->momentum.z = particle->position.z * (f64)16.0f;
}

// from saga-pc gameapi/gameliball.cpp
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect, DEBRISPARTICLE *particle) {
    particle->momentum.x += particle->position.x * -(f64)0.6f;
    particle->momentum.z += particle->position.z * -(f64)0.6f;
    particle->position.y -= NuFsqrt(particle->position.x * particle->position.x + particle->position.z * particle->position.z) * (f64)0.4f;
    particle->inverse_lifetime = 64.0 / ((f32)rand() * effect->particle_lifetime / 1503238528.0 + effect->particle_lifetime);
}

extern u32 debris_trash_size;
extern i32 EDPP_MAX_DMADEBTYPES;
extern i32 g_unk00931fe8;
extern i32 g_unk00931fe4;
extern u32 debris_trash_space;

struct CopyMtl {
    u8 pad0[0x40];

    union {
        u32 attr;

        struct {
            u32 alpha_mode : 4;
            u32 filter_mode : 2;
            u32 attrib6 : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2;
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 1;
            u32 alpha_test : 3;
            u32 attrib23 : 9;
        };
    };

    union {
        u32 flags;

        struct {
            u32 alpha_fail : 2;
            u32 flags2 : 30;
        };
    };

    u8 pad48[0x54 - 0x48];
    f32 dx, dy, dz;      // 0x54
    f32 transform_scale; // 0x60
    u8 pad64[0x70 - 0x64];
    f32 opacity; // 0x70
    i16 tex;     // 0x74
    u16 prio;    // 0x76
    u8 pad78[0x99 - 0x78];
    u8 material_kind; // 0x99
    u8 pad9a[0x1f0 - 0x9a];
    u32 vertex_format; // 0x1f0
};
struct numtl_s;

extern "C" numtl_s *NuMtlCreate3D(i32 count);
struct numtl_s;

extern "C" void NuMtlUpdate(numtl_s *mtl);

CopyMtl *CreateCopyMat(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode, i32 depth_mode, i32 filter_mode) {
    CopyMtl *material;
    CopyMtl *original = source;
    if (source == NULL) {
        return NULL;
    }
    material = (CopyMtl *)NuMtlCreate3D(1);
    material->dx = 1.0f;
    material->dy = 1.0f;
    material->dz = 1.0f;
    material->opacity = 0.999f;
    material->attr =
        (material->attr & 0xffff2fc0) | ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200) << 4) | ((u32)alpha_mode & 15);
    if (enable_uv_mode != 0) {
        material->flags |= 4;
    }
    material->attr = (material->attr & 0xfffff5ff) | 0x500;
    material->tex = original->tex;
    material->prio = original->prio;
    material->flags = (material->flags & 0xfffffffd) | 1;
    NuMtlUpdate((numtl_s *)material);
    return material;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisReserveTrashableSpace(VARIPTR *buffer, VARIPTR end, i32 chunk_count, i32 glass_chunk_count) {
    if (debris_trash_space == 0) {
        u32 start = (buffer->addr + 0x7f) & ~0x7f;
        buffer->addr = start;
        g_unk00931fe4 = chunk_count;
        g_unk00931fe8 = glass_chunk_count;
        debris_trash_space = start;
        buffer->addr += EDPP_MAX_DMADEBTYPES * 0xa4c + chunk_count * 0x430 + glass_chunk_count * 0x1b0;
        debris_trash_size = buffer->addr - start;
    }
}
struct debris_particle_chunk_s;
extern struct debris_particle_chunk_s **freedebchunks;
extern struct debris_particle_chunk_s **freedebchunksglass;
extern DEBRIS_RENDER_CHUNK *g_unk00a23584;
extern i32 freedebchkptr;
extern i32 g_unk00a0a434;
extern struct debris_part_header_s **DmaDebTypes;

extern "C" i32 NuTexRead(char *path, VARIPTR *buf, VARIPTR buf_end);

extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];

extern i32 g_unk00a0a250;

extern DEBRIS_CHUNK_CONTROL *g_unk009f2320[2];

// The trash space's overflow report, compiled out. The test in front of it is
// what tells DebrisSetup2's compile that the end is read.
static inline void DebrisTrashReport(u32 cursor, u32 end) {
}

struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);

struct debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory, i32 *size);

struct debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size);

extern DEBRIS_CHUNK_CONTROL **g_unk009e5918;

extern DEBRIS_CHUNK_CONTROL *debris_chunk_controls;

extern i32 debris_setup_called;

void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
    u32 cursor;
    i32 i;
    i32 size;
    if (debris_setup_called == 0) {
        return;
    }
    cursor = debris_trash_space;
    if (cursor == 0) {
        if (buffer == NULL) {
            return;
        }
        buffer->addr = (buffer->addr + 0xf) & ~0xf;
        cursor = buffer->addr;
    }
    memset(debris_chunk_controls, 0, (g_unk00931fe4 + g_unk00931fe8) * 2 * sizeof(DEBRIS_CHUNK_CONTROL));
    memset(g_unk009e5918, 0, (g_unk00931fe4 + g_unk00931fe8) * 2 * sizeof(DEBRIS_CHUNK_CONTROL *));
    memset(freedebchunks, 0, g_unk00931fe4 * sizeof(debris_particle_chunk_s *));
    memset(freedebchunksglass, 0, g_unk00931fe8 * sizeof(debris_particle_chunk_s *));
    memset(g_unk00a23584, 0, (g_unk00931fe4 + g_unk00931fe8) * sizeof(DEBRIS_RENDER_CHUNK));
    for (i = 0; i < g_unk00931fe4; ++i) {
        freedebchunks[i] = CreateDmaParticleSet((void *)cursor, &size);
        cursor += size;
    }
    for (i = 0; i < g_unk00931fe8; ++i) {
        freedebchunksglass[i] = CreateDmaParticleSetGlass((void *)cursor, &size);
        cursor += size;
    }
    freedebchkptr = 0;
    g_unk00a0a434 = 0;
    for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
        DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
        cursor += size;
    }
    if (cursor > end->addr) {
        DebrisTrashReport(cursor, end->addr);
    }
    if (debris_trash_space == 0) {
        debris_trash_space = buffer->addr;
        debris_trash_size = cursor - buffer->addr;
        buffer->addr = cursor;
    }
    g_unk009f2320[0] = NULL;
    g_unk009f2320[1] = NULL;
    for (i = 0; i < (g_unk00931fe4 + g_unk00931fe8) * 2; ++i) {
        g_unk009e5918[i] = &debris_chunk_controls[i];
    }
    g_unk00a0a250 = 0;
    for (i = 0; i < (g_unk00931fe4 + g_unk00931fe8); ++i) {
        g_unk00a23584[i].particle_chunk = NULL;
        g_unk00a23584[i].effect = NULL;
        g_unk00a23584[i].key = NULL;
        g_unk00a23584[i].previous = NULL;
        g_unk00a23584[i].next = NULL;
    }
    for (i = 0; i < 5; ++i) {
        ParticleChunkRenderStack[i] = NULL;
    }
}

static CopyMtl *FUN_005534a0(char *path, VARIPTR *buffer, VARIPTR buffer_end, i32 disable_depth_write, i32 alpha_mode, i32 sort_priority,
                             i32 depth_mode) {
    i32 texture_id = NuTexRead(path, buffer, buffer_end);
    CopyMtl *material;
    buffer->addr = (buffer->addr + 15) & ~15;
    material = (CopyMtl *)NuMtlCreate3D(1);
    material->dx = 1.0f;
    material->dy = 1.0f;
    material->dz = 1.0f;
    material->opacity = 0.999f;
    material->attr = (material->attr & 0xfffe2ff0) | (((u32)depth_mode & 3) << 14) | ((u32)alpha_mode & 15) | 0x22000;
    if (disable_depth_write != 0) {
        material->flags |= 4;
    }
    material->tex = (u16)texture_id;
    material->prio = (u16)sort_priority;
    NuMtlUpdate((numtl_s *)material);
    return material;
}

void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack) {
    DEBRIS_RENDER_CHUNK *current;
    DEBRIS_RENDER_CHUNK *next;
    chunk->next = NULL;
    chunk->previous = NULL;
    if (*stack == NULL) {
        *stack = chunk;
        return;
    }
    current = *stack;
    next = current->next;
    if (chunk->render_priority > current->render_priority) {
        chunk->next = current;
        current->previous = chunk;
        *stack = chunk;
        return;
    }
    if (chunk->render_priority == current->render_priority && (u32)chunk->effect <= (u32)current->effect) {
        chunk->next = current;
        current->previous = chunk;
        *stack = chunk;
        return;
    }
    while (next != NULL && (chunk->render_priority < next->render_priority ||
                            (chunk->render_priority == next->render_priority && (u32)chunk->effect > (u32)next->effect))) {
        current = next;
        next = next->next;
    }
    current->next = chunk;
    chunk->previous = current;
    if (next != NULL) {
        chunk->next = next;
        next->previous = chunk;
    }
}

// from saga-pc gameapi/gameliball.cpp
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk, DEBRIS_RENDER_CHUNK **stack) {
    if (*stack == chunk) {
        DEBRIS_RENDER_CHUNK *next = chunk->next;
        *stack = next;
        if (next != NULL) {
            next->previous = NULL;
        }
    } else if (chunk->previous != NULL) {
        chunk->previous->next = chunk->next;
        if (chunk->next != NULL) {
            chunk->next->previous = chunk->previous;
        }
    }
    chunk->previous = NULL;
    chunk->next = NULL;
}

extern "C" void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

void FUN_00669ec0(NUVEC *out, NUVEC *v, NUMTX *m);

extern u32 debrisseed;

extern void FUN_006c5280(DEBRIS_INFO *);

// from saga-pc gameapi/gameliball.cpp
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    DEBRISPARTICLE *particle = effect->particle_type == 7
                                   ? &key->particle_chunks[key->particle_cursor / 12]->particles[key->particle_cursor % 12]
                                   : &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

    NUVEC random_position;
    NUVEC displacement;
    NuVecScale(&displacement, &effect->emitter_velocity, time - key->emission_time);

    random_position.x = NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.x - effect->emitter_random_extent.x;
    random_position.y = NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.y - effect->emitter_random_extent.y;
    random_position.z = NuRandFloatSeeded(&debrisseed) * 2.0f * effect->emitter_random_extent.z - effect->emitter_random_extent.z;
    FUN_00669ec0(&random_position, &random_position, &key->emitter_orientation);
    particle->position.x = random_position.x + displacement.x;
    particle->position.y = random_position.y + displacement.y;
    particle->position.z = random_position.z + displacement.z;

    random_position.x = NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x;
    random_position.y = (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) + effect->momentum_base;
    random_position.z = NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y;
    FUN_00669ec0(&random_position, &random_position, &key->emitter_orientation);
    particle->momentum.x = random_position.x;
    particle->momentum.y = random_position.y;
    particle->momentum.z = random_position.z;
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;

    for (i32 trail = 0; trail < effect->trail_count; ++trail) {
        if (key->particle_cursor >= key->particle_count) {
            key->particle_cursor = 0;
        }
        DEBRISPARTICLE *trail_particle = effect->particle_type == 7
                                             ? &key->particle_chunks[key->particle_cursor / 12]->particles[key->particle_cursor % 12]
                                             : &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
        key->particle_cursor++;
        *trail_particle = *particle;
        trail_particle->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
    }

    if (effect->native_data == NULL) {
        FUN_006c5280(effect);
    }
    return particle;
}

extern "C" void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);

extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
    i32 angle_y = static_cast<i32>((NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) +
                                   effect->emitter_random_extent.y);
    i32 angle_z = static_cast<i32>((NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y) +
                                   effect->emitter_random_extent.z);
    NUVEC vector;
    vector.y = effect->scale_in_time != 0.0f && effect->scale_in_time > globaltime - key->last_update_time
                   ? (globaltime - key->last_update_time) / effect->scale_in_time * effect->emitter_random_extent.x
                   : effect->emitter_random_extent.x;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.y = (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x) + effect->momentum_base;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    for (i32 trail = 0; trail < effect->trail_count; ++trail) {
        if (key->particle_cursor >= key->particle_count) {
            key->particle_cursor = 0;
        }
        DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
        key->particle_cursor++;
        *copy = *particle;
        copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
    }
    if (effect->native_data == NULL) {
        FUN_006c5280(effect);
    }
    return particle;
}

DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
    NUVEC displacement;
    NuVecScale(&displacement, &effect->emitter_velocity, time - key->emission_time);
    NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
    i32 angle_y = static_cast<i32>(displacement.y + static_cast<f32>(key->emitter_rotation_x));
    i32 angle_z = static_cast<i32>(displacement.z + static_cast<f32>(key->emitter_rotation_y));
    NUVEC vector;
    vector.y = displacement.x;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.y = (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x) + effect->momentum_base;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    for (i32 trail = 0; trail < effect->trail_count; ++trail) {
        if (key->particle_cursor >= key->particle_count) {
            key->particle_cursor = 0;
        }
        DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
        key->particle_cursor++;
        *copy = *particle;
        copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
    }
    if (effect->native_data == NULL) {
        FUN_006c5280(effect);
    }
    if (effect->rotor_speed_x == 0.0f) {
        key->emitter_rotation_x = 0;
    } else {
        key->emitter_rotation_x += static_cast<i16>(static_cast<i32>(effect->rotor_speed_x));
    }
    if (effect->rotor_speed_y == 0.0f) {
        key->emitter_rotation_y = 0;
    } else {
        key->emitter_rotation_y += static_cast<i16>(static_cast<i32>(effect->rotor_speed_y));
    }
    return particle;
}

DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
    NUVEC displacement;
    NuVecScale(&displacement, &effect->emitter_velocity, time - key->emission_time);
    NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
    i32 random_angle = static_cast<i32>(NuRandFloatSeeded(&debrisseed) * 65536.0 - 32768.0);
    f32 lower_sine = NuSinApprox(static_cast<i32>(displacement.z - effect->rotor_speed_y));
    f32 upper_sine = NuSinApprox(static_cast<i32>(effect->rotor_speed_y + displacement.z));
    f32 sine = NuRandFloatSeeded(&debrisseed) * (upper_sine - lower_sine) + lower_sine;
    i32 angle_z = NuASin(sine);
    i32 angle_y =
        static_cast<i32>(displacement.y) + static_cast<i32>(static_cast<f32>(random_angle) * effect->rotor_speed_x * 0.000030517578125);
    NUVEC vector;
    vector.x = displacement.x;
    vector.z = 0.0f;
    vector.y = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.x = (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x) + effect->momentum_base;
    vector.z = 0.0f;
    vector.y = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    for (i32 trail = 0; trail < effect->trail_count; ++trail) {
        if (key->particle_cursor >= key->particle_count) {
            key->particle_cursor = 0;
        }
        DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
        key->particle_cursor++;
        *copy = *particle;
        copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
    }
    if (effect->native_data == NULL) {
        FUN_006c5280(effect);
    }
    return particle;
}

DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
    if (key->particle_cursor >= key->particle_count) {
        key->particle_cursor = 0;
    }
    if (effect->particle_type == 7) {
        return NULL;
    }
    DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    particle->start_time = time;
    key->emission_epoch = time;
    particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
    NUVEC vector;
    i32 angle_y = static_cast<i32>((NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_x - effect->rotor_speed_x) +
                                   effect->emitter_random_extent.y);
    i32 angle_z = static_cast<i32>((NuRandFloatSeeded(&debrisseed) * 2.0f * effect->rotor_speed_y - effect->rotor_speed_y) +
                                   effect->emitter_random_extent.z);
    if (effect->scale_in_time != 0.0f && effect->scale_in_time > globaltime - key->last_update_time) {
        vector.y = (globaltime - key->last_update_time) / effect->scale_in_time * effect->emitter_random_extent.x;
    } else {
        vector.y = effect->emitter_random_extent.x;
    }
    i32 segment_angle = 0x10000 / effect->radial_segments;
    f32 fraction = static_cast<f32>((angle_y + 0x10000) % segment_angle) / segment_angle;
    i32 phase = static_cast<i32>(fraction * 32768.0);
    fraction = 1.0f - NuSinApprox(phase);
    fraction = (1.0f - effect->radial_floor) * fraction + effect->radial_floor;
    vector.y = fraction * vector.y;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->position.x = vector.x;
    particle->position.y = vector.y;
    particle->position.z = vector.z;
    vector.y = (NuRandFloatSeeded(&debrisseed) * 2.0f * effect->momentum_random_x - effect->momentum_random_x) + effect->momentum_base;
    vector.z = 0.0f;
    vector.x = 0.0f;
    NuVecRotateZ(&vector, &vector, angle_z);
    NuVecRotateY(&vector, &vector, angle_y);
    FUN_00669ec0(&vector, &vector, &key->emitter_orientation);
    particle->momentum.x = vector.x;
    particle->momentum.y = vector.y;
    particle->momentum.z = vector.z;
    if (key->momentum_adjuster != NULL) {
        key->momentum_adjuster(key, effect, particle);
    }
    particle->position.x += key->emission_position.x;
    particle->position.y += key->emission_position.y;
    particle->position.z += key->emission_position.z;
    particle->momentum.x += key->momentum.x;
    particle->momentum.y += key->momentum.y;
    particle->momentum.z += key->momentum.z;
    for (i32 trail = 0; trail < effect->trail_count; ++trail) {
        if (key->particle_cursor >= key->particle_count) {
            key->particle_cursor = 0;
        }
        DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]->particles[key->particle_cursor % 32];
        key->particle_cursor++;
        *copy = *particle;
        copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
    }
    if (effect->native_data == NULL) {
        FUN_006c5280(effect);
    }
    return particle;
}

DEBRISPARTICLE *FUN_00552fd0(DEBRISKEY *key, DEBRIS_INFO *effect, f32 time) {
    return GenDebIndex(key, effect, time);
}

extern i32 debris_sort_this_stack;
extern struct debris_render_chunk_s *ParticleChunkRenderStack[5];
extern i32 debris_update_this_stack;
extern i32 debris_update_delay;
extern i32 g_unk0093205c;

void SortDebrisRenderStack(void) {
    i32 stack_index;
    i32 start;
    DEBRIS_RENDER_CHUNK *chunk;
    if (--g_unk0093205c > 0) {
        return;
    }
    g_unk0093205c = 6;
    stack_index = debris_sort_this_stack;
    start = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
        do {
            if (++stack_index >= 5) {
                stack_index = 0;
            }
            if (stack_index == start) {
                break;
            }
        } while (ParticleChunkRenderStack[stack_index] == NULL);
        debris_sort_this_stack = stack_index;
    }
    chunk = ParticleChunkRenderStack[stack_index];
    while (chunk != NULL) {
        DEBRIS_RENDER_CHUNK *next = chunk->next;
        if (next == NULL) {
            return;
        }
        if (chunk->render_priority < next->render_priority ||
            (chunk->render_priority == next->render_priority && (u32)chunk->effect > (u32)next->effect)) {
            break;
        }
        chunk = chunk->next;
    }
    if (chunk != NULL) {
        chunk = chunk->next;
        if (chunk != NULL) {
            RemoveChunkFromRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
            AddChunkToRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void UpdateDebrisRenderStackPriority(void) {
    i32 stack_index;
    i32 start;
    DEBRIS_RENDER_CHUNK *chunk;
    if (--debris_update_delay > 0) {
        return;
    }
    debris_update_delay = 6;
    stack_index = debris_update_this_stack;
    start = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
        do {
            if (++stack_index >= 5) {
                stack_index = 0;
            }
            if (stack_index == start) {
                break;
            }
        } while (ParticleChunkRenderStack[stack_index] == NULL);
        debris_update_this_stack = stack_index;
        if (ParticleChunkRenderStack[stack_index] == NULL) {
            return;
        }
    }
    for (chunk = ParticleChunkRenderStack[debris_sort_this_stack]; chunk != NULL; chunk = chunk->next) {
        DEBRISKEY *key = chunk->key;
        if (key != NULL) {
            if (key->timed_flags != 0) {
                f32 priority = key->render_priority + key->cutoff_distance * 25.0;
                if (priority > 65535.0) {
                    priority = 65535.0f;
                }
                chunk->render_priority = (u16)(i32)priority;
            } else {
                chunk->render_priority = key->render_priority;
            }
        }
    }
}
extern struct debris_key_s *debkeydata;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebAlloc(void) {
    i32 i;
    i32 slot;
    if (freedebkeyptr >= maxdebkeys) {
        return -1;
    }

    slot = freedebkeys[freedebkeyptr++];
    for (i = 0; i < 32; ++i) {
        debkeydata[slot].particle_chunks[i] = NULL;
    }
    debkeydata[slot].allocated_chunk_count = 0;
    debkeydata[slot].particle_cursor = 0;
    debkeydata[slot].particle_count = 0;
    debkeydata[slot].previous_allocated_chunk_count = 0;
    debkeydata[slot].previous_particle_count = 0;
    debkeydata[slot].controlled_chunk_count = 0;
    debkeydata[slot].portal_room = -1;
    debkeydata[slot].gscene = NULL;
    debkeydata[slot].status = 1;
    debkeydata[slot].visible = 1;
    debkeydata[slot].draw_enabled = 1;
    debkeydata[slot].user_data = NULL;
    debkeydata[slot].allocation_index = slot;
    debkeydata[slot].custom_facing = 0;
    return slot;
}

// from saga-pc gameapi/gameliball.cpp
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
        stack = &(*stack)->next;
    }
    control->next = *stack;
    *stack = control;
}

// from saga-pc gameapi/gameliball.cpp
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control, DEBRIS_CHUNK_CONTROL **stack) {
    DEBRIS_CHUNK_CONTROL **link = stack;
    while (*link != NULL) {
        if (*link == control) {
            *link = control->next;
            break;
        }
        link = &(*link)->next;
    }
    control->next = NULL;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct debris_particle_chunk_s DEBRIS_PARTICLE_CHUNK;

// from saga-pc gameapi/gameliball.cpp
void RemoveAnyChunkControls(DEBRIS_PARTICLE_CHUNK *chunk) {
    i32 i;
    for (i = 0; i < 2; ++i) {
        DEBRIS_CHUNK_CONTROL *control = g_unk009f2320[i];
        while (control != NULL) {
            DEBRIS_CHUNK_CONTROL *next = control->next;
            if (control->particle_chunk == chunk) {
                RemoveChunkControlFromStack(control, &g_unk009f2320[i]);
                g_unk009e5918[--g_unk00a0a250] = control;
                control->particle_chunk = NULL;
            }
            control = next;
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusAlwaysOff(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusAlwaysOn(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 2;
    }
}

void DebFreeChunksInstantly(i32 *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStatusNormal(i32 *handle) {
    if (*handle != -1) {
        debkeydata[*handle].status = 1;
    }
}
extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
extern "C" void DebrisTypeStatusAlwaysOff(i32 type) {
    if (type != -1) {
        debtab[type]->status = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
extern "C" void DebrisTypeStatusAlwaysOn(i32 type) {
    if (type != -1) {
        debtab[type]->status = 2;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisTypeStatusNormal(i32 index) {
    if (index != -1) {
        debtab[index]->status = 1;
    }
}

extern i32 freeDmaDebType;
extern i32 debinf_count;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisTypesReleaseDmaData(void) {
    i32 i;
    for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
            DmaDebTypes[--freeDmaDebType] = debtab[i]->native_data;
            debtab[i]->native_data = NULL;
        }
    }
}

void DebFreeChunksInstantly(i32 *handle) {
    DEBRIS_INFO *effect;
    i32 i;
    i32 panel_time;
    DEBRIS_CHUNK_CONTROL *control;
    if (debkeydata[*handle].effect_index == 0) {
        return;
    }
    effect = debtab[debkeydata[*handle].effect_index];
    if (debkeydata[*handle].allocated_chunk_count == 0) {
        return;
    }
    FUN_00551fe0();
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
        RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
        g_unk009e5918[g_unk00a0a250]->particle_chunk = debkeydata[*handle].particle_chunks[i];
        if (effect->particle_type == 7) {
            g_unk009e5918[g_unk00a0a250]->active = 9;
        } else {
            g_unk009e5918[g_unk00a0a250]->active = 2;
        }
        g_unk009e5918[g_unk00a0a250]->owner = NULL;
        if (effect->time_group == 4) {
            g_unk009e5918[g_unk00a0a250]->expiry_time = panelglobaltime;
            panel_time = 1;
        } else {
            g_unk009e5918[g_unk00a0a250]->expiry_time = globaltime;
            panel_time = 0;
        }
        control = g_unk009e5918[g_unk00a0a250];
        AddChunkControlToStack(control, &g_unk009f2320[panel_time]);
        ++g_unk00a0a250;
    }
    g_unk00a236e4 = 0;
    for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
        if (g_unk00a23584[i].particle_chunk == debkeydata[*handle].particle_chunks[0]) {
            if (debkeydata[*handle].visible != 0) {
                RemoveChunkFromRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[effect->time_group]);
            }
            g_unk00a23584[i].particle_chunk = NULL;
            g_unk00a23584[i].effect = NULL;
        }
    }
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
        debkeydata[*handle].particle_chunks[i] = NULL;
    }
    debkeydata[*handle].particle_count = 0;
    debkeydata[*handle].allocated_chunk_count = 0;
    debkeydata[*handle].previous_particle_count = 0;
    debkeydata[*handle].previous_allocated_chunk_count = 0;
    debkeydata[*handle].controlled_chunk_count = 0;
    debkeydata[*handle].particle_cursor = 0;
}

void DebFreeOrphansInstantly(DEBRIS_INFO *effect) {
    i32 i;
    i32 panel_time;
    DEBRIS_CHUNK_CONTROL *control;
    FUN_00551fe0();
    for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
        if (g_unk00a23584[i].key == NULL && g_unk00a23584[i].effect == effect) {
            RemoveAnyChunkControls(g_unk00a23584[i].particle_chunk);
            g_unk009e5918[g_unk00a0a250]->particle_chunk = g_unk00a23584[i].particle_chunk;
            if (effect->particle_type == 7) {
                g_unk009e5918[g_unk00a0a250]->active = 9;
            } else {
                g_unk009e5918[g_unk00a0a250]->active = 2;
            }
            g_unk009e5918[g_unk00a0a250]->owner = NULL;
            if (effect->time_group == 4) {
                g_unk009e5918[g_unk00a0a250]->expiry_time = panelglobaltime;
                panel_time = 1;
            } else {
                g_unk009e5918[g_unk00a0a250]->expiry_time = globaltime;
                panel_time = 0;
            }
            control = g_unk009e5918[g_unk00a0a250];
            AddChunkControlToStack(control, &g_unk009f2320[panel_time]);
            ++g_unk00a0a250;
            RemoveChunkFromRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[effect->time_group]);
            g_unk00a23584[i].particle_chunk = NULL;
            g_unk00a23584[i].effect = NULL;
        }
    }
    g_unk00a236e4 = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebFreeAllChunksInstantly(void) {
    i32 i;
    for (i = 0; i < maxdebkeys; ++i) {
        i32 handle;
        if (debkeydata[i].effect_index == 0) {
            continue;
        }
        handle = i;
        DebFreeChunksInstantly(&handle);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z) {
    if (handle != -1) {
        debkeydata[handle].position.x = x;
        debkeydata[handle].position.y = y;
        debkeydata[handle].position.z = z;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z) {
    if (handle != -1) {
        debkeydata[handle].emitter_momentum.x = x;
        debkeydata[handle].emitter_momentum.y = y;
        debkeydata[handle].emitter_momentum.z = z;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z) {
    if (handle != -1) {
        debkeydata[handle].momentum.x = x;
        debkeydata[handle].momentum.y = y;
        debkeydata[handle].momentum.z = z;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisPosOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].effect_orientation = *source;
        debkeydata[handle].position.x = source->m30;
        debkeydata[handle].position.y = source->m31;
        debkeydata[handle].position.z = source->m32;
        debkeydata[handle].effect_orientation.m30 = 0.0f;
        debkeydata[handle].effect_orientation.m31 = 0.0f;
        debkeydata[handle].effect_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].effect_orientation = *source;
        debkeydata[handle].effect_orientation.m30 = 0.0f;
        debkeydata[handle].effect_orientation.m31 = 0.0f;
        debkeydata[handle].effect_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source) {
    if (handle != -1) {
        debkeydata[handle].emitter_orientation = *source;
        debkeydata[handle].emitter_orientation.m30 = 0.0f;
        debkeydata[handle].emitter_orientation.m31 = 0.0f;
        debkeydata[handle].emitter_orientation.m32 = 0.0f;
        debkeydata[handle].orientation_dirty = 0.0f;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisReflectionOrientation(i32 handle, i16 x, i16 y, f32 plane, f32 scale) {
    if (handle != -1) {
        debkeydata[handle].reflection_x = x;
        debkeydata[handle].reflection_y = y;
        debkeydata[handle].collision_plane = plane;
        debkeydata[handle].reflection_scale = scale;
    }
}

#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */

#define DEBRIS_DRAW_PANEL 4 /* timed by panelglobaltime */

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
i32 DebrisGetParticleCount(i32 handle) {
    if (handle == -1) {
        return 0;
    }
    return debkeydata[handle].allocated_chunk_count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStartOffsetEx(DEBRISKEY *key, f32 offset) {
    i32 frame_count = (i32)(60.0 * offset);
    DEBRIS_INFO *effect;
    f32 now;
    f32 start;
    f32 interval;
    if (key == NULL) {
        return;
    }
    effect = debtab[key->effect_index];
    now = effect->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime : globaltime;

    if (effect->emission_period_random == 0.0f && effect->emission_pause_random == 0.0f) {
        interval = effect->emission_period + effect->emission_pause;
        start = (f32)((i32)(now / interval)) * interval;
        if (effect->generator_type == DEBRIS_GENERATOR_RADIAL_ROTOR && effect->emission_pause == 0.0f) {
            key->emitter_rotation_x = (i16)((i32)(effect->rotor_speed_x * (f32)frame_count));
            key->emitter_rotation_y = (i16)((i32)(effect->rotor_speed_y * (f32)frame_count));
            key->emission_time = start + interval;
        } else {
            key->emission_time = start + offset + interval;
        }
        while (now < key->emission_time) {
            key->emission_time -= interval;
        }
    } else {
        key->emission_time = now;
    }
    key->emission_end_time =
        NuRandFloatSeeded(&debrisseed) * effect->emission_period_random + (effect->emission_period + key->emission_time);
    key->previous_emission_time = -10.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisStartOffset(i32 handle, f32 offset) {
    DebrisStartOffsetEx(debkeydata + handle, offset);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetTrigger(i32 handle, i32 first, i32 second, f32 third) {
    if (handle != -1) {
        debkeydata[handle].trigger_first = first;
        debkeydata[handle].trigger_second = second;
        debkeydata[handle].switch_variable = third;
    }
}
extern struct debris_key_s *debris_keystack;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetGroupID(i32 handle, i16 group) {
    if (handle != -1) {
        debkeydata[handle].render_group = group;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetPriority(i32 handle, i16 priority, u8 automatic) {
    if (handle != -1) {
        debkeydata[handle].timed_flags = automatic;
        if (automatic == 0) {
            debkeydata[handle].render_priority = priority;
        }
    }
}

#define DEBRIS_PARTICLE_GLASS 7

#define DEBRIS_PARTICLE_SUBTRACTIVE 3

#define DEBRIS_PARTICLE_MODULATIVE 2

#define DEBRIS_PARTICLE_ADDITIVE 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
u16 DebrisQueryPriority(i32 effect_index) {
    if (effect_index >= 0 && effect_index < debinf_count && debtab[effect_index] != NULL) {
        switch (debtab[effect_index]->particle_type) {
            case DEBRIS_PARTICLE_ADDITIVE:
                return 20000;
            case DEBRIS_PARTICLE_MODULATIVE:
                return 40000;
            case DEBRIS_PARTICLE_SUBTRACTIVE:
                return 30000;
            case DEBRIS_PARTICLE_GLASS:
                return 10000;
        }
    }
    return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetDrawFlag(i32 handle, i8 draw_flag) {
    if (handle != -1) {
        debkeydata[handle].draw_enabled = draw_flag;
    }
}
struct NUGSCN_s;

extern "C" i16 NuPortalWhichRoom(NUGSCN_s *scene, NUVEC *pos);

void DebrisSetRoomID(i32 handle, NUGSCN_s *scene) {
    if (scene != NULL) {
        debkeydata[handle].portal_room = NuPortalWhichRoom(scene, &debkeydata[handle].position);
        debkeydata[handle].gscene = debkeydata[handle].portal_room != -1 ? scene : NULL;
    } else {
        debkeydata[handle].portal_room = -1;
        debkeydata[handle].gscene = NULL;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisSetDetailLevels(i32 handle, i32 detail_levels) {
    debkeydata[handle].orientation_flags = (u8)detail_levels;
}

// from saga-pc gameapi/gameliball.cpp
void AddDebrisEffectToStack(DEBRISKEY *key) {
    if (debris_keystack != NULL) {
        debris_keystack->next = key;
    }
    key->previous = debris_keystack;
    debris_keystack = key;
}

void RemoveDebrisEffectFromStack(DEBRISKEY *key) {
    if (key->next == NULL) {
        debris_keystack = key->previous;
        if (debris_keystack != NULL) {
            debris_keystack->next = NULL;
        }
    } else {
        key->next->previous = key->previous;
        if (key->previous != NULL) {
            key->previous->next = key->next;
        }
    }
    key->next = NULL;
    key->previous = NULL;
}

extern f32 debris_render_panel_time;

void DebrisTimeSlip(i32);

// from saga-pc gameapi/gameliball.cpp
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time, DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite) {
    if (time >= key->sphere_next_time) {
        if (key->sphere_skip_count > 0) {
            --key->sphere_skip_count;
            return;
        }
        key->process_spheres[key->sphere_index].time = time;
        key->process_spheres[key->sphere_index].position.x = key->position.x + particle->position.x;
        key->process_spheres[key->sphere_index].position.y = key->position.y + particle->position.y;
        key->process_spheres[key->sphere_index].position.z = key->position.z + particle->position.z;
        key->process_spheres[key->sphere_index].momentum = particle->momentum;
        if (++key->sphere_index >= effect->process_spheres) {
            key->sphere_index = 0;
        }
        if (finite != 0) {
            key->sphere_skip_count = key->sphere_index;
        }
        key->sphere_next_time = time + effect->particle_lifetime / (f32)effect->process_spheres;
    }
}

static __inline f32 DebrisFabs(f32 value) {
    u32 bits = *(u32 *)&value & 0x7fffffff;
    return *(f32 *)&bits;
}

#define DebrisMtxCopyPrivate(d, s) NuMtxCopyInline((f32 *)(d), (f32 *)(s))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" void NuMtxTranslate(numtx_s *m, nuvec_s *v);

extern "C" void NuVecMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
extern i32 g_unk00a23740;

extern "C" void DebrisSetRenderGroup(i32 v) {
    g_unk00a23740 = v;
}

// from saga-pc gameapi/gameliball.cpp
void DebrisDrawCalculateClipBoxes(DEBRIS_INFO *effect, DEBRISKEY *key) {
    NUMTX matrix;
    f32 padding;
    f32 radius;
    NUVEC extent;
    NUVEC minimum;
    DebrisMtxCopyPrivate(&matrix, &key->effect_orientation);
    NuMtxTranslate(&matrix, &key->position);
    extent.x = (DebrisFabs(effect->emitter_velocity.x) * (effect->emission_period_random + effect->emission_period) +
                effect->momentum_random_x * effect->particle_lifetime) +
               effect->emitter_random_extent.x;
    extent.y = (DebrisFabs(effect->emitter_velocity.y) * (effect->emission_period_random + effect->emission_period) +
                (DebrisFabs(effect->momentum_base) + effect->rotor_speed_x) * effect->particle_lifetime) +
               effect->emitter_random_extent.y;
    extent.z = (DebrisFabs(effect->emitter_velocity.z) * (effect->emission_period_random + effect->emission_period) +
                effect->rotor_speed_y * effect->particle_lifetime) +
               effect->emitter_random_extent.z;
    NuVecMtxRotate(&extent, &extent, &key->emitter_orientation);
    if (extent.x < 0.0f) {
        extent.x = -extent.x;
    }
    if (extent.y < 0.0f) {
        extent.y = -extent.y;
    }
    if (extent.z < 0.0f) {
        extent.z = -extent.z;
    }
    padding = 0.0001f * effect->max_size;
    /* Rounds after each padding pass. */
    extent.x += padding;
    extent.y += padding;
    extent.z += padding;
    extent.x = (f32)(extent.x + (f64)0.2f);
    extent.y = (f32)(extent.y + (f64)0.2f);
    extent.z = (f32)(extent.z + (f64)0.2f);
    minimum.x = -extent.x;
    minimum.y = -extent.y;
    minimum.z = -extent.z;
    if (effect->gravity > 0.0f) {
        extent.y += (effect->gravity * effect->particle_lifetime) * effect->particle_lifetime;
    } else if (effect->gravity < 0.0f) {
        minimum.y += (effect->gravity * effect->particle_lifetime) * effect->particle_lifetime;
    }
    radius = MAX(MAX(extent.x, extent.z), MAX(extent.y, -minimum.y));
    key->clip_radius = radius;
    key->clip_min = minimum;
    key->clip_max = extent;
    DebrisMtxCopyPrivate(&key->clip_matrix, &matrix);
}

DEBRISKEY *FUN_00554bb0(i32 id) {
    for (DEBRISKEY *key = debris_keystack; key != NULL; key = key->previous) {
        if (key->trigger_second != -1 && key->trigger_second == id) {
            return key;
        }
    }
    return NULL;
}

void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count);

// from lb1 gameapi/debrisall_unk.c
void DebrisProcessControlChunks(i32 panel_time) {
    f32 now = panel_time == 1 ? panelglobaltime : globaltime;
    DEBRIS_CHUNK_CONTROL **stack = &g_unk009f2320[panel_time];
    DEBRIS_CHUNK_CONTROL *control = *stack;
    i32 i;
    FUN_00551fe0();

    while (control != NULL && control->expiry_time <= now) {
        *stack = control->next;
        control->next = NULL;

        if (control->active == 5) {
            DEBRIS_INFO *effect = debtab[control->effect_index];
            i32 requeued = 0;
            {
                DEBRISPARTICLE *particle = &control->particle_chunk->particles[control->particle_index];
                f32 *gravity;
                f32 old_momentum;
                f32 new_momentum;
                f32 old_term;
                f32 new_term;
                f32 first;
                f32 second;
                f32 interval;
                old_term = particle->momentum.y * control->collision_time;
                gravity = &effect->gravity;
                old_momentum = particle->momentum.y + control->collision_time * *gravity * 2.0f;
                new_momentum = -control->restitution * old_momentum;
                particle->momentum.y = new_momentum - control->collision_time * *gravity * 2.0f;
                new_term = particle->momentum.y * control->collision_time;
                particle->position.y -= new_term - old_term;
                if (SolveQuadratic(*gravity, particle->momentum.y, particle->position.y - control->collision_plane, &first, &second) != 0) {
                    if (MAX(first, second) < effect->particle_lifetime) {
                        interval = MAX(first, second) - control->collision_time;
                        control->collision_time = MAX(first, second);
                        if (!(interval <= 0.02f)) {
                            control->expiry_time += interval;
                            AddChunkControlToStack(control, stack);
                            requeued = 1;
                        }
                    }
                }
            }
            if (requeued == 0) {
                g_unk009e5918[--g_unk00a0a250] = control;
                control->particle_chunk = NULL;
            }
        } else if (control->active == 6) {
            NUVEC normal = {1.0f, 0.0f, 0.0f};
            DEBRISPARTICLE *particle = &control->particle_chunk->particles[control->particle_index];
            f32 dot_product;
            f32 old_x;
            f32 old_z;
            f32 new_x;
            f32 new_z;
            NuVecRotateY(&normal, &normal, control->rotation_y);
            dot_product = normal.x * particle->momentum.x + normal.z * particle->momentum.z;
            dot_product = -(dot_product * (control->restitution + 1.0));
            old_x = particle->momentum.x * control->collision_time;
            old_z = particle->momentum.z * control->collision_time;
            particle->momentum.x = dot_product * normal.x + particle->momentum.x;
            particle->momentum.z = dot_product * normal.z + particle->momentum.z;
            new_x = particle->momentum.x * control->collision_time;
            new_z = particle->momentum.z * control->collision_time;
            particle->position.x -= new_x - old_x;
            particle->position.z -= new_z - old_z;
            g_unk009e5918[--g_unk00a0a250] = control;
            control->particle_chunk = NULL;
        } else if (control->active == 3) {
            --freedebchkptr;
            freedebchunks[freedebchkptr] = control->particle_chunk;
            for (i = 0; i < 32; ++i) {
                control->particle_chunk->particles[i].start_time = 10000000000.0f;
                control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
            }
            g_unk009e5918[--g_unk00a0a250] = control;
            control->particle_chunk = NULL;
        } else if (control->active == 8) {
            --g_unk00a0a434;
            freedebchunksglass[g_unk00a0a434] = control->particle_chunk;
            for (i = 0; i < 12; ++i) {
                control->particle_chunk->particles[i].start_time = 10000000000.0f;
                control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
            }
            g_unk009e5918[--g_unk00a0a250] = control;
            control->particle_chunk = NULL;
        } else if (control->active == 2) {
            LinkDmaParticalSets(&control->particle_chunk, 1);
            control->active = 3;
            control->expiry_time += 0.1f;
            AddChunkControlToStack(control, stack);
        } else if (control->active == 9) {
            LinkDmaParticalSets(&control->particle_chunk, 1);
            control->active = 8;
            control->expiry_time += 0.1f;
            AddChunkControlToStack(control, stack);
        } else if (control->active == 0 || control->active == 7) {
            for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
                if (g_unk00a23584[i].particle_chunk == control->particle_chunk) {
                    RemoveChunkFromRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[g_unk00a23584[i].effect->time_group]);
                    g_unk00a23584[i].particle_chunk = NULL;
                    g_unk00a23584[i].effect = NULL;
                    g_unk00a23584[i].key = NULL;
                    break;
                }
            }
            control->expiry_time += 0.1f;
            if (control->active == 0) {
                control->active = 2;
            } else if (control->active == 7) {
                control->active = 9;
            }
            AddChunkControlToStack(control, stack);
        } else if (control->active == 1) {
            DEBRIS_INFO *effect = debtab[control->owner->effect_index];
            i32 chunk_index = 0;
            for (i = 0; i < control->owner->allocated_chunk_count; ++i) {
                if (control->owner->particle_chunks[i] == control->particle_chunk) {
                    chunk_index = i;
                    break;
                }
            }
            for (i = chunk_index; i < control->owner->allocated_chunk_count - 1; ++i) {
                control->owner->particle_chunks[i] = control->owner->particle_chunks[i + 1];
            }
            control->owner->particle_chunks[control->owner->allocated_chunk_count - 1] = NULL;
            --control->owner->allocated_chunk_count;
            --control->owner->previous_allocated_chunk_count;
            --control->owner->controlled_chunk_count;

            if (control->owner->allocated_chunk_count > 0) {
                if (effect->particle_type == 7) {
                    control->owner->particle_count -= 12;
                    control->owner->previous_particle_count -= 12;
                    if (control->owner->particle_cursor > (chunk_index + 1) * 12) {
                        control->owner->particle_cursor -= 12;
                    }
                } else {
                    control->owner->particle_count -= 32;
                    control->owner->previous_particle_count -= 32;
                    if (control->owner->particle_cursor > (chunk_index + 1) * 32) {
                        control->owner->particle_cursor -= 32;
                    }
                }
            } else {
                control->owner->particle_count = 0;
                control->owner->previous_particle_count = 0;
            }
            if (control->owner->allocated_chunk_count > 0) {
                LinkDmaParticalSets(control->owner->particle_chunks, control->owner->allocated_chunk_count);
            } else {
                for (i = 0; i < 8; ++i) {
                    if (effect->particle_keys[i] != -1 && &debkeydata[effect->particle_keys[i]] == control->owner) {
                        control->owner->effect_index = 0;
                        control->owner->allocation_index = -1;
                        --freedebkeyptr;
                        freedebkeys[freedebkeyptr] = effect->particle_keys[i];
                        effect->particle_keys[i] = -1;
                    }
                }
                control->owner->particle_chunks[0] = NULL;
            }

            if (chunk_index == 0) {
                for (i = 0; i < g_unk00931fe4 + g_unk00931fe8; ++i) {
                    if (g_unk00a23584[i].particle_chunk == control->particle_chunk) {
                        g_unk00a23584[i].particle_chunk = control->owner->particle_chunks[0];
                        if (control->owner->allocated_chunk_count == 0) {
                            RemoveChunkFromRenderStack(&g_unk00a23584[i], &ParticleChunkRenderStack[effect->time_group]);
                            g_unk00a23584[i].effect = NULL;
                            g_unk00a23584[i].key = NULL;
                        }
                        break;
                    }
                }
            }

            control->expiry_time += 0.1f;
            control->active = effect->particle_type == 7 ? 9 : 2;
            AddChunkControlToStack(control, stack);
        }
        control = *stack;
    }
    g_unk00a236e4 = 0;
}

void FUN_0055bb40();
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
extern i32 freechunkcontrolsptr;
extern i32 freedebchkptrg;
void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count);
extern i32 debrischunks;
extern i32 debrischunksglass;
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
void RemoveParticleChunkFromRenderStack(struct debris_render_chunk_s *chunk);
extern i32 g_unk00a28c74;

extern f32 debris_time_increment;

void SetDebrisF32(f32 v) {
    debris_time_increment = v;
}

struct debris_part_header_s {
    char pad0[0x14];
    f32 last_render_time; // 0x14
};

struct debris_glass_chunk_slip_s {
    char pad0[0x20];
    DEBRISPARTICLE particles[12];
};

union debris_chunk_pointer_slip_u {
    struct debris_particle_chunk_s *normal;
    struct debris_glass_chunk_slip_s *glass;
};

struct debris_key_slip_s {
    char pad0[0x100];
    union debris_chunk_pointer_slip_u particle_chunks[32]; // 0x100
    i16 allocated_chunk_count;                             // 0x180
    i16 effect_index;                                      // 0x182
    char pad184[0x1dc - 0x184];
    f32 previous_emission_time; // 0x1dc
    f32 emission_time;          // 0x1e0
    f32 emission_end_time;      // 0x1e4
    char pad1e8[0x320 - 0x1e8];
    f32 last_update_time; // 0x320
    f32 emission_epoch;   // 0x324
    char pad328[0x330 - 0x328];
};

// from saga-pc gameapi/gameliball.cpp
void DebrisTimeSlip(i32 group) {
#define SLIP_KEYS ((struct debris_key_slip_s *)debkeydata)
    DEBRIS_CHUNK_CONTROL *control;
    i32 i;
    i32 chunk_index;
    i32 particle_index;
    i32 glass;
    if (group == 0) {
        globaltime = debris_render_global_time;
        for (control = g_unk009f2320[0]; control != NULL; control = control->next) {
            control->expiry_time -= 800.0;
        }
    } else if (group == 1) {
        panelglobaltime = debris_render_panel_time;
        for (control = g_unk009f2320[1]; control != NULL; control = control->next) {
            control->expiry_time -= 800.0;
        }
    }
    for (i = 0; i < maxdebkeys; ++i) {
        if ((debtab[SLIP_KEYS[i].effect_index]->time_group == 4 && group == 1) ||
            (debtab[SLIP_KEYS[i].effect_index]->time_group != 4 && group == 0)) {
            if (debtab[SLIP_KEYS[i].effect_index]->particle_type == 7) {
                glass = 1;
            } else {
                glass = 0;
            }
            SLIP_KEYS[i].last_update_time -= 800.0;
            SLIP_KEYS[i].emission_epoch -= 800.0;
            SLIP_KEYS[i].emission_time -= 800.0;
            SLIP_KEYS[i].previous_emission_time -= 800.0;
            SLIP_KEYS[i].emission_end_time -= 800.0;
            for (chunk_index = 0; chunk_index < 32; ++chunk_index) {
                if (SLIP_KEYS[i].particle_chunks[chunk_index].normal != NULL) {
                    if (glass) {
                        for (particle_index = 0; particle_index < 12; ++particle_index) {
                            SLIP_KEYS[i].particle_chunks[chunk_index].glass->particles[particle_index].start_time -= 800.0;
                        }
                    } else {
                        for (particle_index = 0; particle_index < 32; ++particle_index) {
                            SLIP_KEYS[i].particle_chunks[chunk_index].normal->particles[particle_index].start_time -= 800.0;
                        }
                    }
                }
            }
        }
    }
    for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] != NULL && ((debtab[i]->time_group == 4 && group == 1) || (debtab[i]->time_group != 4 && group == 0))) {
            debtab[i]->last_render_time -= 800.0;
            if (debtab[i]->native_data != NULL) {
                debtab[i]->native_data->last_render_time -= 800.0;
            }
        }
    }
#undef SLIP_KEYS
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisProcessTimeSlip(void) {
    if (debris_render_global_time < globaltime - 1.0) {
        DebrisTimeSlip(0);
    } else if (globaltime > 900.0) {
        debris_render_global_time -= 800.0;
    }
    if (debris_render_panel_time < panelglobaltime - 1.0) {
        DebrisTimeSlip(1);
    } else if (panelglobaltime > 900.0) {
        debris_render_panel_time -= 800.0;
    }
}

extern i32 globalframes;

// from saga-pc gameapi/gameliball.cpp
void DebrisFreeOldestDmaDebTypeTable(void) {
    i32 i;
    i32 oldest = 0;
    f32 oldest_age = 0.0f;
    f32 age;
    for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
            age = (debtab[i]->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime : globaltime) - debtab[i]->last_render_time;
            if (age > oldest_age) {
                oldest_age = age;
                oldest = i;
            }
        }
    }
    if (oldest != 0) {
        DmaDebTypes[--freeDmaDebType] = debtab[oldest]->native_data;
        debtab[oldest]->native_data = NULL;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
void DebrisResetGlobalTime(void) {
    globalframes = 0;
    panelglobaltime = 0.0f;
    debris_render_panel_time = 0.0f;
    globaltime = 0.0f;
    debris_render_global_time = 0.0f;
}

#define DEBRIS_GENERATOR_NORMAL 0
#define DEBRIS_GENERATOR_SPHEROID 8
#define DEBRIS_GENERATOR_BOUNCE_Y 9
#define DEBRIS_GENERATOR_BOUNCE_XZ 10
#define DEBRIS_GENERATOR_RADIAL 6
#define DEBRIS_GENERATOR_IMPROVED_RADIAL 11
#define DEBRIS_GENERATOR_STAR_RADIAL 12

// from saga-pc gameapi/gameliball.cpp
void DebrisReScale(i32 effect_index, f32 scale) {
    DEBRIS_INFO *effect;
    i32 i;
    u8 generator;
    if (effect_index < 0 || effect_index >= debinf_count) {
        return;
    }
    effect = debtab[effect_index];
    if (effect == NULL) {
        return;
    }
    for (i = 0; i < 8; ++i) {
        effect->width_keys[i].value *= scale;
        effect->height_keys[i].value *= scale;
    }
    effect->min_size *= scale;
    effect->max_size *= scale;
    effect->momentum_base *= scale;
    effect->gravity *= scale;
    generator = (u8)effect->generator_type;
    if (generator == DEBRIS_GENERATOR_NORMAL || generator == DEBRIS_GENERATOR_SPHEROID || generator == DEBRIS_GENERATOR_BOUNCE_Y ||
        generator == DEBRIS_GENERATOR_BOUNCE_XZ) {
        effect->emitter_random_extent.x *= scale;
        effect->emitter_random_extent.y *= scale;
        effect->emitter_random_extent.z *= scale;
        effect->momentum_random_x *= scale;
        effect->rotor_speed_x *= scale;
        effect->rotor_speed_y *= scale;
    } else if (generator == DEBRIS_GENERATOR_RADIAL || generator == DEBRIS_GENERATOR_RADIAL_ROTOR ||
               generator == DEBRIS_GENERATOR_IMPROVED_RADIAL || generator == DEBRIS_GENERATOR_STAR_RADIAL) {
        effect->emitter_random_extent.x *= scale;
        effect->momentum_random_x *= scale;
    }
    effect->jib_x_amplitude *= scale;
    effect->jib_y_amplitude *= scale;
    FUN_006c5280(effect);
}

struct DebColView {
    char pad0[0xc4];
    u8 col[8][8];
};

void DebrisReColour(i32 index, i32 r, i32 g, i32 b) {
    if (index >= 0 && index < debinf_count) {
        DebColView *e = (DebColView *)debtab[index];
        if (e != NULL) {
            f32 fr = (f32)r / 255.0;
            f32 fg = (f32)g / 255.0;
            f32 fb = (f32)b / 255.0;
            for (i32 i = 0; i < 8; i++) {
                e->col[i][0] = (u8)(e->col[i][0] * fr);
                e->col[i][1] = (u8)(e->col[i][1] * fg);
                e->col[i][2] = (u8)(e->col[i][2] * fb);
            }
            FUN_006c5280((DEBRIS_INFO *)e);
        }
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
DEBRIS_INFO *DebrisGetInfo(i32 index) {
    if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
        return debtab[index];
    }
    return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
f32 DebrisGetCycleTime(i32 index) {
    if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
        DEBRIS_INFO *info = debtab[index];
        return info->emission_period_random + info->emission_period + info->emission_pause + info->emission_pause_random;
    }
    return 0.0f;
}

extern i32 edpp_page_used[];

i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore) {
    i32 i;

    if (name == NULL) {
        return -1;
    }

    if ((u8)page <= 7 && edpp_page_used[page] != 0) {
        for (i = 1; i < debinf_count; ++i) {
            if (i != ignore && debtab[i] != NULL && (i8)debtab[i]->page == page && NuStrICmp(debtab[i]->name, name) == 0) {
                return i;
            }
        }
    }

    for (i = 1; i < debinf_count; ++i) {
        if (i != ignore && debtab[i] != NULL &&
            (((i8)debtab[i]->page == 0 && edpp_page_used[0] != 0) || ((i8)debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
            NuStrICmp(debtab[i]->name, name) == 0) {
            return i;
        }
    }

    for (i = 1; i < debinf_count; ++i) {
        if (i != ignore && debtab[i] != NULL && edpp_page_used[(i8)debtab[i]->page] != 0 && NuStrICmp(debtab[i]->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

struct DebCollEntry {
    i32 key_index;
    i32 flags;
};

struct DebScale {
    i32 base_effect_index;   // 0x0
    i32 scaled_effect_index; // 0x4
    f32 scale;               // 0x8
};

struct DdMaterial;
extern i32 DebrisArenaInitialized;
extern DEBRIS_INFO *effecttypes;
extern DebCollEntry *spherecolldata;
extern DebCollEntry *toruscolldata;
extern i32 numspherecolldata;
extern i32 numtoruscolldata;
extern DebScale *debscale;
extern i32 EDPP_SCALE_TYPES;
extern i32 edpp_types_used;
extern DEBRIS_INFO DebrisNullEffect;
extern DdMaterial *DebMat[20];
extern i32 debris_suspended;
extern __declspec(align(16)) NUMTX xzfacingmtx;
void NuRegisterEndFrameCallBackFn(void (*callback)(void));
struct numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);

#define DEBRIS_MTL ((CopyMtl **)DebMat)

// from lb1 gameapi/debrisall_unk.c
void DebrisSetup2(VARIPTR *buffer, VARIPTR buffer_end, VARIPTR *trash_buffer, VARIPTR trash_end, char *texture_name, i32 chunk_count,
                  i32 glass_chunk_count, i32 key_count, i32 effect_count) {
    i32 i;
    i32 texture_id;
    if (debris_trash_space == 0) {
        g_unk00931fe4 = chunk_count;
        g_unk00931fe8 = glass_chunk_count;
    }
    debris_setup_called = 1;
    maxdebkeys = key_count;
    debinf_count = effect_count;
    DebrisArenaInitialized = 1;
    NuRegisterEndFrameCallBackFn(DebrisProcessTimeSlip);
    buffer->addr = (buffer->addr + 15) & ~15;
    debris_chunk_controls = (DEBRIS_CHUNK_CONTROL *)buffer->addr;
    buffer->addr += (g_unk00931fe4 + g_unk00931fe8) * 2 * sizeof(DEBRIS_CHUNK_CONTROL);
    g_unk009e5918 = (DEBRIS_CHUNK_CONTROL **)buffer->addr;
    buffer->addr += (g_unk00931fe4 + g_unk00931fe8) * 2 * sizeof(DEBRIS_CHUNK_CONTROL *);
    freedebchunks = (struct debris_particle_chunk_s **)buffer->addr;
    buffer->addr += g_unk00931fe4 * sizeof(struct debris_particle_chunk_s *);
    freedebchunksglass = (struct debris_particle_chunk_s **)buffer->addr;
    buffer->addr += g_unk00931fe8 * sizeof(struct debris_particle_chunk_s *);
    g_unk00a23584 = (DEBRIS_RENDER_CHUNK *)buffer->addr;
    buffer->addr += (g_unk00931fe4 + g_unk00931fe8) * sizeof(DEBRIS_RENDER_CHUNK);
    buffer->addr = (buffer->addr + 15) & ~15;
    debkeydata = (DEBRISKEY *)buffer->addr;
    buffer->addr += maxdebkeys * sizeof(DEBRISKEY);
    freedebkeys = (i16 *)buffer->addr;
    buffer->addr += maxdebkeys * sizeof(i16);
    effecttypes = (DEBRIS_INFO *)buffer->addr;
    buffer->addr += debinf_count * sizeof(DEBRIS_INFO);
    debtab = (DEBRIS_INFO **)buffer->addr;
    buffer->addr += debinf_count * sizeof(DEBRIS_INFO *);
    DmaDebTypes = (struct debris_part_header_s **)buffer->addr;
    buffer->addr += EDPP_MAX_DMADEBTYPES * sizeof(void *);
    spherecolldata = (DebCollEntry *)buffer->addr;
    buffer->addr += maxdebkeys * sizeof(DebCollEntry);
    toruscolldata = (DebCollEntry *)buffer->addr;
    buffer->addr += maxdebkeys * sizeof(DebCollEntry);
    debscale = (DebScale *)buffer->addr;
    buffer->addr += EDPP_SCALE_TYPES * 12;
    memset(freedebkeys, 0, maxdebkeys * sizeof(i16));
    memset(debkeydata, 0, maxdebkeys * sizeof(DEBRISKEY));
    memset(effecttypes, 0, debinf_count * sizeof(DEBRIS_INFO));
    memset(debtab, 0, debinf_count * sizeof(DEBRIS_INFO *));
    memset(debscale, 0, EDPP_SCALE_TYPES * sizeof(u32));
    for (i = 0; i < maxdebkeys; ++i) {
        spherecolldata[i].key_index = i;
        spherecolldata[i].flags = 3;
        toruscolldata[i].key_index = i;
        toruscolldata[i].flags = 3;
    }
    effecttypes[0] = DebrisNullEffect;
    debtab[0] = effecttypes;
    numspherecolldata = maxdebkeys;
    numtoruscolldata = maxdebkeys;
    edpp_types_used = 1;
    DEBRIS_MTL[0] = FUN_005534a0(texture_name, buffer, buffer_end, 1, 2, 256, 0);
    texture_id = DEBRIS_MTL[0]->tex;
    DEBRIS_MTL[0]->z_mode = 1;
    DEBRIS_MTL[0]->alpha_test = 1;
    NuMtlUpdate((numtl_s *)DEBRIS_MTL[0]);
    DEBRIS_MTL[1] = CreateCopyMat(DEBRIS_MTL[0], 0, 0, 3, 0);
    DEBRIS_MTL[2] = CreateCopyMat(DEBRIS_MTL[0], 1, 1, 1, 1);
    DEBRIS_MTL[3] = CreateCopyMat(DEBRIS_MTL[0], 1, 3, 1, 1);
    DEBRIS_MTL[4] = CreateCopyMat(DEBRIS_MTL[0], 0, 1, 1, 1);
    DEBRIS_MTL[5] = CreateCopyMat(DEBRIS_MTL[0], 0, 2, 1, 1);
    DEBRIS_MTL[6] = CreateCopyMat(DEBRIS_MTL[0], 0, 0, 0, 1);
    DEBRIS_MTL[0]->vertex_format |= 0x100000;
    DEBRIS_MTL[1]->vertex_format |= 0x100000;
    DEBRIS_MTL[2]->vertex_format |= 0x100000;
    DEBRIS_MTL[3]->vertex_format |= 0x100000;
    DEBRIS_MTL[4]->vertex_format |= 0x100000;
    DEBRIS_MTL[5]->vertex_format |= 0x100000;
    DEBRIS_MTL[6]->vertex_format |= 0x100000;
    DEBRIS_MTL[6]->tex = texture_id;
    DEBRIS_MTL[5]->tex = texture_id;
    DEBRIS_MTL[4]->tex = texture_id;
    DEBRIS_MTL[3]->tex = texture_id;
    DEBRIS_MTL[2]->tex = texture_id;
    DEBRIS_MTL[1]->tex = texture_id;
    DEBRIS_MTL[0]->tex = texture_id;
    DEBRIS_MTL[7] = (CopyMtl *)NuMtlCreateEx3D(1, 2);
    DEBRIS_MTL[7]->dx = 1.0f;
    DEBRIS_MTL[7]->dy = 1.0f;
    DEBRIS_MTL[7]->dz = 1.0f;
    DEBRIS_MTL[7]->cull_mode = 2;
    DEBRIS_MTL[7]->z_mode = 1;
    DEBRIS_MTL[7]->filter_mode = 0;
    DEBRIS_MTL[7]->lighting = 2;
    DEBRIS_MTL[7]->vertex_colour = 1;
    DEBRIS_MTL[7]->u_address = 1;
    DEBRIS_MTL[7]->v_address = 1;
    DEBRIS_MTL[7]->opacity = 0.999f;
    DEBRIS_MTL[7]->alpha_mode = 1;
    DEBRIS_MTL[7]->alpha_fail = 1;
    DEBRIS_MTL[7]->tex = 1;
    DEBRIS_MTL[7]->prio = 128;
    DEBRIS_MTL[7]->vertex_format |= 0x100000;
    DEBRIS_MTL[7]->transform_scale = 0.25f;
    DEBRIS_MTL[7]->material_kind = 0x97;
    NuMtlUpdate((numtl_s *)DEBRIS_MTL[7]);
    DEBRIS_MTL[8] = CreateCopyMat(DEBRIS_MTL[0], 0, 6, 0, 1);
    DEBRIS_MTL[10] = CreateCopyMat(DEBRIS_MTL[2], 0, 1, 1, 1);
    DEBRIS_MTL[11] = CreateCopyMat(DEBRIS_MTL[3], 0, 3, 1, 1);
    for (i = 0; debtab[i] != NULL; ++i) {
        if (debtab[i]->frame_divisor == 0) {
            debtab[i]->frame_divisor = 1;
        }
        debtab[i]->animation_rate.rate = (f32)(debtab[i]->texture_frames * 60.0 / debtab[i]->frame_divisor);
        debtab[i]->animation_rate.packed_rate = (debtab[i]->animation_rate.packed_rate & 0xfffff800) +
                                                (((u16)debtab[i]->texture_frames * (debtab[i]->texture_rows - 1)) & 0x3ff);
        debtab[i]->alpha_keys[0].value /= debtab[i]->particle_lifetime;
        debtab[i]->texture_u0 += 524288.0;
        debtab[i]->texture_u1 += 524288.0;
        debtab[i]->texture_v0 += 524288.0;
        debtab[i]->texture_v1 += 524288.0;
    }
    for (i = 0; i < debinf_count; ++i) {
        effecttypes[i].native_data = NULL;
    }
    freeDmaDebType = 0;
    if (debris_suspended == 0) {
        if (trash_buffer != NULL) {
            DebrisTrashableSetup(trash_buffer, &trash_end);
        } else {
            DebrisTrashableSetup(buffer, &buffer_end);
        }
    }
    for (i = 0; i < maxdebkeys; ++i) {
        freedebkeys[i] = (i16)i;
    }
    for (i = 0; i < maxdebkeys; ++i) {
        debkeydata[i].finite = 0;
        debkeydata[i].particle_cursor = 0;
        debkeydata[i].emitter_rotation_x = 0;
        debkeydata[i].emitter_rotation_y = 0;
        debkeydata[i].finite_count = 0;
        debkeydata[i].effect_index = 0;
        debkeydata[i].allocation_index = -1;
    }
    NuMtxSetIdentity(&xzfacingmtx);
    NuMtxRotateX(&xzfacingmtx, -0x4000);
}
