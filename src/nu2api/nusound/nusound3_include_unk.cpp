// nu2api/nusound/nusound3_include_unk.cpp: ported from lb1.

void Unk_005966c0(void) {
}

void Unk_005966d0(void) {
}

#include "legogame/game.h"

extern GAMEAUDIO *GameAudio;
extern "C" i32 GetSfxId(char *name);
extern "C" void MenuRegisterSoundFX(i32 a, i32 b, i32 c, i32 d);

extern "C" void GameAudio_Init(GAMEAUDIO *audio) {
    GameAudio = audio;
    for (i32 i = 0; i < 147; i++) {
        i32 id = GetSfxId(audio->sfx_names[i]);
        audio = GameAudio;
        audio->sfx_ids[i] = id;
    }
    MenuRegisterSoundFX(audio->sfx_ids[56], audio->sfx_ids[57], audio->sfx_ids[58], audio->sfx_ids[59]);
}
