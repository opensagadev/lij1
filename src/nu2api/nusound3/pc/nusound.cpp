// nu2api/nusound3/pc/nusound.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "decomp.h"
#include "gameapi/edtools/edui.h"
#include "nu2api/nu3d/nu3d_includes.h"
#include "nu2api/nucore/nuapi.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/numusic_gen.h"
#include "nu2api/nusound/nusound.h"
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdarg.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
// GLOBAL: LEGOINDY 0x009e2174
static i32 PCSoundLoopVoiceCount = 0;
// GLOBAL: LEGOINDY 0x009e2178
static i32 PCSoundOneShotVoiceCount = 0;
extern "C" {
    /* The sound error report; callers pass a path, an index, an HRESULT or nothing. Its print is compiled out of the shipped build; what is
     * left stores through a pointer to its own local, which emits nothing but keeps every call. */
    // Not paired with a LIJ1 address: the functions here need it.
    void PCSoundFailure(...) {
        i32 length;
        i32 *out = &length;
        *out = 0;
    }

    // GLOBAL: LEGOINDY 0x009e217c
    HANDLE PCSoundMixEvent = 0;
    // GLOBAL: LEGOINDY 0x009e2180
    HANDLE PCSoundSampleWorkerHandle = 0;
    // GLOBAL: LEGOINDY 0x009e2184
    volatile u8 PCSoundSampleWorkerStop = 0;
    // GLOBAL: LEGOINDY 0x009e2188
    NUDATHDR *NuSoundDat = 0;
    // GLOBAL: LEGOINDY 0x009e218c
    PC_SOUND_COMMIT *PCSoundCommitTarget = 0;
    // GLOBAL: LEGOINDY 0x009e2190
    NUMTX *NuSound3Listener = 0;
    // GLOBAL: LEGOINDY 0x009e2198
    i32 NuSound3SfxLoading = 0;
} // GLOBAL: LEGOINDY 0x009e2170
static i32 PCSoundUpdateClock = 0;
extern "C" { // GLOBAL: LEGOINDY 0x009e2108
    CRITICAL_SECTION SoundSampleCriticalSection = {0};
} // GLOBAL: LEGOINDY 0x009e2120
static SFX_FILE_INFO *PCStereoSampleMetadata = 0;
extern "C" { // GLOBAL: LEGOINDY 0x009e2124
    CRITICAL_SECTION SoundVoiceCriticalSection = {0};
} // GLOBAL: LEGOINDY 0x009e213c
static i32 SoundSampleCount = 0;
extern "C" { // GLOBAL: LEGOINDY 0x009e2140
    void *PCSoundMixSource = 0;
    // GLOBAL: LEGOINDY 0x009e2148
    i32 PCSoundMixSampleCount = 0;
    // GLOBAL: LEGOINDY 0x009e214c
    void *PCSoundMixDestination = 0;
    // GLOBAL: LEGOINDY 0x009e2150
    i32 PCStereoChannel0A = 0;
    // GLOBAL: LEGOINDY 0x009e2154
    i32 PCSoundSampleLimit = 0;
} // GLOBAL: LEGOINDY 0x009e2158
SoundQueue *NuSound3StereoStreams[2] = {0};
extern "C" { // GLOBAL: LEGOINDY 0x009e2160
    i32 PCSoundStorageLockReady = 0;
    // GLOBAL: LEGOINDY 0x009e2164
    i32 PCSoundStartedOneShotCount = 0;
    // GLOBAL: LEGOINDY 0x009e2168
    i32 PCSoundStartedLoopCount = 0;
    // GLOBAL: LEGOINDY 0x009e216c
    i32 PCSoundUpdatedLoopCount = 0;
}

struct Unk52ffb0Shut {
    void Shutdown();
    void *dtor(unsigned flags);
};

