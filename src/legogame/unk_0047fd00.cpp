// legogame/unk_0047fd00.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/gameapi/gizobstacle_unk.h"
#include "lb1/gameapi/sfx_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
struct GIZFLOW_s;
struct FLOWBOX_s;

struct GIZFLOW_s {
    GIZMOSYS_s *gizmo_sys; // 0x00
};

struct LEVELDATA_slb1x_483_510 {
    char pad0[0x62];
    i16 idx;
};
struct GAMEANIMSET_s;

struct GIZSPECIAL_s {
    u8 pad0[0x20];
    GAMEANIMSET_s *anim_set; // 0x20
};

struct GIZFORCEV {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set;
    u8 pad2c[0xa0 - 0x2c];
    u32 runtime_flags;
};

#include "lb1/nu2api/nufile/nufpar.h"
struct GIZACTIONDEFN_s;

void SetGizActionDefs(GIZACTIONDEFN_s *defs);
extern GIZACTIONDEFN_s g_gizActionDefs;
struct Unklb1x00487280Player;

struct Unklb1x_483_f20ItemTable {
    char pad0[4];
    i32 count;
};

struct GRABBERSYS_s {
    u8 pad0[0x672 - 0x0];
    u8 active;  // 0x672
    u8 visible; // 0x673
};

i32 NuSpecialExistsFn(nuhspecial_s *sp);
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
void Rail_SetRailSpecial(struct EntryList00632630 *list, i32 index, u32 *pos);
void Rail_SetJump(struct List006326a0 *list, i32 index, i32 on);

void GizActions_PlaySfx(GIZFLOW_s *flow, FLOWBOX_s *box, char **params, i32 count) {
    char *name = 0;
    WorldInfo_CurrentlyActive();
    for (i32 i = 0; i < count; i++) {
        char *value = NuStrIStr(params[i], "name");
        if (value != 0) {
            name = value + NuStrLen("name") + 1;
        }
    }
    if (name != 0) {
        i32 id = GetSfxId(name);
        if (id != -1) {
            GameAudio_PlaySfxById(id, 0, 0, 0);
        }
    }
}

void SetGizActionDefsDefault(void) {
    SetGizActionDefs(&g_gizActionDefs);
}

struct GameAnimObjectData {
    u16 flags;       // 0x00
    i16 platform_id; // 0x02
    u32 glow_flags;  // 0x04
};

struct GIZFORCE_s {
    char name[0x10];            // 0x00
    nuvec_s v10;                // 0x10
    nuvec_s position;           // 0x1c
    GAMEANIMSET_s *anim_set;    // 0x28
    u32 special2c[3];           // 0x2c, nuhspecial_s
    GameObject_s *using_object; // 0x38
    i32 reset_word;             // 0x3c
    struct GfGroup *group;      // 0x40
    f32 f44;                    // 0x44
    f32 f48;                    // 0x48
    f32 f4c;                    // 0x4c
    f32 f50;                    // 0x50
    f32 f54;                    // 0x54
    f32 animation_speed;        // 0x58
    f32 start_frame;            // 0x5c
    f32 end_frame;              // 0x60
    f32 f64;                    // 0x64
    f32 f68;                    // 0x68
    f32 f6c;                    // 0x6c
    f32 f70;                    // 0x70
    u32 flags74;                // 0x74
    u8 pad78[0x7c - 0x78];
    u8 b7c; // 0x7c
    u8 b7d; // 0x7d
    u8 b7e; // 0x7e
    u8 pad7f;
    i16 room_id;      // 0x80
    i16 sfx_process;  // 0x82
    i16 sfx_complete; // 0x84
    i16 sfx_return;   // 0x86
    i16 s88;          // 0x88, resolved in PostLoad when flags bit 10 is set
    u16 score;        // 0x8a
    u16 s8c;          // 0x8c
    u16 s8e;          // 0x8e
    nuvec_s v90;      // 0x90
    f32 f9c;          // 0x9c

    union {
        u32 flags; // 0xa0

