#pragma once
// Audio prototypes; the C ones follow saga's src/legoapi/audio/sfx.h.

#include "lb1/nu2api/numath/nuvec.h"
#include "lb1/nu2api/numusic/sfx_id.h"

extern "C" void PlaySfx(char *name, nuvec_s *pos);
extern "C" void PlaySfxAndSetVolume(char *name, nuvec_s *pos, f32 volume);
extern "C" void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