// FUNCTION: LEGOINDY 0x0052a250
void *Unk52ffb0Shut::dtor(unsigned flags) {
    Shutdown();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: LEGOINDY 0x0052bea0
extern "C" void NuSound3FlushLoops(void) {
}

// FUNCTION: LEGOINDY 0x0052bed0
extern "C" void fun_006987d0(void) {
}

// FUNCTION: LEGOINDY 0x0052bee0
extern "C" void fun_006987e0(void) {
}

// FUNCTION: LEGOINDY 0x0052bf00
extern "C" void fun_00698800(void) {
}

// FUNCTION: LEGOINDY 0x0052bf10
extern "C" void fun_00698810(void) {
}

// FUNCTION: LEGOINDY 0x0052bf20
extern "C" void NuSound3SetDPL(i32 mode, i32 unused) {
}

// FUNCTION: LEGOINDY 0x0052bf50
extern "C" void fun_00698850(void) {
}

// FUNCTION: LEGOINDY 0x0052bf60
extern "C" void fun_00698860(void) {
}

// FUNCTION: LEGOINDY 0x0052bf70
extern "C" void fun_00698870(void) {
}

// FUNCTION: LEGOINDY 0x0052bf80
extern "C" void fun_00698880(void) {
}

// FUNCTION: LEGOINDY 0x0052bf90
extern "C" void fun_00698890(void) {
}

// FUNCTION: LEGOINDY 0x0052bfa0
extern "C" void fun_006988a0(void) {
}

// FUNCTION: LEGOINDY 0x0052bfb0
extern "C" void fun_006988b0(void) {
}

// FUNCTION: LEGOINDY 0x0052bff0
extern "C" void fun_006988f0(void) {
}

extern "C" { // GLOBAL: LEGOINDY 0x00922c04
    static i32 PCSoundVolumeMultiplier = 0x4000;
}

extern "C" { // GLOBAL: LEGOINDY 0x00876e04
    extern const GUID SoundVoice3DBufferIID = {
        0x279afa86,
        0x4981,
        0x11ce,
        {0xa5, 0x21, 0x00, 0x20, 0xaf, 0x0b, 0xe5, 0x60},
    };
} // GLOBAL: LEGOINDY 0x009e2154
extern "C" i32 PCSoundSampleLimit;
// GLOBAL: LEGOINDY 0x00922bc4
extern "C" char *PCSampleFilenameExtension;
extern "C" {} // GLOBAL: LEGOINDY 0x009d2108
extern "C" f32 NuSound3VolumeTable[0x4000];
// GLOBAL: LEGOINDY 0x00922bec
extern "C" i32 NuSound3VolumeOffset;

extern "C" { // GLOBAL: LEGOINDY 0x009d2104
    i32 NuSound3Initialized = 0;
}

// FUNCTION: LEGOINDY 0x0052a160
extern "C" void NuSound3ResumeAfterFocus(void) {
    if (NuSound3Initialized != 0) {
        NuSound3StereoStreams[0]->CancelPause();
        NuSound3StereoStreams[1]->CancelPause();
    }
}

extern "C" { // GLOBAL: LEGOINDY 0x009d2108
    f32 NuSound3VolumeTable[0x4000] = {0};

    // FUNCTION: LEGOINDY 0x0052a180
    f32 PCSoundVolumeLookup(i32 index) {
        /* Checks only the upper bound; keeps its negative-index behavior. */
        if (index > 0x3fff) {
            index = 0;
        }

        return NuSound3VolumeTable[index];
    }

    // GLOBAL: LEGOINDY 0x00922bf0
    i32 SoundVoiceVolumeOffset = -300;

    // FUNCTION: LEGOINDY 0x0052a1a0
    HRESULT PCSoundSetRawVolume(IDirectSoundBuffer *buffer, i32 volume) {
        volume += SoundVoiceVolumeOffset;
        volume = volume > 0 ? 0 : volume;
        if (volume < -10000) {
            volume = -10000;
        }

        return buffer->SetVolume(volume);
    }

    // FUNCTION: LEGOINDY 0x0052a1d0
    HRESULT PCSoundSetLinearVolume(IDirectSoundBuffer *buffer, f32 volume) {
        i32 raw_volume = (i32)volume + SoundVoiceVolumeOffset;

        raw_volume = raw_volume > 0 ? 0 : raw_volume;
        if (raw_volume < -10000) {
            raw_volume = -10000;
        }

        return buffer->SetVolume(raw_volume);
    }
}

// FUNCTION: LEGOINDY 0x0052a210
void SoundVoiceManagerPC::SetOptionD14(u8 mode) {
    option_d14 = mode;
}

// FUNCTION: LEGOINDY 0x0052a220
IDirectSound8 *SoundVoiceManagerPC::GetFactory(void) {
    return factory;
}

// FUNCTION: LEGOINDY 0x0052a230
extern "C" void NuSound3SetListener(NUMTX *listener) {
    NuSound3Listener = listener;
}

// FUNCTION: LEGOINDY 0x0052a240
extern "C" NUMTX *NuSound3GetListener(void) {
    return NuSound3Listener != NULL ? NuSound3Listener : &global_camera.mtx;
}

/* A voice's playback frequency: the pitch parameter is 4.12 fixed point, scaled from the sample rate to 48 kHz. */
// FUNCTION: LEGOINDY 0x0052a270
static i32 PCSoundVoiceFrequency(i32 parameter, i32 sample_frequency) {
    return abs(parameter) * sample_frequency / 4096 * 48 / (sample_frequency / 1000);
}

extern "C" { // GLOBAL: LEGOINDY 0x009d20e8
    CRITICAL_SECTION PCSoundStorageLock = {0};
}

// FUNCTION: LEGOINDY 0x0052a2b0
SoundVoiceManagerPC::SoundVoiceManagerPC() {
    memset(this, 0, sizeof(*this));
    if (PCSoundStorageLockReady == 0) {
        InitializeCriticalSection(&PCSoundStorageLock);
        PCSoundStorageLockReady = 1;
    }
}

// FUNCTION: LEGOINDY 0x0052a2f0
void SoundVoiceManagerPC::UnloadSample(i32 index) {
    EnterCriticalSection(&SoundVoiceCriticalSection);
    if (samples[index].buffer != NULL) {
        samples[index].buffer->Release();
        samples[index].buffer = NULL;
    }
    samples[index].buffer = NULL;
    samples[index].valid_byte = 0;
    LeaveCriticalSection(&SoundVoiceCriticalSection);
}

// Plain .bss: VC8 drops the constructor's memset only for an object it knows is zero-filled.
// GLOBAL: LEGOINDY 0x009e21a0
SoundVoiceManagerPC SoundVoiceManager;

extern "C" { // GLOBAL: LEGOINDY 0x00922bc0
    const char *PCSoundOggExtension = ".ogg";
}

// from lb1 legogame/pc/nusound.cpp
struct NuDSound3DListener {
    virtual int __stdcall V0();
    virtual int __stdcall V1();
    virtual int __stdcall V2();
    virtual int __stdcall V3();
    virtual int __stdcall V4();
    virtual int __stdcall V5();
    virtual int __stdcall V6();
    virtual int __stdcall V7();
    virtual int __stdcall V8();
    virtual int __stdcall V9();
    virtual int __stdcall V10();
    virtual int __stdcall V11();
    virtual int __stdcall V12();
    virtual int __stdcall SetOrientation(float fx, float fy, float fz, float tx, float ty, float tz, unsigned apply);
    virtual int __stdcall SetPosition(float x, float y, float z, unsigned apply);
    virtual int __stdcall SetRolloffFactor(float f, unsigned apply);
    virtual int __stdcall V16();
    virtual int __stdcall CommitDeferredSettings();
};

extern "C" int __stdcall DirectSoundCreate(void *, IDirectSound8 **, void *);
extern HWND g_hwnd_ad4ea4;
extern GUID g_unk00876e14;

// FUNCTION: LEGOINDY 0x0052a360
void SoundVoiceManagerPC::Init(i32 a, u8 b, u8 c) {
    option5 = b;
    option6 = c;
    int hr = 0;
    hr = DirectSoundCreate(0, &factory, 0);
    if (hr >= 0) {
        factory->SetCooperativeLevel(g_hwnd_ad4ea4, 2);
        caps.size = 0x60;
        factory->GetCaps(&caps);
        factory->GetSpeakerConfig(&speaker_config);
        PC_DS_BUFFER_DESC *p = &primary_desc;
        memset(&p->flags, 0, 0x20);
        primary_desc.size = 0x24;
        primary_desc.bytes = 0;
        primary_desc.format = 0;
        primary_desc.flags = 0x11;
        factory->CreateSoundBuffer(&primary_desc, &primary_buffer, 0);
        if (primary_buffer) {
            WAVEFORMATEX fmt;
            fmt.wFormatTag = 1;
            fmt.nChannels = 2;
            fmt.wBitsPerSample = 0x10;
            fmt.nSamplesPerSec = 0xac44;
            fmt.nBlockAlign = 4;
            fmt.nAvgBytesPerSec = 0x2b110;
            fmt.cbSize = 0;
            primary_buffer->SetFormat(&fmt);
        }
        primary_buffer->QueryInterface(g_unk00876e14, (void **)&PCSoundCommitTarget);
        NuDSound3DListener *&l = (NuDSound3DListener *&)PCSoundCommitTarget;
        if (l) {
            l->SetPosition(0.0f, 0.0f, 0.0f, 1);
            l->SetOrientation(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1);
            l->SetRolloffFactor(0.0f, 1);
            l->CommitDeferredSettings();
        }
        memset(voices, 0, sizeof(voices));
        NuSound3StereoStreams[0] = new SoundQueue(SoundVoiceManager.factory, 6);
        NuSound3StereoStreams[1] = new SoundQueue(SoundVoiceManager.factory, 6);
    }
}

// FUNCTION: LEGOINDY 0x0052a5a0
void SoundVoiceManagerPC::SetSampleName(const char *name, i32 sample_index) {
    i32 name_length;

    this->samples[sample_index].valid_byte = 1;
    NuStrCpy(this->samples[sample_index].file_name, name);
    NuStrLwr(this->samples[sample_index].file_name, this->samples[sample_index].file_name);
    name_length = NuStrLen(name);
    if (name_length > 2 && this->samples[sample_index].file_name[name_length - 1] == 'l' &&
        this->samples[sample_index].file_name[name_length - 2] == '_') {
        this->samples[sample_index].file_name[name_length - 2] = '\0';
    }
    NuStrCat(this->samples[sample_index].file_name, PCSoundOggExtension);
}

extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x00922bc4
    char *PCSampleFilenameExtension = ".wav";
}