        struct {
            u32 active : 1;  // bit 0
            u32 visible : 1; // bit 1
            u32 flags_lo : 2;
            u32 bit4 : 1;
            u32 in_stack : 1;
            u32 bit6 : 1;
            u32 on_screen : 1;
            u32 bit8 : 1;
            u32 bit9 : 1;
            u32 bit10 : 1;
            u32 bit11 : 1;
            u32 bit12 : 1;
            u32 bit13 : 1;
            u32 bit14 : 1;
            u32 bit15 : 1;
            u32 bit16 : 1;
            u32 flags_17 : 4;
            u32 being_used : 1; // bit 21
        };
    };
};
struct GfForce;

struct GfGroup {
    GfForce *forces[8]; // 0x00
    f32 height;         // 0x20
    u16 flags24;        // 0x24
    u8 count;           // 0x26
    u8 configured;      // 0x27
};

struct GIZFORCESYS_s {
    GIZFORCE_s *forces; // 0x00
    GIZFORCE_s **p4;    // 0x04
    GIZMO_s **p8;       // 0x08
    u16 max;            // 0x0c
    u16 count;          // 0x0e
    u16 count_visible;  // 0x10
    u16 count_hit_test; // 0x12
    void *pool;         // 0x14
    GfGroup groups[8];  // 0x18
};

typedef struct nufpcomjmp_s {
    char *fn_name;
    void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

#include <string.h>
#include "lb1/legogame/leveldata_unk.h"

struct Unklb1x_486_120View {
    char pad0[0xb8c];
    void *buf;
};

typedef struct GIZFORCEPROGRESS_s {
    u32 a0[4];    // 0x00
    u32 a10[4];   // 0x10
    u32 a20[4];   // 0x20
    u32 a30[4];   // 0x30
    u32 a40[4];   // 0x40
    u32 a50[4];   // 0x50
    u32 a60[4];   // 0x60
    u8 a70[0x40]; // 0x70
} GIZFORCEPROGRESS;

struct SOCK_s {
    u8 pad0[0x184];
};

struct SOCKSYS_s {
    SOCK_s *socks; // 0x00
    i32 count;     // 0x04
};

struct UnkIdData {
    u8 pad0[2];
    u16 id; // 0x02
};

struct UnkIdNode {
    UnkIdNode *next; // 0x00
    u8 pad4[0x24 - 4];
    UnkIdData *data; // 0x24
};

struct UnkIdOwner {
    u8 pad0[0x24];
    UnkIdNode *head; // 0x24
};

struct UnkIdObj {
    u8 pad0[0x28];
    UnkIdOwner *owner; // 0x28
    u8 pad2c[0xa0 - 0x2c];
    u32 flags; // 0xa0
};

struct UnkIdSrc {
    u8 pad0[0x1514 - 0x0];
    u16 id; // 0x1514
};

struct Unk00487280Cam {
    char pad0[0x7c];
    u8 flags;
};

struct Unklb1x00487280World {
    char pad0[0x130];
    Unk00487280Cam *cam;
};

struct Unklb1x00487280Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0xb64 - 0x1fd];
    i32 b64;
    char padb68[4];
    f32 b6c;
    char padb70[0xb82 - 0xb70];
    u8 b82;
};

struct Unk00485020Node {
    Unk00485020Node *next;
    char special[4];
};

struct Unk00485020Inner {
    char pad0[0x24];
    Unk00485020Node *list;
};

struct Unk00485020Obj {
    char pad0[0x28];
    Unk00485020Inner *inner;
};

struct GizForceAnimData {
    u8 flags; // 0x00
    u8 pad1;
    i16 platform_id; // 0x02
};
struct nuvec_s;

struct GfForce {
    u8 pad0[0x28];
    GAMEANIMSET_s *anim_set; // 0x28
    u8 pad2c[0x40 - 0x2c];
    GfGroup *group; // 0x40
    u8 pad44[0xa0 - 0x44];
    u32 flags; // 0xa0
};

struct Unk4855a0View {
    char pad0[0x9db];
    char f9db;
    char pad9dc[0x1618 - 0x9dc];
    void *f1618;
};

struct Sub004875b0 {
    char pad0[0x18];
    i32 state;
};

struct Giz00485520 {
    char pad0[0x28];
    Sub004875b0 *sub;
    char pad1[0x4c - 0x2c];
    f32 f4c;
    char pad2[0x74 - 0x50];
    u32 f74;
    char pad3[0xa0 - 0x78];
    u32 fa0;
};

