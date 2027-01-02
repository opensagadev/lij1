// legogame/camera.cpp: ported from saga-pc.
#include <new>
#include "legoapi/misc/utilities.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

void CC_variant(struct nufpar_s *);
void CC_security_guard(struct nufpar_s *);
void CC_security_access(struct nufpar_s *);

nufpcomjmp_s g_unk009085e4[5] = {{"variant", CC_variant},
                                 {"security_type", CC_security_guard},
                                 {"security_guard", CC_security_guard},
                                 {"security_access", CC_security_access},
                                 {0}};

i32 GoingForwardsAlongNarrowSock(GAMEOBJECT *object) {
    i32 forwards;
    if (object->player.in_narrow_socket != 0) {
        i32 context;
        u16 heading = object->sock_heading;
        forwards = abs(RotDiff(heading, object->movement_angle)) < 0x4000;
        context = object->player.character_context;
        if (context == CHARACTER_CONTEXT_TURN && object->player.context_timer < object->player.context_duration * (f64)0.8f) {
            forwards = 1 - forwards;
        }
        return forwards;
    }
    return 0;
}

i32 NuStrICmp(const char *a, const char *b);

struct CHARCONFIG_RUNTIME_s {
    u8 gap0[0x1a0 - 0x0];
    i8 variant;
    u8 pad1a1[0x1c8 - 0x1a1];
    u8 security_guard;
    u8 security_access;
};

// The parser state (charconfig_unk.cpp).
struct CCState00628a70 {
    void *character;
    CHARCONFIG_RUNTIME_s *runtime;
};

extern CCState00628a70 g_unk00ace9b8;
extern "C" i32 CharVariant_Find(char *name);

// from lb1 legogame/unk_00418d80.cpp
void Unk_0041a060(void) {
}

// from lb1 legogame/charconfig_batman_unk.cpp
void CC_variant(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        if (NuStrICmp(parser->word_buffer_ptr, "off") == 0) {
            g_unk00ace9b8.runtime->variant = -1;
        } else {
            g_unk00ace9b8.runtime->variant = CharVariant_Find(parser->word_buffer_ptr);
        }
    }
}

extern CCState00628a70 g_unk00ace9b8;
i32 SecurityDoor_FindTypeIX(char *name);

// from lb1 legogame/charconfig_batman_unk.cpp
// keywords "security_guard" and "security_type"
void CC_security_guard(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk00ace9b8.runtime->security_guard = SecurityDoor_FindTypeIX(parser->word_buffer_ptr);
        if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "off") == 0) {
            g_unk00ace9b8.runtime->security_guard = 0xff;
        }
    }
}

extern CCState00628a70 g_unk00ace9b8;

// from lb1 legogame/charconfig_batman_unk.cpp
void CC_security_access(NUFPAR *parser) {
    if (NuFParGetWord(parser) != 0) {
        g_unk00ace9b8.runtime->security_access = SecurityDoor_FindTypeIX(parser->word_buffer_ptr);
        if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buffer_ptr, "off") == 0) {
            g_unk00ace9b8.runtime->security_access = 0xff;
        }
    }
}

extern i32 g_unk00909928;
extern "C" i32 StartupGameFlag1;
extern "C" i32 StartupGameFlag0;
extern i32 g_unk009b5598;

// from lb1 legogame/charconfig_batman_unk.cpp
// Name from the Mac order (after CC_security_access); same shape there.
i32 InitDefaultGame(void) {
    i32 ok = 0;
    if (g_unk00909928 == 0) {
        StartupGameFlag1 = 0;
        g_unk009b5598 = 0;
        ok = 1;
        StartupGameFlag0 = 1;
    }
    return ok;
}
