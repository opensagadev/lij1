// gameapi/debrisall_unk.c: the checksums, the sound groups, the debris, the terrain and the
// parts, compiled as one unit as in the original (0x54e190..0x579930), like lb1's
// gameapi/debrisall_unk.c. C, not C++: part of terrain.c has the original's code only as C.

// NOLINTBEGIN(bugprone-suspicious-include): the original compiled these pieces as one unit.
#include "../nu2api/gamelib/crc_unk.c"

#include "../nu2api/numusic/sfx_unk.c"

#include "../legogame/game_deb_unk.c"

#include "edtools/edtoolsall_plain_unk.c"

#include "gamelib/terrain.c"

#include "sfx_unk.c"

#include "parts_unk.c"
// NOLINTEND(bugprone-suspicious-include)