struct Unklb1x_487_ca0Pad {
    nupad_s *pad;
};

struct Unklb1x_487_ca0Player {
    char pad0[0x1fc];
    u8 flags;
    char pad1fd[0x112c - 0x1fd];
    Unklb1x_487_ca0Pad *pads;
};

struct GizForceBoltOwner {
    u8 pad0[0x24c];
    i8 player_index; // 0x24c
};

struct GizForceBolt {
    u8 pad0[0x4 - 0x0];
    GizForceBoltOwner *owner; // 0x04
    u8 pad8[0x88 - 0x8];
    nuvec_s position; // 0x88
    u8 pad94[0xac - 0x94];
    nuvec_s direction; // 0xac
    u8 padb8[0x100 - 0xb8];
    u16 hit_platform; // 0x100
    u8 pad102[0x107 - 0x102];
    u8 type_id; // 0x107
};

struct GizForceHitSys {
    u8 pad0[8];
    GIZMO_s **gizmos; // 0x08
    u8 padc[0x12 - 0xc];
    u16 count; // 0x12
};

struct GizForceBoltSys {
    u8 pad0[0x8 - 0x0];
    void (*stop_targeting)(GameObject_s *object, nuvec_s *points, i32 a);
};

typedef nuvec_s NUVEC;

struct GizForceBoltType {
    u8 pad0[0x58];
    u64 flags; // 0x58
    u8 pad60[4];
    f32 near_dist2; // 0x64
    f32 mid_dist2;  // 0x68
    u16 near_angle; // 0x6c
    u16 mid_angle;  // 0x6e
    u16 far_angle;  // 0x70
};

struct GizForceSetRef {
    u8 pad0[0x10];
    GizForceHitSys *sys; // 0x10
};

struct GizForceDebrisSys {
    u8 pad0[8];

    struct {
        i32 effect; // 0x00
        u8 pad4[0x14 - 4];
    } *entries; // 0x08
};

struct Unklb1x_489_c60Target {
    GIZFORCE_s *force;        // 0x00
    GAMEANIMOBJ_s *animation; // 0x04
    f32 distance;             // 0x08
    i32 index;                // 0x0c
};

struct Unklb1x_489_c60Los {
    u32 clear_bits[12]; // 0x00
    u32 queried_at[1];  // 0x30
};

struct Unk489c60CharData {
    u8 pad0[4];
    u8 flags; // 0x04
};

struct Unklb1x_489_c60Object {
    u8 pad0[0x54];
    Unk489c60CharData *character_data; // 0x54
    u8 pad58[0x5a - 0x58];
    u16 facing_angle; // 0x5a
    u8 pad5c[0x80 - 0x5c];
    nuvec_s collision_position; // 0x80
    u8 pad8c[0x1fc - 0x8c];
    u8 flags1fc; // 0x1fc
    u8 pad1fd[0xb8c - 0x1fd];
    Unklb1x_489_c60Los *los; // 0xb8c
    u8 padb90[0x1618 - 0xb90];
    GIZFORCE_s *gizforce_target; // 0x1618
    u8 pad161c[0x1624 - 0x161c];
    GAMEANIMOBJ_s *gizforce_target_object; // 0x1624
};

struct Unklb1x_489_c60Pool {
    u8 pad0[8];
    GAMEANIMOBJ_s *objects; // 0x08
};

struct GIZBOMBGEN_s {                    // size 0x2c
    char name[16];                       // 0x00
    NUVEC position;                      // 0x10
    struct gameanimset_s *anim_set;      // 0x1c
    i32 interval;                        // 0x20
    struct gameobject_s *generated_bomb; // 0x24
    i16 unknown_28;                      // 0x28

    union { // size 0x2
        u16 flags;

        struct {                     // size 0x2
            u16 active : 1;          // 0x2a:0
            u16 visible : 1;         // 0x2a:1
            u16 reserved_flags : 14; // 0x2a:2
        };
    }; // 0x2a
};

typedef struct GIZBOMBGEN_s GIZBOMBGEN_s;

