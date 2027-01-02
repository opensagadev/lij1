// gameapi/unk_0060aae0.cpp: ported from lb1.
// gameapi/unk_lb1x0062d7c0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include <new>
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 g_unk00937ec4 = 1;

struct MISSIONDATA_s { // size 0x18 (saga-pc legoapi/world/mission.h)
    i16 find_character;
    i16 level;
    i16 name_id;
    i16 text_id;
    i32 bounty;
    i32 alternate_bounty;
    u16 time;
    i8 index;
    u8 unknown_13[5];
};
struct MISSIONSAVE_s;

typedef struct MISSIONDATA_s MISSIONDATA;

typedef struct MISSIONSAVE_s MISSIONSAVE;

#include "lb1/gameapi/timer_unk.h"

struct MISSIONSYS_s {
    MISSIONDATA *missions;       // mission table
    MISSIONDATA *active_mission; // 0x04 (pointer to the active mission entry)
    TIMER timer;                 // 0x08
    MISSIONSAVE *mission_save;   // 0x18
    u8 count;                    // 0x1c
    u8 state;                    // 0x1d (mission state)
    u8 flags;                    // 0x1e
    u8 character_count;          // 0x1f
    i16 character_ids[8];        // 0x20
};

typedef struct MISSIONSYS_s MISSIONSYS;

#include "lb1/nu2api/nufile/nufpar.h"
#include <string.h>

extern "C" i32 NuFParGetWord(NUFPAR *parser);

extern "C" NUFPAR *NuFParCreate(char *filename);

extern "C" i32 NuFParGetLine(NUFPAR *parser);

extern "C" i32 NuFParGetInt(NUFPAR *parser);

extern "C" void NuFParDestroy(NUFPAR *parser);

extern "C" i32 CharIDFromName(char *name);
struct LEVELDATA_s;

extern "C" LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);

void Unk_0060aab0(char *file);

MISSIONSYS *Missions_Configure(char *file, VARIPTR *buffer_start, VARIPTR *buffer_end, MISSIONSAVE *save) {
    NUFPAR *parser;
    MISSIONSYS temporary;
    MISSIONSYS *destination;
    MISSIONDATA *mission;
    i32 character;
    parser = NuFParCreate(file);
    if (parser == 0) {
        Unk_0060aab0(file);
        return 0;
    }
    memset(&temporary, 0, sizeof(temporary));
    temporary.flags |= 1;
    buffer_start->addr = (buffer_start->addr + 3) & ~3u;
    temporary.missions = (MISSIONDATA *)buffer_start->void_ptr;
    mission = temporary.missions;
    temporary.mission_save = save;
    while (temporary.count < 20 && NuFParGetLine(parser) != 0) {
        NuFParGetWord(parser);
        if (NuStrICmp(parser->word_buf, "party") == 0) {
            while (temporary.character_count < 8 && NuFParGetWord(parser) != 0) {
                character = CharIDFromName(parser->word_buf);
                if (character != -1) {
                    temporary.character_ids[temporary.character_count] = (i16)character;
                    ++temporary.character_count;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "pickups") == 0) {
            if (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "on") == 0) {
                    temporary.flags |= 1;
                } else if (NuStrICmp(parser->word_buf, "off") == 0) {
                    temporary.flags &= 0xfe;
                }
            }
        } else if (NuStrICmp(parser->word_buf, "mission") == 0) {
            mission->find_character = -1;
            mission->level = -1;
            mission->name_id = -1;
            mission->bounty = 100000;
            mission->alternate_bounty = 100000;
            mission->text_id = -1;
            mission->time = 180;
            mission->index = temporary.count;
            while (NuFParGetWord(parser) != 0) {
                if (NuStrICmp(parser->word_buf, "find") == 0) {
                    if (NuFParGetWord(parser) != 0) {
                        mission->find_character = (i16)CharIDFromName(parser->word_buf);
                    }
                } else if (NuStrICmp(parser->word_buf, "in_level") == 0) {
                    if (NuFParGetWord(parser) != 0 && Level_FindByName(parser->word_buf, &character) != 0) {
                        mission->level = (i16)character;
                    }
                } else if (NuStrICmp(parser->word_buf, "time") == 0) {
                    mission->time = (u16)NuFParGetInt(parser);
                    if (mission->time < 3) {
                        mission->time = 3;
                    }
                } else if (NuStrICmp(parser->word_buf, "bounty") == 0) {
                    mission->bounty = NuFParGetInt(parser);
                    mission->alternate_bounty = NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buf, "name_id") == 0) {
                    mission->name_id = (i16)NuFParGetInt(parser);
                } else if (NuStrICmp(parser->word_buf, "text_id") == 0) {
                    mission->text_id = (i16)NuFParGetInt(parser);
                }
            }
            if (mission->find_character != -1 && mission->level != -1) {
                ++temporary.count;
                ++mission;
                buffer_start->addr += sizeof(MISSIONDATA);
            }
        }
    }
    NuFParDestroy(parser);
    if (temporary.count <= 0) {
        return 0;
    }
    buffer_start->addr = (buffer_start->addr + 3) & ~3u;
    destination = (MISSIONSYS *)buffer_start->void_ptr;
    PCByteCopy(destination, &temporary, sizeof(temporary));
    buffer_start->addr = (buffer_start->addr + sizeof(temporary) + 3) & ~3u;
    return destination;
}