// from lb1 legogame/pc/nusound.cpp
struct nudathdr_s;
#pragma pack(push, 4)

class WavReader {
  public:
    WavReader();
    virtual ~WavReader();
    virtual HRESULT Open(nudathdr_s *hdr, char *name, WAVEFORMATEX *wfx);
    virtual HRESULT Close();
    virtual void *GetFormat();
    virtual unsigned GetSize();
    virtual HRESULT ResetFile();
    virtual HRESULT Read(unsigned char *buf, unsigned size, unsigned *read);
    unsigned data[15];
};

#pragma pack(pop)

extern int g_unk00922c00;

extern GUID g_unk008dafb4;
extern "C" void NuFileGetCurrentDirectory(char *dest);
void Unk_0052a0f0(void);
void Unk_0052a110(void);

static void FUN_0052a0f0(...) {
}

// FUNCTION: LEGOINDY 0x0052a630
i32 SoundVoiceManagerPC::LoadWavSample(const char *name, i32 index) {
    WavReader reader;
    WAVEFORMATEX format;
    PC_DS_BUFFER_DESC desc;
    void *data[2];
    DWORD data_bytes[2];
    unsigned read_bytes;
    char path[0x104];
    char directory[0x104];
    if (g_unk00922c00 == 0) {
        return -1;
    }
    if (index > PCSoundSampleLimit) {
        Unk_0052a0f0();
    }
    if (factory == 0) {
        samples[index].failed_byte = 1;
        return 0;
    }
    if (NuSoundDat != 0) {
        sprintf(path, "%s", name);
    } else {
        NuFileGetCurrentDirectory(directory);
        sprintf(path, "%s%s", directory, name);
    }
    if (reader.Open((nudathdr_s *)NuSoundDat, path, &format) >= 0) {
        memset(&desc, 0, sizeof(desc));
        desc.size = sizeof(desc);
        desc.flags = 0xb8;
        desc.algorithm = g_unk008dafb4;
        desc.bytes = reader.GetSize();
        desc.format = &format;
        if (desc.bytes > 0x0fffffff) {
            FUN_0052a0f0(path, 0x0fffffff);
        }
        if (desc.bytes < 4) {
            FUN_0052a0f0(path, 4);
        }
        samples[index].frequency = format.nSamplesPerSec;
        int result = factory->CreateSoundBuffer(&desc, &samples[index].buffer, 0);
        if (result < 0) {
            ((void (*)(char *))Unk_0052a110)(path);
            reader.Close();
            samples[index].failed_byte = 1;
            return 0;
        }
        result = samples[index].buffer->Lock(0, desc.bytes, &data[0], &data_bytes[0], &data[1], &data_bytes[1], 0);
        if (result < 0) {
            ((void (*)(char *))Unk_0052a110)(path);
            reader.Close();
            samples[index].failed_byte = 1;
            return 0;
        }
        result = reader.Read((unsigned char *)data[0], data_bytes[0], &read_bytes);
        if (result < 0 || read_bytes != desc.bytes) {
            ((void (*)(char *))Unk_0052a110)(path);
            samples[index].failed_byte = 1;
        }
        samples[index].buffer->Unlock(data[0], data_bytes[0], data[1], data_bytes[1]);
        reader.Close();
        samples[index].valid_byte = 1;
        return 1;
    }
    samples[index].failed_byte = 1;
    return 0;
}

// FUNCTION: LEGOINDY 0x0052a9c0
void SoundVoiceManagerPC::LoadSample(const char *name, i32 index) {
    if (NuStrICmp(".wav", PCSampleFilenameExtension) == 0) {
        LoadWavSample(name, index);
    } else {
        PCSoundAlreadyPlayingHook(PCSampleFilenameExtension);
    }
}

/* Uncalled: starts a loaded sample's own buffer, looping or once. */
// FUNCTION: LEGOINDY 0x0052aa10
void SoundVoiceManagerPC::PlaySample(i32 sample_index, u8 loop) {
    u32 flags = 0;
    if (loop) {
        flags = 1;
    }
    samples[sample_index].buffer->Play(0, 0, flags);
}