/* The record of the gizmo's type, one member per type. */
typedef struct gizmo_s { // size 0x8

    union { // size 0x4
        void *object;
        struct attracto_s *attracto;
        struct security_door_record_s *security_door;
        struct techno_s *techno;
        struct HATMACHINE *hat_machine;
        struct SIGNAL_s *signal;
        struct SHARD_s *shard;
        struct GIZBOMBGEN_s *bomb_generator;
        struct LEDGE_s *ledge;
        struct zipup_s *zipup;
        struct TIGHTROPE_s *tightrope;
        struct GIZMO_LEVER *lever;
        struct panel_movement_s *panel;
        struct gizforce_s *force;
        struct gizobstacle_s *obstacle;
        struct GIZBUILDIT *buildit;
        struct level_script_process_s *script_process;
        struct GIZMOBLOWUP *blowup;
        struct GIZTURRET_s *turret;
        struct GIZSPINNER_s *spinner;
        struct GIZSPECIAL_s *special;
        struct gizrandom_s *random;
        struct GIZMOPICKUP *pickup;
        struct giztimer_s *timer;
        struct gizaimessage_s *message;
        struct carry_plug_s *plug;
        struct GRAPPLE_MOTION *grapple;
        struct TUBE *tube;
        struct pushblock_s *push_block;
        struct NUPORTAL *portal;
        struct TELEPORT_CONFIG *teleport;
        struct minicut_s *minicut;
    }; // 0x0

    i16 user_index; // 0x4
    u8 type_id;     // 0x6
    u8 unknown_07;  // 0x7
} GIZMO;

struct NUGSCN_s;
struct nudisplay_special_s;
struct gameobject_s;
struct GIZFORCEANIMDATA_s;
struct GIZBUILDITANIMDATA_s;
struct nuinstanim_s;
extern "C" void EdFileRead(void *buffer, i32 length);

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" void EdFileReadNuVec(NUVEC *out);

extern "C" char EdFileReadChar(void);

struct nuhspecial_s_47fe00 {                     // size 0xc
    struct NUGSCN_s *scene;                      // 0x0
    numtx_s *special;                            // 0x4
    struct nudisplay_special_s *display_special; // 0x8
};

typedef struct gameanimsys_s GAMEANIMSYS_47fe00;

typedef struct gameanimset_s GAMEANIMSET_47fe00;

typedef struct gameanimobjpool_s GAMEANIMOBJPOOL_47fe00;

typedef struct gameanimobj_s GAMEANIMOBJ_47fe00;

struct gameanimobj_s {                // size 0x28
    GAMEANIMOBJ_47fe00 *next;         // 0x00
    nuhspecial_s_47fe00 special;      // 0x04
    nuinstanim_s *instance_animation; // 0x10
    void *animation;                  // 0x14
    f32 start_frame;                  // 0x18
    f32 end_frame;                    // 0x1c

    union { // size 0x4

        struct {               // size 0x4
            u8 flags;          // 0x20
            u8 reserved_21[3]; // 0x21
        };

        u32 serialized_flags;
    }; // 0x20

    /* The owning gizmo type's data for this object. */
    union { // size 0x4
        void *object_data;
        struct GIZFORCEANIMDATA_s *force_data;
        struct GIZBUILDITANIMDATA_s *buildit_data;
        struct TURRET_ANIM_DATA *turret_data;
    }; // 0x24
};

struct gameanimobjpool_s {            // size 0x14
    u16 object_data_size;             // 0x00
    u16 active_count;                 // 0x02
    u16 capacity;                     // 0x04
    u16 unknown_06;                   // 0x06
    GAMEANIMOBJ_47fe00 *objects;      // 0x08
    GAMEANIMOBJ_47fe00 *free_objects; // 0x0c
    void *object_data;                // 0x10
};

struct gameanimset_s {        // size 0x1c
    NULISTLNK links;          // 0x00
    u8 object_count;          // 0x08
    u8 animated_object_count; // 0x09

    union { // size 0x2
        u16 flags;

        struct {                    // size 0x2
            u16 playing : 1;        // 0x0a:0
            u16 stopped : 1;        // 0x0a:1
            u16 in_active_list : 1; // 0x0a:2
            u16 unused : 13;        // 0x0a:3
        };
    }; // 0x0a

    i32 state;                           // 0x0c
    GAMEANIMOBJPOOL_47fe00 *object_pool; // 0x10
    GAMEANIMSYS_47fe00 *system;          // 0x14
    GAMEANIMOBJ_47fe00 *objects;         // 0x18
};

struct gameanimsys_s {         // size 0x10
    NULISTHDR active_sets;     // 0x0
    i32 set_count;             // 0x8
    GAMEANIMSET_47fe00 **sets; // 0xc
};

extern "C" i32 GizmoFileReadGameAnimSet(GAMEANIMSET_47fe00 *, void *, void (*)(GAMEANIMOBJ_47fe00 *, u8), u8, char *, char *);

struct GIZBOMBGENSYS_s {                  // size 0x14
    struct GIZBOMBGEN_s *bomb_generators; // 0x00
    u16 count;                            // 0x04
    u16 capacity;                         // 0x06
    void *anim_object_pool;               // 0x08

    union { // size 0x2
        i16 flags;

        struct {                         // size 0x2
            i16 reset : 1;               // 0x0c:0
            i16 reset_saved : 1;         // 0x0c:1
            i16 reset_flags_unused : 14; // 0x0c:2
        };
    }; // 0x0c

    u16 unknown_0e; // 0x0e
    void *progress; // 0x10
};

enum { GIZBOMBGEN_FLAG_ACTIVE = 1 };

enum { GIZBOMBGEN_FLAG_VISIBLE = 2 };

void Unk_0047fdc0(void) {
}

// from saga-pc legogame/gizbombgen.cpp
extern "C" i32 GizBombGens_Load(void *world_ptr, void *system_ptr) {
    const u8 version = (u8)(EdFileReadChar());
    GIZBOMBGENSYS_s *system = (GIZBOMBGENSYS_s *)system_ptr;
    system->count = (u16)(EdFileReadShort());
    if (system->count != 0) {
        GIZBOMBGEN_s *bomb_generator = system->bomb_generators;
        i32 index;
        for (index = 0; index < system->count; ++index, ++bomb_generator) {
            EdFileRead(bomb_generator->name, sizeof(bomb_generator->name));
            EdFileReadNuVec(&bomb_generator->position);
            bomb_generator->interval = EdFileReadInt();
            bomb_generator->flags |= GIZBOMBGEN_FLAG_ACTIVE | GIZBOMBGEN_FLAG_VISIBLE;
            GizmoFileReadGameAnimSet(bomb_generator->anim_set, world_ptr, NULL, version, (char *)("BombGenerator"), bomb_generator->name);
        }
    }
    return 1;
}

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" GAMEANIMOBJPOOL *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *end, i32 object_data_size, i32 capacity);
extern "C" GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end, GAMEANIMOBJPOOL_s *pool, GAMEANIMSYS_s *sys);

// from lb1 legogame/unk_00485150.cpp
void *GizBombGens_ReserveBufferSpace(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    GIZBOMBGENSYS_s *system = (GIZBOMBGENSYS_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, sizeof(GIZBOMBGENSYS_s));
    system->capacity = world->current_level->max_bombgens;
    system->bomb_generators = (GIZBOMBGEN_s *)GameBufferAlloc(&world->buf104, &world->bufEnd108, system->capacity * sizeof(GIZBOMBGEN_s));
    system->anim_object_pool =
        (void *)GameAnimSet_CreateObjectPool(&world->buf104, &world->bufEnd108, 0, (u16)world->current_level->max_bombgen_objects);
    for (i32 i = 0; i < system->capacity; i++) {
        system->bomb_generators[i].anim_set = (gameanimset_s *)(GameAnimSet_Create(
            &world->buf104, &world->bufEnd108, (GAMEANIMOBJPOOL_s *)system->anim_object_pool, world->game_anim_sys));
    }
    world->giz_bombgen_sys = system;
    return system;
}

extern "C" void GizmoBombGen_Activate(GIZMO *gizmo, i32 active) {
    GIZBOMBGEN_s *generator;
    if (gizmo != NULL) {
        generator = (GIZBOMBGEN_s *)gizmo->object;
        generator->active = active != 0;
    }
}