// FUNCTION: LEGOINDY 0x0052aa50
u8 SoundVoiceManagerPC::IsSampleValid(i32 sample_index) {
    if (samples != NULL) {
        return samples[sample_index].valid_byte;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0052aa80
u8 SoundVoiceManagerPC::IsSampleFailed(i32 sample_index) {
    if (samples != NULL) {
        return samples[sample_index].failed_byte;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x0052aab0
void SoundVoiceManagerPC::ClearSamples(void) {
    i32 i;
    EnterCriticalSection(&SoundSampleCriticalSection);
    for (i = 0; i < 64; ++i) {
        if (voices[i].voice != NULL) {
            voices[i].voice->Release();
            voices[i].voice = NULL;
        }
    }
    for (i = 0; i < PCSoundSampleLimit; ++i) {
        if (samples[i].buffer != NULL) {
            samples[i].buffer->Release();
            samples[i].buffer = NULL;
        }
        samples[i].valid_byte = 0;
        samples[i].failed_byte = 0;
    }
    active_count = 0;
    state_000 = 0;
    LeaveCriticalSection(&SoundSampleCriticalSection);
}

// FUNCTION: LEGOINDY 0x0052ab60
i32 SoundVoiceManagerPC::AllocateVoice(i32 sample_id, i32 bank) {
    i32 first_voice;
    i32 last_voice;
    i32 voice_id;
    HRESULT result;

    if (factory == NULL) {
        return -1;
    }
    if (SoundVoiceEnabledGate == 0) {
        return -1;
    }
    if (!IsSampleValid(sample_id)) {
        return -1;
    }

    if (bank) {
        first_voice = 32;
        last_voice = 64;
    } else {
        first_voice = 0;
        last_voice = 32;
    }
    for (voice_id = first_voice; voice_id < last_voice; ++voice_id) {
        if (voices[voice_id].voice == NULL) {
            result = E_FAIL;
            EnterCriticalSection(&SoundVoiceCriticalSection);
            if (samples[sample_id].buffer != NULL) {
                result = factory->DuplicateSoundBuffer(samples[sample_id].buffer, &voices[voice_id].voice);
            }
            LeaveCriticalSection(&SoundVoiceCriticalSection);
            if (result >= 0) {
                /* PC stores the sample-table index here; the second argument selects a voice bank. */
                voices[voice_id].sample_id = sample_id;
                voices[voice_id].sample = &samples[sample_id];
                ++active_count;
                return voice_id;
            }
            PCSoundFailure();
            return -1;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0052ac70
void SoundVoiceManagerPC::SetVoice(i32 voice_id, bool spatial, f32 volume, i32 parameter) {
    IDirectSoundBuffer *voice = voices[voice_id].voice;
    i32 volume_level;
    i32 status;
    i32 sample_frequency;
    i32 frequency;
    HRESULT result;

    if (voice == NULL) {
        return;
    }

    voices[voice_id].is_spatial = 0;
    if (spatial) {
        voices[voice_id].is_spatial = 1;
    }

    volume_level = (i32)volume + SoundVoiceVolumeOffset;
    volume_level = volume_level > 0 ? 0 : volume_level;
    if (volume_level < -10000) {
        volume_level = -10000;
    }
    result = voice->SetVolume(volume_level);
    if (result < 0) {
        PCSoundFailure(result);
    }

    SoundVoiceSlotPC *slot = &voices[voice_id];
    slot->parameter = parameter;
    sample_frequency = samples[slot->sample_id].frequency;
    frequency = PCSoundVoiceFrequency(abs(parameter), sample_frequency);
    voices[voice_id].voice->SetFrequency((DWORD)frequency);

    voices[voice_id].voice->GetStatus((DWORD *)&status);
    if ((status & 1) == 0) {
        voices[voice_id].voice->Play(0, 0, voices[voice_id].is_spatial);
    } else {
        PCSoundAlreadyPlayingHook();
    }
}

// FUNCTION: LEGOINDY 0x0052ad80
void SoundVoiceManagerPC::StopVoice(i32 voice_id) {
    if (voices[voice_id].voice != NULL) {
        if (voices[voice_id].aux != NULL) {
            voices[voice_id].aux->Release();
        }
        voices[voice_id].voice->Stop();
        voices[voice_id].voice->Release();
        voices[voice_id].voice = NULL;
        voices[voice_id].aux = NULL;
        --active_count;
    }
    memset(&voices[voice_id], 0, sizeof(voices[voice_id]));
}

extern "C" { // PC NuSound3 state and loop-hold conversion constants.
    // GLOBAL: LEGOINDY 0x00922bf8
    static i32 NuSound3LoopHoldTime = 133;
}

// FUNCTION: LEGOINDY 0x0052adf0
void SoundVoiceManagerPC::StartFade(i32 voice_id, i32 sound_key, i32, f32 unknown_1c, f32 unknown_20, i32 volume_index) {
    voices[voice_id].fade_start = unknown_1c;
    voices[voice_id].fade_end = unknown_20;
    voices[voice_id].sound_key = sound_key;
    voices[voice_id].fading = 1;
    voices[voice_id].volume_index = volume_index;
    voices[voice_id].start_clock = PCSoundUpdateClock;
    voices[voice_id].hold_time = NuSound3LoopHoldTime;
}

// FUNCTION: LEGOINDY 0x0052ae30
bool SoundVoiceManagerPC::FindLoopVoice(NUVEC *position, i32 sample_id, i32 *voice_id) {
    i32 index;

    if (SoundVoiceEnabledGate == 0) {
        *voice_id = -1;
        return false;
    }
    for (index = 0; index < 64; ++index) {
        if (voices[index].sample_id == sample_id && voices[index].sound_key == (i32)position && voices[index].hold_expired == 0) {
            *voice_id = index;
            return true;
        }
    }
    *voice_id = AllocateVoice(sample_id, 1);
    return false;
}

extern "C" { // GLOBAL: LEGOINDY 0x00922bc8
    f32 nusound_fade_end = 15.0f;
    // GLOBAL: LEGOINDY 0x00922bcc
    f32 nusound_fade_start = 2.0f;

    // FUNCTION: LEGOINDY 0x0052aea0
    static i32 PCSoundPositionVolume(NUVEC *relative, NUVEC *position, i32 volume) {
        f32 distance_squared;
        f32 distance;
        f32 scale;

        if (NuSound3Listener == NULL) {
            NuSound3Listener = &global_camera.mtx;
        }
        if (nusound_fade_end <= nusound_fade_start) {
            nusound_fade_end = nusound_fade_start;
        }
        NuVecInvMtxTransform(relative, position, NuSound3Listener);
        distance_squared = NuVecMagSqr(relative);
        if (distance_squared > nusound_fade_end * nusound_fade_end) {
            return 0;
        }
        distance = NuFsqrt(distance_squared);
        if (distance > nusound_fade_start) {
            scale = (nusound_fade_end - distance) / (nusound_fade_end - nusound_fade_start);
        } else {
            scale = 1.0f;
        }
        return (i32)(volume * scale);
    }
}

// FUNCTION: LEGOINDY 0x0052af70
void SoundVoiceManagerPC::Setup3DVoice(i32 voice_id, const NUVEC *position, i32 update_mode) {
    SoundVoiceSlotPC *slot = &voices[voice_id];
    DWORD update_flag = update_mode == 0;
    HRESULT result;

    if (slot->aux == NULL) {
        result = slot->voice->QueryInterface(SoundVoice3DBufferIID, (void **)&slot->aux);
        if (result < 0) {
            return;
        }
        slot->aux->SetMaxDistance(1.0e9f, update_flag);
        slot->aux->SetMinDistance(1.0e9f, update_flag);
        slot->aux->SetMode(1, update_flag);
    }

    slot->aux->SetPosition(position->x, position->y, position->z, update_flag);
}

// FUNCTION: LEGOINDY 0x0052b010
void SoundVoiceManagerPC::SetVolumeTableIndex(i32 voice_id, i32 volume_index) {
    IDirectSoundBuffer *voice = voices[voice_id].voice;
    i32 table_index;
    i32 volume_level;
    HRESULT result;

    voices[voice_id].volume_index = volume_index;
    if (voice == NULL) {
        return;
    }
    table_index = volume_index;
    if (table_index > 0x3fff) {
        table_index = 0;
    }
    volume_level = (i32)NuSound3VolumeTable[table_index] + SoundVoiceVolumeOffset;
    volume_level = volume_level > 0 ? 0 : volume_level;
    if (volume_level < -10000) {
        volume_level = -10000;
    }

    result = voice->SetVolume(volume_level);
    if (result < 0) {
        PCSoundFailure(result);
    }
}

// FUNCTION: LEGOINDY 0x0052b080
void SoundVoiceManagerPC::SetFrequencyParameter(i32 voice_id, i32 parameter) {
    i32 sample_frequency;
    i32 frequency;

    if (voices[voice_id].voice == NULL) {
        return;
    }
    if (parameter < 0 && voices[voice_id].parameter < 0) {
        return;
    }
    if (voices[voice_id].parameter == parameter) {
        return;
    }

    SoundVoiceSlotPC *slot = &voices[voice_id];
    slot->parameter = parameter;
    sample_frequency = samples[slot->sample_id].frequency;
    frequency = PCSoundVoiceFrequency(abs(parameter), sample_frequency);
    voices[voice_id].voice->SetFrequency((DWORD)frequency);
}

// FUNCTION: LEGOINDY 0x0052b110
extern "C" IDirectSound8 *NuFmvGetSoundFactory(void) {
    return SoundVoiceManager.factory;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0052b120
    i32 NuSound3SetReverb(i32 enable) {
        i32 previous = SoundVoiceManager.option_d14;
        SoundVoiceManager.option_d14 = enable != 0;
        return previous;
    }
}

// FUNCTION: LEGOINDY 0x0052b140
void NuSound3SetSampleTable(SFX_FILE_INFO *info, VARIPTR *cursor, VARIPTR end) {
    char directory[0x800];
    char filename[0x800];
    i32 i;
    f32 value;
    if (PCStereoSampleMetadata == NULL) {
        SoundVoiceManager.Init(0, 0, 1);
    } else {
        SoundVoiceManager.ClearSamples();
    }
    PCStereoSampleMetadata = info;
    for (SoundSampleCount = 0; info[SoundSampleCount].index != -1; ++SoundSampleCount) {
        if (SoundSampleCount >= PCSoundSampleLimit) {
            PCSoundFailure();
            break;
        }
    }
    for (i = 0; i <= 0x3fff; ++i) {
        if (i == 0) {
            NuSound3VolumeTable[i] = -10000.0f;
        } else {
            value = (f32)(i / 16383.0);
            value = (f32)log10((f64)value);
            NuSound3VolumeTable[i] = (f32)(value * 2000.0);
        }
    }
    for (i = 0; i < SoundSampleCount; ++i) {
        NuStrLen(PCStereoSampleMetadata[i].filename);
        NuFileGetCurrentDirectory(directory);
        sprintf(filename, "%s%s", directory, PCStereoSampleMetadata[i].filename);
        if (PCStereoSampleMetadata[i].index < 0x1000) {
            SoundVoiceManager.SetSampleName(filename, i);
        }
    }
}

extern "C" {
    // from lb1 legogame/pc/nusound.cpp
    // FUNCTION: LEGOINDY 0x0052b2b0
    static DWORD WINAPI PCSoundSampleWorker(void *unused) {
        char directory[0x104];
        char filename[0x104];
        i32 i;
        u8 requested;
        u8 loaded;
        const char *name;
        do {
            WaitForSingleObject(PCSoundMixEvent, INFINITE);
            if (PCSoundSampleWorkerStop != 0) {
                break;
            }
            if (PCSoundMixDestination != NULL) {
                EnterCriticalSection(&SoundSampleCriticalSection);
                for (i = 0; i < SoundSampleCount; ++i) {
                    if (PCSoundSampleWorkerStop != 0) {
                        break;
                    }
                    requested = (((volatile u16 *)PCSoundMixDestination)[i / 16] & (u16)(1 << (i & 15))) != 0;
                    loaded = SoundVoiceManager.IsSampleValid(i);
                    if (requested == loaded) {
                        continue;
                    }
                    if (requested != 0) {
                        if (SoundVoiceManager.IsSampleFailed(i)) {
                            continue;
                        }
                        NuFileGetCurrentDirectory(directory);
                        sprintf(filename, "%s%s", directory, PCStereoSampleMetadata[i].filename);
                        if (PCStereoSampleMetadata[i].index < 0x1000) {
                            continue;
                        }
                        name = PCStereoSampleMetadata[i].filename;
                        PCSoundFailure(name);
                        SoundVoiceManager.LoadSample(PCStereoSampleMetadata[i].filename, i);
                        if (SoundVoiceManager.IsSampleFailed(i)) {
                            PCSoundFailure(i);
                        }
                    } else if (PCStereoSampleMetadata[i].index >= 0x1000) {
                        PCSoundFailure(PCStereoSampleMetadata[i].filename);
                        SoundVoiceManager.UnloadSample(i);
                    }
                }
                LeaveCriticalSection(&SoundSampleCriticalSection);
            }
        } while (PCSoundSampleWorkerStop == 0);
        PCSoundSampleWorkerHandle = NULL;
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0052b4a0
    i32 PCSoundInitialize(PC_SOUND_INIT_CONFIG *config) {
        VARIPTR zero;
        SoundVoiceManager.samples = (SoundSamplePC *)((config->cursor->addr + 3) & ~3u);
        config->cursor->addr = (config->cursor->addr + 3) & ~3u;
        config->cursor->addr += config->sample_capacity * sizeof(SoundSamplePC);
        if (config->cursor->addr > config->end.addr) {
            PCSoundAlreadyPlayingHook();
        }
        memset(SoundVoiceManager.samples, 0, config->sample_capacity * sizeof(SoundSamplePC));
        PCSoundSampleLimit = config->sample_capacity;
        zero.addr = 0;
        if (config->sample_table != NULL) {
            NuSound3SetSampleTable(config->sample_table, NULL, zero);
        }
        InitializeCriticalSection(&SoundVoiceCriticalSection);
        InitializeCriticalSection(&SoundSampleCriticalSection);
        PCSoundMixEvent = CreateEventA(NULL, FALSE, FALSE, "SpotManager Event");
        if (PCSoundMixEvent != NULL) {
            PCSoundSampleWorkerHandle = CreateThread(NULL, 0, PCSoundSampleWorker, NULL, CREATE_SUSPENDED, NULL);
            if (PCSoundSampleWorkerHandle == NULL) {
                PCSoundFailure();
                DeleteObject(PCSoundMixEvent);
                PCSoundMixEvent = NULL;
            }
            SetThreadPriority(PCSoundSampleWorkerHandle, THREAD_PRIORITY_LOWEST);
            ResumeThread(PCSoundSampleWorkerHandle);
        } else {
            PCSoundFailure();
        }
        NuSound3Initialized = 1;
        return 1;
    }
}

// FUNCTION: LEGOINDY 0x0052b5c0
extern "C" void NuSound3ShutdownStreams(void) {
    if (NuSound3Initialized) {
        if (NuSound3StereoStreams[1] != NULL) {
            delete NuSound3StereoStreams[1];
        }
        if (NuSound3StereoStreams[0] != NULL) {
            delete NuSound3StereoStreams[0];
        }
        NuSound3StereoStreams[1] = NULL;
        NuSound3StereoStreams[0] = NULL;
        if (PCSoundMixEvent != NULL && PCSoundSampleWorkerHandle != NULL) {
            PCSoundSampleWorkerStop = 1;
            SetEvent(PCSoundMixEvent);
            while (PCSoundSampleWorkerHandle != NULL) {
                Sleep(10);
            }
            DeleteObject(PCSoundMixEvent);
            PCSoundMixEvent = NULL;
            PCSoundSampleWorkerHandle = NULL;
        }
        if (PCSoundMixDestination != NULL) {
            NuFree(PCSoundMixDestination, ".\\pc\\nusound.cpp", 0x72f);
        }
        PCSoundMixDestination = NULL;
        NuSound3Initialized = 0;
    }
}

/* Uncalled: the sound master volume, 0 to 1, as the 1.15 fixed-point multiplier of every voice volume. */
// FUNCTION: LEGOINDY 0x0052b690
extern "C" void PCSoundSetMasterVolume(f32 volume) {
    volume = MAX(0.0f, MIN(1.0f, volume));
    PCSoundVolumeMultiplier = volume * 16384.0;
}

/* Scales a left and right volume (either may be absent) by the master volume multiplier. */
// FUNCTION: LEGOINDY 0x0052b720
static void PCSoundScaleVolumes(i32 *left, i32 *right) {
    i32 multiplier = PCSoundVolumeMultiplier;
    if (multiplier != 0x4000) {
        if (left != NULL) {
            *left = (*left * multiplier) >> 15;
        }
        if (right != NULL) {
            *right = (*right * multiplier) >> 15;
        }
    }
}

// FUNCTION: LEGOINDY 0x0052b750
extern "C" void PCSoundPlayUnpositioned(i32 sample_id, i32 volume_index, i32 arg3, i32 arg4, f32 arg5, i32 arg6, f32 arg7, f32 arg8,
                                        i32 arg9) {
    i32 scaled_volume;
    i32 voice_id;
    i32 table_index;

    if (!SoundVoiceManager.IsSampleValid(sample_id)) {
        return;
    }

    PCSoundScaleVolumes(&volume_index, NULL);
    scaled_volume = volume_index;

    voice_id = SoundVoiceManager.AllocateVoice(sample_id, 0);
    if (voice_id <= -1) {
        return;
    }

    table_index = scaled_volume;
    if (table_index > 0x3fff) {
        table_index = 0;
    }

    SoundVoiceManager.SetVoice(voice_id, false, NuSound3VolumeTable[table_index], 0);
}

// FUNCTION: LEGOINDY 0x0052b7d0
extern "C" void PCSoundPlayUnpositionedWrapper(i32 arg1, i32 arg2, i32 arg3, i32 arg4, f32 arg5, i32 arg6, f32 arg7, f32 arg8) {
    PCSoundPlayUnpositioned(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, 0);
}

// FUNCTION: LEGOINDY 0x0052b810
extern "C" void PCSoundPlayPositioned(NUVEC *position, i32 sample_id, i32 volume_left, i32 volume_right, i32 pitch, f32 buzz_timer,
                                      i32 rumble_strength, f32 rumble_sustain, f32 rumble_release, i32 priority) {
    NUVEC relative;
    i32 scaled_volume;
    i32 attenuated_volume;
    i32 table_index;
    i32 voice_id;

    if (!SoundVoiceManager.IsSampleValid(sample_id)) {
        return;
    }
    if (position >= &nusound_special_positions[1] && position <= &nusound_special_positions[4] &&
        position->x == nusound_special_positions[0].x && position->y == nusound_special_positions[0].y &&
        position->z == nusound_special_positions[0].z) {
        return;
    }
    if (PCSoundVolumeMultiplier != 0x4000) {
        scaled_volume = (PCSoundVolumeMultiplier * volume_left) >> 15;
    } else {
        scaled_volume = volume_left;
    }
    attenuated_volume = PCSoundPositionVolume(&relative, position, scaled_volume);
    if (attenuated_volume == 0) {
        return;
    }
    voice_id = SoundVoiceManager.AllocateVoice(sample_id, 0);
    if (voice_id <= -1) {
        return;
    }
    SoundVoiceManager.Setup3DVoice(voice_id, &relative, 1);
    table_index = attenuated_volume;
    if (table_index > 0x3fff) {
        table_index = 0;
    }
    SoundVoiceManager.SetVoice(voice_id, false, NuSound3VolumeTable[table_index], pitch);
    ++PCSoundStartedOneShotCount;
}

// FUNCTION: LEGOINDY 0x0052b920
extern "C" void PCSoundPlayPositionedWrapper(NUVEC *position, i32 sample_id, i32 volume_left, i32 volume_right, i32 pitch, f32 buzz_timer,
                                             i32 rumble_strength, f32 rumble_sustain, f32 rumble_release) {
    PCSoundPlayPositioned(position, sample_id, volume_left, volume_right, pitch, buzz_timer, rumble_strength, rumble_sustain,
                          rumble_release, 0);
}

// FUNCTION: LEGOINDY 0x0052b970
extern "C" void PCSoundPlayPositionedLoop(NUVEC *position, i32 sample_id, i32 volume_left, i32 volume_right, i32 pitch, f32 buzz_timer,
                                          i32 rumble_strength, f32 rumble_sustain, f32 rumble_release) {
    NUVEC relative;
    i32 scaled_volume;
    i32 attenuated_volume;
    i32 table_index;
    i32 voice_id;
    bool reused;

    if (!SoundVoiceManager.IsSampleValid(sample_id)) {
        return;
    }
    if (position >= &nusound_special_positions[1] && position <= &nusound_special_positions[4] &&
        position->x == nusound_special_positions[0].x && position->y == nusound_special_positions[0].y &&
        position->z == nusound_special_positions[0].z) {
        return;
    }
    if (PCSoundVolumeMultiplier != 0x4000) {
        scaled_volume = (PCSoundVolumeMultiplier * volume_left) >> 15;
    } else {
        scaled_volume = volume_left;
    }
    attenuated_volume = PCSoundPositionVolume(&relative, position, scaled_volume);
    if (attenuated_volume == 0) {
        return;
    }
    reused = SoundVoiceManager.FindLoopVoice(position, sample_id, &voice_id);
    if (voice_id <= -1) {
        return;
    }
    SoundVoiceManager.StartFade(voice_id, (i32)position, sample_id, nusound_fade_start, nusound_fade_end, scaled_volume);
    if (!reused) {
        SoundVoiceManager.Setup3DVoice(voice_id, &relative, 1);
        table_index = attenuated_volume;
        if (table_index > 0x3fff) {
            table_index = 0;
        }
        SoundVoiceManager.SetVoice(voice_id, true, NuSound3VolumeTable[table_index], pitch);
        ++PCSoundStartedLoopCount;
    } else {
        SoundVoiceManager.Setup3DVoice(voice_id, &relative, 0);
        SoundVoiceManager.SetVolumeTableIndex(voice_id, attenuated_volume);
        SoundVoiceManager.SetFrequencyParameter(voice_id, pitch);
        ++PCSoundUpdatedLoopCount;
    }
}

// FUNCTION: LEGOINDY 0x0052bb10
extern "C" void NuSound3StopStereoStream(i32 index) {
    if (index != 0) {
        index = 1;
    }
    NuSound3StereoStreams[index]->Stop();
}

// FUNCTION: LEGOINDY 0x0052bb30
extern "C" void NuSound3ResumeStereoStream(i32 index) {
    if (index != 0) {
        index = 1;
    }
    NuSound3StereoStreams[index]->Resume();
}

// FUNCTION: LEGOINDY 0x0052bb50
extern "C" void NuSound3PauseStereoStream(i32 index) {
    if (index != 0) {
        index = 1;
    }
    NuSound3StereoStreams[index]->Pause();
}

extern "C" { // GLOBAL: LEGOINDY 0x00922bec
    i32 NuSound3VolumeOffset = -300;
}

// FUNCTION: LEGOINDY 0x0052bb70
extern "C" i32 NuSound3SetStreamVolume(i32 index, i32 volume) {
    if (index != 0) {
        index = 1;
    }
    if (volume > 0x3fff) {
        volume = 0;
    }
    i32 level = (i32)NuSound3VolumeTable[volume] + NuSound3VolumeOffset;
    if (level < -10000) {
        level = -10000;
    }
    return NuSound3StereoStreams[index]->SetVolume(level);
}

// FUNCTION: LEGOINDY 0x0052bbc0
extern "C" void fun_006984b0(void) {
}

// FUNCTION: LEGOINDY 0x0052bbd0
extern "C" i32 NuSound3GetStereoStreamStatus(i32 index) {
    if (index != 0) {
        index = 1;
    }
    return NuSound3StereoStreams[index]->GetStatus();
}

extern "C" { // GLOBAL: LEGOINDY 0x00922bdc
    i32 PCStereoChannel1A = 2;
}

// FUNCTION: LEGOINDY 0x0052bbf0
extern "C" i32 NuSoundGetStereoStreamStatus(i32 stream) {
    if (stream == 0) {
        return NuSound3GetStereoStreamStatus(PCStereoChannel0A);
    }
    return NuSound3GetStereoStreamStatus(PCStereoChannel1A);
}

extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x0052bce0
    void fun_006985e0(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bcf0
    void fun_006985f0(void) {
        PCSoundAlreadyPlayingHook();
    }
}

// FUNCTION: LEGOINDY 0x0052bd00
extern "C" i32 fun_00698600(void) {
    return 1;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0052bd10
    i32 fun_00698610(void) {
        PCSoundAlreadyPlayingHook();
        return 0;
    }
}

// FUNCTION: LEGOINDY 0x0052bd30
extern "C" i32 fun_00698630(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052bd40
extern "C" i32 fun_00698640(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052bd50
extern "C" i32 fun_00698650(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052bd60
extern "C" i32 fun_00698660(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0052bd70
extern "C" i32 fun_00698670(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0052bda0
extern "C" i32 fun_006986a0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0052bdb0
extern "C" i32 fun_006986b0(void) {
    return 1;
}

// FUNCTION: LEGOINDY 0x0052bdc0
extern "C" i32 fun_006986c0(void) {
    return 1;
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0052bdd0
    void NuSound3SetDat(NUDATHDR *header) {
        NuSoundDat = header;
    }
}

// FUNCTION: LEGOINDY 0x0052bde0
extern "C" void fun_006986e0(void) {
}

// FUNCTION: LEGOINDY 0x0052bdf0
extern "C" void fun_006986f0(void) {
}

// FUNCTION: LEGOINDY 0x0052be00
extern "C" void fun_00698700(void) {
}

// FUNCTION: LEGOINDY 0x0052be10
void NuSound3SetRequestTable(u16 *request_bits, i32 short_count) {
    SAGA_SOUND_SETTER_BEGIN();
    if (PCSoundMixSampleCount != short_count) {
        if (PCSoundMixDestination != NULL) {
            PCSoundAlreadyPlayingHook();
        }
        PCSoundMixDestination = (u16 *)NuAlloc(short_count * 2, ".\\pc\\nusound.cpp", 0x8c4);
        memset(PCSoundMixDestination, 0, short_count * 2);
    }
    PCSoundMixSampleCount = short_count;
    PCSoundMixSource = request_bits;
    SAGA_SOUND_SETTER_END(request_bits, short_count, PCSoundMixDestination);
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0052beb0
    void fun_006987b0(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bec0
    void fun_006987c0(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bef0
    void fun_006987f0(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bf30
    void fun_00698830(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bf40
    void fun_00698840(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bfc0
    void fun_006988c0(void) {
        PCSoundAlreadyPlayingHook();
    }

    // FUNCTION: LEGOINDY 0x0052bfd0
    i32 fun_006988d0(void) {
        PCSoundAlreadyPlayingHook();
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0052bfe0
    i32 fun_006988e0(void) {
        PCSoundAlreadyPlayingHook();
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0052c000
    void NuSound3AddRumble(void *pad, f32 strength, i32 duration, f32 priority, f32 buzz) {
    }

    // FUNCTION: LEGOINDY 0x0052c010
    void NuSound3StopRumble(void) {
    }

    // FUNCTION: LEGOINDY 0x0052c020
    void NuSound3UpdateRumble(f32 frame_time) {
    }

    // FUNCTION: LEGOINDY 0x0052c030
    void NuSound3SetRumblePads(void *pad_0, void *pad1) {
    }

    // FUNCTION: LEGOINDY 0x0052c040
    i32 fun_00698940(void) {
        return 1;
    }

    // FUNCTION: LEGOINDY 0x0052c050
    i32 fun_00698950(void) {
        return 1;
    }

    // FUNCTION: LEGOINDY 0x0052c060
    i32 fun_00698960(void) {
        return 1;
    }

    // FUNCTION: LEGOINDY 0x0052c070
    i32 fun_00698970(void) {
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0052c080
    i32 fun_00698980(void) {
        return 0;
    }

    // FUNCTION: LEGOINDY 0x0052c090
    i32 NuSound3LoadingSfx(void) {
        return NuSound3SfxLoading != 0;
    }
}

// Not paired with a LIJ1 address: the functions here need it.
extern "C" void PCSoundStopStereoChannel(i32 channel) {
    char message[64];
    sprintf(message, ">>> NuSoundStopStereo %d", channel);
    SoundQueue *stream = NuSound3StereoStreams[0];
    if (channel != PCStereoChannel0A) {
        stream = NuSound3StereoStreams[1];
    }
    stream->Stop();
}

extern "C" {
    // FUNCTION: LEGOINDY 0x0052c110
    void NuSound3SetLoopHoldTime(f32 time) {
        NuSound3LoopHoldTime = (i32)(time * 1000.0);
    }
}

/* A bare return that reads neither argument. */
// Sound object whose methods live past this file; only the ones called from
// here are declared.
struct UnkNuSoundObj {
    int Unk0052fd70();
    int Unk0052fd90();
    int Unk0052fdb0();
    int Unk0052fe60();
};

extern UnkNuSoundObj *g_nuSoundObjs[2];

extern int g_nuSoundUnk009e2150;

void Unk_0052a110(void);

// FUNCTION: LEGOINDY 0x0052c0b0
extern "C" void NuSoundStopStereo(int id) {
    char text[0x40];
    sprintf(text, ">>> NuSoundStopStereo %d", id);
    Unk_0052a110();
    (id == g_nuSoundUnk009e2150 ? g_nuSoundObjs[0] : g_nuSoundObjs[1])->Unk0052fd70();
}

// FUNCTION: LEGOINDY 0x0052c130
extern "C" void NuSound3ClearLoopHold(NUVEC *position, i32 mode) {
}

// FUNCTION: LEGOINDY 0x0052c140
extern "C" void fun_00698a30(void) {
}

// FUNCTION: LEGOINDY 0x0052c150
extern "C" void NuSound3GetStreamInfo(i32 stream_index, void *info) {
}

// FUNCTION: LEGOINDY 0x0052c160
extern "C" i32 NuStreamGetStatusText(i32 stream, i32 alternate, char *text, i32 size) {
    i32 status;
    if (alternate) {
        stream += 0x18;
    }
    if (stream != 0) {
        stream = 1;
    }
    status = NuSound3StereoStreams[stream]->GetStatus();
    if (status == 0) {
        NuStrNCpy(text, "Free", size);
        return 1;
    }
    if (status == 1) {
        NuStrNCpy(text, "Playing", size);
        return 2;
    }
    if (status == 2) {
        NuStrNCpy(text, "Busy", size);
        return 2;
    }
    NuStrNCpy(text, "unknown status", size);
    return 2;
}

// FUNCTION: LEGOINDY 0x0052c210
extern "C" i32 fun_00698b00(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c220
extern "C" i32 fun_00698b10(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c230
extern "C" i32 fun_00698b20(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c240
extern "C" i32 fun_00698b30(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c250
extern "C" i32 fun_00698b40(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c260
extern "C" i32 fun_00698b50(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x0052c270
extern "C" void NuSound3DestroyStereoStreams(void) {
    NuSound3StereoStreams[0]->~SoundQueue();
    NuSound3StereoStreams[1]->~SoundQueue();
}

// FUNCTION: LEGOINDY 0x0052c290
void SoundVoiceManagerPC::Release(void) {
    i32 i;
    NuSound3ShutdownStreams();
    for (i = 0; i < 64; i++) {
        if (voices[i].voice != NULL) {
            voices[i].voice->Release();
            voices[i].voice = NULL;
        }
    }
    for (i = 0; i < PCSoundSampleLimit; i++) {
        if (samples[i].buffer != NULL) {
            samples[i].buffer->Release();
            samples[i].buffer = NULL;
        }
    }
    if (PCSoundCommitTarget != NULL) {
        PCSoundCommitTarget->Release();
        PCSoundCommitTarget = NULL;
    }
    if (primary_buffer != NULL) {
        primary_buffer->Release();
        primary_buffer = NULL;
    }
    if (factory != NULL) {
        factory->Release();
        factory = NULL;
    }
}

// FUNCTION: LEGOINDY 0x0052c360
void SoundVoiceManagerPC::StopAllVoices(void) {
    SoundVoiceSlotPC *slot = voices;
    i32 count = 64;

    do {
        if (slot->voice != NULL) {
            if (slot->aux != NULL) {
                slot->aux->Release();
            }
            slot->voice->Stop();
            slot->voice->Release();
            slot->voice = NULL;
            slot->aux = NULL;
            --active_count;
        }
        memset(slot, 0, sizeof(*slot));
        ++slot;
        --count;
    } while (count != 0);
}

// FUNCTION: LEGOINDY 0x0052c3d0
void SoundVoiceManagerPC::UpdateVoices(void) {
    i32 voice_id;
    DWORD status;

    PCSoundLoopVoiceCount = 0;
    PCSoundOneShotVoiceCount = 0;
    PCSoundUpdateClock = (i32)(timeGetTime() & 0x7fffffff);

    for (voice_id = 32; voice_id < 64; ++voice_id) {
        if (voices[voice_id].voice != NULL) {
            ++PCSoundLoopVoiceCount;
            voices[voice_id].voice->GetStatus(&status);
            if (voices[voice_id].sound_key != 0 && (status & 4) != 0) {
                i32 elapsed = (i32)((u32)PCSoundUpdateClock - (u32)voices[voice_id].start_clock);
                if (elapsed < 0) {
                    elapsed = (i32)((u32)elapsed - 0x80000000u);
                }
                if (elapsed > voices[voice_id].hold_time) {
                    voices[voice_id].hold_expired = 1;
                } else {
                    voices[voice_id].hold_expired = 0;
                }
                if (voices[voice_id].hold_expired != 0) {
                    LONG volume = 0;
                    voices[voice_id].voice->GetVolume(&volume);
                    volume += (i32)(nuapi.frame_time * -3500.0);
                    if (volume < -7000) {
                        StopVoice(voice_id);
                    } else {
                        PCSoundSetRawVolume(voices[voice_id].voice, volume);
                    }
                }
                voices[voice_id].fading = 0;
            }
        }
    }

    for (voice_id = 0; voice_id < 32; ++voice_id) {
        if (voices[voice_id].voice != NULL) {
            ++PCSoundOneShotVoiceCount;
            voices[voice_id].voice->GetStatus(&status);
            if ((status & 1) == 0) {
                StopVoice(voice_id);
            }
        }
    }
}

// FUNCTION: LEGOINDY 0x0052c520
extern "C" void PCSoundMixCopy(i32 signal) {
    if (PCSoundMixDestination != NULL) {
        if (PCSoundMixSource != NULL && PCSoundMixSampleCount != 0) {
            memcpy(PCSoundMixDestination, PCSoundMixSource, (u32)PCSoundMixSampleCount * 2u);
        }
        if (PCSoundMixEvent != NULL && signal) {
            SetEvent(PCSoundMixEvent);
        }
        if (PCSoundCommitTarget != NULL) {
            PCSoundCommitTarget->CommitDeferredSettings();
        }
        SoundVoiceManager.UpdateVoices();
    }
}

// FUNCTION: LEGOINDY 0x0052c580
extern "C" void NuSound3Update(void) {
    SAGA_SOUND_CHECK("NuSound3Update before request copy");
    if (PCSoundMixDestination != NULL) {
        if (PCSoundMixSource != NULL && PCSoundMixSampleCount != 0) {
            memcpy(PCSoundMixDestination, PCSoundMixSource, (u32)PCSoundMixSampleCount * 2u);
        }
        if (PCSoundMixEvent != NULL) {
            SetEvent(PCSoundMixEvent);
        }
        if (PCSoundCommitTarget != NULL) {
            PCSoundCommitTarget->CommitDeferredSettings();
        }
        SoundVoiceManager.UpdateVoices();
    }
}

// Methods live past this file; thiscall on the global object below.
struct UnkNuSoundMgr {
    int Unk0052ab60(int chan, int zero);
    void Unk0052ac70(int handle, int zero, float value, int zero2);
};

extern UnkNuSoundMgr g_nuSoundMgr;

struct UnkNuSoundMgr3 {
    void Unk0052c360();
};

// FUNCTION: LEGOINDY 0x0052c5e0
void NuSoundMgrUnk0052c5e0() {
    g_nuSoundObjs[0]->Unk0052fd70();
    g_nuSoundObjs[1]->Unk0052fd70();
    ((UnkNuSoundMgr3 *)&g_nuSoundMgr)->Unk0052c360();
}

// FUNCTION: LEGOINDY 0x0052c620
extern "C" void NuSound3StopSFX(void) {
    SoundVoiceManager.StopAllVoices();
}

// FUNCTION: LEGOINDY 0x0052c630
extern "C" void NuFmvStopSound(i32 wait) {
    SoundVoiceManager.StopAllVoices();
    if (wait != 0) {
        PCSoundStopStereoChannel(PCStereoChannel0A);
        PCSoundStopStereoChannel(PCStereoChannel1A);
        while (NuSound3GetStereoStreamStatus(PCStereoChannel0A) != 0 || NuSound3GetStereoStreamStatus(PCStereoChannel1A) != 0) {
            Sleep(10);
        }
    }
}

// FUNCTION: LEGOINDY 0x0052c6b0
extern "C" void NuSound3SuspendForFocus(void) {
    if (NuSound3Initialized != 0) {
        SoundVoiceManager.StopAllVoices();
        NuSound3StereoStreams[0]->SuspendForFocus();
        NuSound3StereoStreams[1]->SuspendForFocus();
    }
}

// FUNCTION: LEGOINDY 0x0052bd20
extern "C" void fun_00698620(void) {
}

// FUNCTION: LEGOINDY 0x0052bd80
extern "C" void fun_00698680(void) {
}

// FUNCTION: LEGOINDY 0x0052bd90
extern "C" void fun_00698690(void) {
}

// FUNCTION: LEGOINDY 0x0052be80
extern "C" void fun_00698780(void) {
}

// FUNCTION: LEGOINDY 0x0052be90
extern "C" void NuSound3SetSFXPitch(i32 pitch) {
}

// FUNCTION: LEGOINDY 0x0052c0a0
extern "C" void NuSound3CancelCheckStereo(void) {
}

// `dynamic initializer for 'SoundVoiceManager'' is byte-exact at 0x00818ac0, but not annotated: the linker groups initializers
// after all other code, which tools/manifest.py's layout check has no rule for.
