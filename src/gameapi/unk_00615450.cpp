// gameapi/unk_00615450.cpp: ported from lb1.
#include <new>
#include "lb1/gameapi/gameapi_types.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"
#include "lb1/nu2api/numath/nutrig_unk.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "lb1/nu2api/numath/numtx_inline_unk.h"
#include "lb1/gameapi/fade_unk.h"
#include "lb1/nu2api/nu3d/pc/pc_types.h"
#include "lb1/gameapi/timer_unk.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nu3d/nuspecial.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 g_unk00938604 = 0.15f;
f32 g_unk00938608 = -0.2f;
f32 g_unk0093860c = 0.6f;
f32 g_unk00938610 = 0.16f;
f32 g_unk00938614 = -0.5f;

// TCS layout, from saga-pc legoapi/menus/screens/store.h

// TCS layout, from saga-pc legoapi/items/base/collection.h
struct COLLECTION_s {       // size 0x18
    struct COLLECTID *list; // 0x00
    u16 count_x;            // 0x04
    u16 count_y;            // 0x06
    void *unknown_8;        // 0x08
    void *field_c;          // 0x0c
    f32 unknown_10;         // 0x10

    union {
        f32 unknown_14;

        struct {
            u8 pad14_16[0x2];
            u8 flags;
        };
    }; // 0x14
};

struct CollectEntry_s {
    i16 id;
    char pad2[0x1c - 2];
};

struct GCDataView_s {
    char pad0[0xf0];
    u32 flags; // 0xf0
    char padf4[0x13c - 0xf4];
    u32 f13c;
    char pad140[0x16a - 0x140];
    i16 s16a;
    u8 pad16c[0x1cc - 0x16c];
};

static CollectEntry_s *g_unk00ad1744;
extern GCDataView_s *GCDataList;

struct CDATA48_s {
    u8 pad0[4];
    u32 model_flags; // 0x04
    u8 pad8[0x48 - 8];
};

extern "C" CDATA48_s *CDataList;

f32 Unk_InlineUser_00614d80(i32 angle) {
    return NuSinApprox(angle);
}

// from lb1 gameapi/unk_0063feb0.cpp
i32 InCollectList_Index(i32 id, CollectEntry_s *list, i32 count) {
    if (id == -1) {
        return -1;
    }
    if (list && list != g_unk00ad1744) {
        for (i32 i = 0; i < count; i++) {
            if (list[i].id == id) {
                return i;
            }
        }
        return -1;
    }
    if (!g_unk00ad1744) {
        return -1;
    }
    return ((GCDataView_s *)GCDataList)[id].s16a;
}

struct nufpcomjump_s;

struct nufpar_s {
    char *file_buf;             // 0x00
    int file_handle;            // 0x04
    char file_name[0x100];      // 0x08
    char line_buf_store[0x402]; // 0x108
    char word_buf_store[0x402]; // 0x50a
    char *line_buf;             // 0x90c
    char *word_buf;             // 0x910
    int line_buf_size;          // 0x914
    int word_buf_size;          // 0x918
    int line_num;               // 0x91c
    int line_pos;               // 0x920
    int char_pos;               // 0x924
    int buf_start;              // 0x928
    int buf_end;                // 0x92c

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    int size;        // 0x974
    char is_utf16;   // 0x978
    char is_utf8;    // 0x979
    u8 pad97a[0x97c - 0x97a];
    void *separator_list;   // 0x97c
    void *separator_tokens; // 0x980
};
typedef struct nufpar_s NUFPAR;
NUFPAR *NuFParCreate(char *filename);
void Unk_00614d70(void);
extern i32 g_unk00ad1748;
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuStrICmp(const char *a, const char *b);
i32 CharIDFromName(char *name);
struct AREADATA_s;
AREADATA_s *Area_FindByName(char *name, i32 *indexDest);
i32 NuFParGetInt(NUFPAR *parser);
i32 NuStrLen(const char *str);
extern "C" i32 NuStrCpy(char *dst, const char *src);
void NuStrUpr(char *dst, const char *src);
void NuFParDestroy(NUFPAR *parser);

// from lb1 gameapi/unk_0063fe80.cpp
void Collection_Configure(char *file, VARIPTR *buffer, VARIPTR *end) {
    NUFPAR *parser = NuFParCreate(file);
    COLLECTID *entry;
    i32 area;
    if (parser == 0) {
        ((void (*)(char *, ...))Unk_00614d70)(file);
        return;
    }

    entry = (COLLECTID *)((buffer->addr + 3) & ~3u);
    buffer->void_ptr = entry;
    g_unk00ad1744 = (CollectEntry_s *)entry;
    g_unk00ad1740 = 0;
    g_unk00ad1748 = 0;

    while (NuFParGetLine(parser) != 0) {
        if (NuFParGetWord(parser) == 0 || NuStrICmp(parser->word_buf, "collect") != 0 || NuFParGetWord(parser) == 0) {
            continue;
        }
        entry->id = (i16)CharIDFromName(parser->word_buf);
        if (entry->id == -1) {
            continue;
        }
        if (InCollectList_Index(entry->id, g_unk00ad1744, g_unk00ad1740) != -1) {
            ((void (*)(char *, ...))Unk_00614d70)(file, parser->word_buf);
            continue;
        }

        entry->type = 0;
        entry->area_index = 0xff;
        entry->can_buy = 0;
        entry->price = 0;
        entry->gold_bricks = 0;
        entry->counts_towards_completion = 0;
        entry->cheat_code[0] = '\0';

        while (NuFParGetWord(parser) != 0) {
            if (NuStrICmp(parser->word_buf, "story") == 0) {
                entry->type = 1;
            } else if (NuStrICmp(parser->word_buf, "area_complete") == 0) {
                if (NuFParGetWord(parser) != 0 && Area_FindByName(parser->word_buf, &area) != 0) {
                    entry->type = 2;
                    entry->area_index = (u8)area;
                }
            } else if (NuStrICmp(parser->word_buf, "supercounter_complete") == 0) {
                entry->type = 0x8;
                entry->area_index = (u8)NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "all_episodes_complete") == 0) {
                entry->type = 3;
            } else if (NuStrICmp(parser->word_buf, "100_percent") == 0) {
                entry->type = 7;
            } else if (NuStrICmp(parser->word_buf, "gold_bricks") == 0) {
                entry->type = 0x6;
                entry->gold_bricks = (u16)abs(NuFParGetInt(parser));
            } else if (NuStrICmp(parser->word_buf, "all_minikits_complete") == 0) {
                entry->type = 4;
            } else if (NuStrICmp(parser->word_buf, "minikit") == 0) {
                entry->type = 5;
            } else if (NuStrICmp(parser->word_buf, "buy_in_shop") == 0) {
                entry->can_buy = 1;
                entry->price = NuFParGetInt(parser);
            } else if (NuStrICmp(parser->word_buf, "cheat_code") == 0) {
                if (NuFParGetWord(parser) != 0 && NuStrLen(parser->word_buf) == 6) {
                    NuStrCpy(entry->cheat_code, parser->word_buf);
                    NuStrUpr(entry->cheat_code, entry->cheat_code);
                }
            }
        }
        if ((entry->type != 0 || entry->can_buy != 0) && entry->type != 0x7) {
            entry->counts_towards_completion = 1;
            ++g_unk00ad1748;
        }
        ++entry;
        ++g_unk00ad1740;
    }
    NuFParDestroy(parser);
    if (g_unk00ad1740 > 0) {
        buffer->void_ptr = entry;
    } else {
        g_unk00ad1744 = (CollectEntry_s *)0;
        ((void (*)(char *, ...))Unk_00614d70)(file);
    }
}

extern i32 g_unk00ad1740;

// from lb1 gameapi/unk_0063fe80.cpp
void Collection_Init(void *a, void *b, COLLECTION_s *c, u16 count, f32 f) {
    i32 i;
    i32 n;
    c->unknown_10 = f;
    c->list = (COLLECTID *)g_unk00ad1744;
    c->count_x = count;
    c->field_c = (char *)a;
    n = g_unk00ad1740;
    c->unknown_8 = b;
    c->count_y = n;
    for (i = 0; i < c->count_y; i++) {
        GCDataList[c->list[i].id].s16a = i;
    }
}

struct CollectCharList {
    u8 pad0[0x20];
    CDATA48_s *data; // 0x20
};

extern "C" CollectCharList *apicharsys;
extern "C" i32 CHARCOUNT;
extern i32 g_unk00ad1740;

void FUN_00615280(char *name, void *list, COLLECTION_s *collection, i32 model_flags, i32 exclude_flags, i32 character_flags, i32 shop_only,
                  i32 count, VARIPTR *buffer, VARIPTR *end, i32 all, f32 f) {
    i32 i;
    collection->list = (COLLECTID *)((buffer->addr + 3) & ~3);
    collection->count_x = count;
    collection->unknown_10 = f;
    collection->count_y = 0;
    collection->field_c = name;
    collection->unknown_8 = list;
    if (all == 0) {
        i32 total = g_unk00ad1740;
        for (i = 0; i < total; i++) {
            COLLECTID *entry = &((COLLECTID *)g_unk00ad1744)[i];
            i32 id = entry->id;
            if ((exclude_flags == 0 || (apicharsys->data[id].model_flags & exclude_flags) == 0) &&
                (shop_only == 0 || ((u8 *)entry)[8] != 0) &&
                (character_flags == 0 || (GCDataList[id].flags & character_flags) == character_flags) &&
                (model_flags == 0 || (CDataList[id].model_flags & model_flags) == model_flags)) {
                collection->list[collection->count_y] = *entry;
                collection->count_y++;
            }
        }
    } else {
        for (i = 0; i < CHARCOUNT; i++) {
            if ((exclude_flags == 0 || (apicharsys->data[i].model_flags & exclude_flags) == 0) &&
                (character_flags == 0 || (GCDataList[i].flags & character_flags) == character_flags) &&
                (model_flags == 0 || (CDataList[i].model_flags & model_flags) == model_flags)) {
                memset(&collection->list[collection->count_y], 0, sizeof(COLLECTID));
                collection->list[collection->count_y].id = i;
                collection->count_y++;
            }
        }
    }
    buffer->void_ptr = &collection->list[collection->count_y];
}

// from saga-pc legoapi/collection.cpp
void Collection_GetPos(COLLECTION_s *collection, i32 id, float *x, float *y) {
    i32 i;

    for (i = 0; i < collection->count_y; i++) {
        if (collection->list[i].id == id) {
            *x = ((float *)&collection->list[i].cheat_code[8])[0];
            *y = ((float *)&collection->list[i].cheat_code[8])[1];
            return;
        }
    }
}

extern AREASAVE_s *Game_AreaSave;

i32 AreaFromMiniKitID(i32 minikitId);

struct STATUSCOLLECT_s;
struct SUPERCOUNTER;
extern "C" STATUSCOLLECT_s *CustomiserCompletionSave;
extern SUPERCOUNTER *g_unk00aab334;
extern u32 *g_unk00aab378;
extern i32 g_unk00aab37c;
i32 Episodes_CountComplete(void);
extern "C" i32 Game_100PercentComplete(void);
i32 HaveAllMiniKits(AREASAVE_s *save);

COLLECTID *CollectIDUnlocked(i32 id) {
    i32 index = InCollectList_Index(id, g_unk00ad1744, g_unk00ad1740);
    if (index == -1) {
        return 0;
    }
    i32 unlocked = 1;
    if (Game_CharacterSave == 0 || (Game_CharacterSave[id] & 2) == 0) {
        COLLECTID *entry = &((COLLECTID *)g_unk00ad1744)[index];
        i32 number;
        switch (entry->type) {
            case 0:
                break;
            case 2:
                number = (i8)entry->area_index;
                unlocked = 0;
                if (number != -1 && Game_AreaSave[number].area_complete != 0) {
                    unlocked = 1;
                }
                break;
            case 8:
                number = (i8)entry->area_index;
                if (g_unk00aab334 != 0 && g_unk00aab378 != 0 && number < g_unk00aab37c) {
                    unlocked = ((u8 *)&g_unk00aab378[number])[2] & 1;
                }
                break;
            case 3:
                if (Episodes_CountComplete() != EPISODECOUNT) {
                    unlocked = 0;
                }
                break;
            case 6:
                unlocked = 0;
                if (CustomiserCompletionSave != 0 && ((u8 *)CustomiserCompletionSave)[2] >= entry->gold_bricks) {
                    unlocked = 1;
                }
                break;
            case 7:
                unlocked = Game_100PercentComplete();
                break;
            case 4:
                unlocked = HaveAllMiniKits(Game_AreaSave);
                break;
            default:
                unlocked = 0;
                break;
        }
    }
    return unlocked ? &((COLLECTID *)g_unk00ad1744)[index] : 0;
}

static inline i32 Unk_InList(i32 id) {
    if (id == -1 || g_unk00ad1744 == 0) {
        return -1;
    }
    return GCDataList[id].s16a;
}

extern "C" i32 Collection_Got(i32 id) {
    i32 result;
    i32 area;
    if ((CDataList[id].model_flags & 0x4000000) && (area = AreaFromMiniKitID(id)) != -1) {
        if (Game_AreaSave == 0 || Game_AreaSave[area].minikit_complete == 0) {
            return 0;
        }
        result = 2;
    } else {
        if (Game_CharacterSave != 0 && (Game_CharacterSave[id] & 1) == 0) {
            return 0;
        }
        result = 1;
    }
    if (Unk_InList(id) == -1) {
        return 0;
    }
    return result;
}

extern CollectEntry_s *g_unk00ad1744;
extern i32 g_unk00ad1740;

// from lb1 gameapi/unk_0063feb0.cpp
i32 FUN_00615650(i32 a, u32 mask) {
    if (g_unk00ad1744 == 0) {
        return 0;
    }
    for (i32 i = 0; i < g_unk00ad1740; i++) {
        i32 id = *(i16 *)((char *)g_unk00ad1744 + i * 0x1c);
        if (a == -1 || *((i8 *)(GCDataView_s *)GCDataList + id * 0x1cc + 0x1a0) == a) {
            if (mask == 0 || (*(u32 *)((char *)(CDATA48_s *)CDataList + id * 0x48 + 4) & mask) == mask) {
                if (Collection_Got(id) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

#define INLIST006408D0(id) ((id) == -1 || g_unk00ad1744 == 0 ? -1 : ((GCDataView_s *)GCDataList)[id].s16a)

// from lb1 gameapi/unk_0063feb0.cpp
extern "C" i32 AddToCollection(i32 id) {
    if (id > 0 && id < CHARCOUNT && INLIST006408D0(id) != -1 && Collection_Got(id) == 0) {
        if (Game_CharacterSave != 0) {
            Game_CharacterSave[id] |= 2;
            Game_CharacterSave[id] |= 1;
        }
        return 1;
    }
    return 0;
}

extern "C" i32 AddToCollection(i32);

// from saga-pc legoapi/collection.cpp
extern "C" void CollectAllCharacters(i32 only_story) {
    i32 i;

    for (i = 0; i < g_unk00ad1740; i++) {
        if (only_story == 0 || ((COLLECTID *)g_unk00ad1744)[i].type == 1) {
            AddToCollection(((COLLECTID *)g_unk00ad1744)[i].id);
        }
    }
}

struct Unk6157a0List {
    char *entries;
    char pad4[2];
    u16 count;
};

i32 FUN_006157a0(Unk6157a0List *list, u32 mask, u32 value, i16 *out, i32 *first, i32 *second, i32 unused) {
    i32 n = 0;
    if (first != NULL) {
        *first = -1;
    }
    if (second != NULL) {
        *second = -1;
    }
    for (i32 i = 0; i < list->count; i++) {
        i32 id = *(i16 *)(list->entries + i * 0x1c);
        if ((*(u32 *)((char *)CDataList + id * 0x48 + 4) & mask) == value && Collection_Got(id) != 0) {
            if (out != NULL) {
                out[n] = (i16)id;
            }
            n++;
            if (first != NULL) {
                if (*first == -1) {
                    *first = id;
                } else if (second != NULL && *second == -1) {
                    *second = id;
                }
            }
        }
    }
    if (out != NULL) {
        out[n] = -1;
    }
    return n;
}

struct Unk00640b80Collection {
    COLLECTID *list;
    u16 columns; // 0x04
    u16 count;   // 0x06
    u8 pad8[0x14 - 0x8];
    u16 layout_count; // 0x14
};

extern f32 g_unk00965954;
extern f32 g_unk00965958;
extern f32 g_unk00965960;
extern i32 g_unk00ad0bfc;

// Starts with the FADEINFO_s handed to every fade.
struct FadeSystem : FADEINFO_s {
    void Init();
    void Update();
    void Draw();
    void SetStage(char stage);
    i32 AddFade(FadeBase *fade);
    i32 SetFade(FADETYPE const &type, u32 frames);

    FadeBase *fades[7]; // 0x14
    i32 current;        // 0x30
    i32 i34;            // 0x34
};

extern FadeSystem FadeSys;
struct OPTIONSSAVE_s;
extern OPTIONSSAVE_s *Game_OptionsSave;

struct PC_DEVICE_BACKEND {
    f32 GetActiveAspect();
};

extern CD3DCoreGrab g_d3dCoreGrab;
extern void *g_unk00ad0c00;
extern i32 g_unk009631a8;
i32 InModelList(APICHARACTERMODELLIST_s *list, i32 id, i32 *out_index);
extern i32 g_unk009631b0;
extern i32 g_unk009631ac;
extern struct TIMER_s g_unk00a90c38;
struct Unk_GameObject1144;
void FUN_0061f8f0(i32 id, Unk_GameObject1144 *name, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b,
                  i32 draw_icon, nuhspecial_s *special);

extern i32 g_unk00ad174c;
extern void (*g_unk00ad1750)(i16 *ids);
extern i32 g_unk009361e8;
extern i32 g_unk009361ec;
extern i32 g_unk009361f0;
void DrawCharIcon(i32 id, f32 x, f32 y, f32 z, f32 scale, i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);

// from lb1 gameapi/unk_0063fe80.cpp
void Collection_Draw(Unk00640b80Collection *collection, f32 x, f32 y, f32 scale, APICHARACTERMODELLIST_s *models, f32 alpha,
                     i32 hide_selected) {
    f32 dx = g_unk00938604 * scale;
    f32 dy = g_unk00938608 * scale;
    f32 size = g_unk00938610 * scale;
    i32 saved = g_unk00ad174c;
    g_unk00ad174c = 0;
    if (collection->list == NULL || FadeSys.fade > 0.0f) {
        return;
    }
    i32 count = collection->count;
    i32 columns = collection->columns;
    if (columns <= 0 || count <= 0) {
        return;
    }
    i32 rows = count / columns + 1;
    if (Game_OptionsSave != 0 && ((char *)Game_OptionsSave)[0xb] != 0) {
        dx = (f32)(1.3333333730697632 / (*(PC_DEVICE_BACKEND *)&g_d3dCoreGrab).GetActiveAspect() * dx);
        size = (f32)(size * .875);
    }
    i32 found = 0;
    i32 selected_x[2];
    i32 selected_y[2];
    selected_x[0] = selected_x[1] = -1;
    selected_y[0] = selected_y[1] = -1;
    if (models != 0 && g_unk00ad1750 != NULL) {
        i16 ids[2] = {-1, -1};
        g_unk00ad1750(ids);
        if (ids[0] != -1 || ids[1] != -1) {
            for (i32 row = 0; row < rows; ++row) {
                for (i32 col = 0; col < columns; ++col) {
                    if (found != 2 && row * columns + col < count) {
                        i16 id = collection->list[row * columns + col].id;
                        if (id == ids[0] || id == ids[1]) {
                            selected_x[found] = col;
                            selected_y[found] = row;
                            ++found;
                        }
                    }
                }
            }
        }
    }
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    f32 py = (f32)(y - (rows - 1) * dy * .5);
    f32 first_x = (f32)(x - (columns - 1) * dx * .5);
    for (i32 row = 0; row < rows; ++row, py += dy) {
        f32 px = first_x;
        for (i32 col = 0; col < columns; ++col, px += dx) {
            i32 index = row * columns + col;
            if (index < count) {
                i32 id = collection->list[index].id;
                collection->list[index].grid_x = px;
                collection->list[index].grid_y = py;
                if (!(alpha <= 0.0f)) {
                    i32 frame = g_unk009361e8;
                    f32 opacity = 1.0f;
                    i32 model_index;
                    if (models != 0 && InModelList(models, id, &model_index) != 0) {
                        if (hide_selected != 0) {
                            continue;
                        }
                        i32 other_model = 0;
                        if (model_index == 0) {
                            frame = g_unk009361f0;
                        } else if (model_index == 1) {
                            frame = g_unk009361ec;
                        } else {
                            other_model = 1;
                        }
                        if (other_model != 0) {
                            opacity = .25f;
                        } else {
                            opacity = (f32)(NuSinApprox((i32)(g_unk00a90c38.time_elapsed_mod_seconds * 65536.0)) * .125 + .375);
                        }
                    }
                    if (Collection_Got(id) == 0 || saved != 0) {
                        opacity = (f32)(opacity * .25);
                        id = -1;
                    }
                    opacity *= alpha;
                    if (opacity > 0.0f) {
                        u32 neighbours = 0;
                        for (i32 i = 0; i < 2; ++i) {
                            if (selected_x[i] != -1 && selected_y[i] != -1) {
                                if (col == selected_x[i] && (row == selected_y[i] - 1 || row == selected_y[i] + 1)) {
                                    neighbours |= 1;
                                } else if (row == selected_y[i] && (col == selected_x[i] - 1 || col == selected_x[i] + 1)) {
                                    neighbours |= 1;
                                } else if ((col == selected_x[i] - 1 && row == selected_y[i] - 1) ||
                                           (col == selected_x[i] - 1 && row == selected_y[i] + 1) ||
                                           (col == selected_x[i] + 1 && row == selected_y[i] - 1) ||
                                           (col == selected_x[i] + 1 && row == selected_y[i] + 1)) {
                                    neighbours |= 2;
                                } else if (col == selected_x[i] && (row == selected_y[i] - 2 || row == selected_y[i] + 2)) {
                                    neighbours |= 4;
                                } else if (row == selected_y[i] && (col == selected_x[i] - 2 || col == selected_x[i] + 2)) {
                                    neighbours |= 4;
                                }
                            }
                        }
                        if ((neighbours & 1) != 0) {
                            opacity = (f32)(opacity * .3330000042915344);
                        } else if ((neighbours & 2) != 0) {
                            opacity = (f32)(opacity * .5);
                        } else if ((neighbours & 4) != 0) {
                            opacity = (f32)(opacity * .6660000085830688);
                        }
                        DrawCharIcon(id, px, py, .002f, size, frame, opacity, opacity, 1, 0);
                    }
                }
            }
        }
    }
}

typedef struct GIZMOPICKUP { // size 0x2c
    char name[8];            // 0x00
    NUVEC position;          // 0x08

    union { // size 0x2
        u8 type_flags[2];

        struct {             // size 0x2
            u8 type_code;    // 0x14
            u8 config_flags; // 0x15
        };
    }; // 0x14

    u8 model_variant; // 0x16

    union { // size 0x1
        u8 flags;

        struct {                         // size 0x1
            u8 state_active : 1;         // 0x17:0
            u8 state_enabled : 1;        // 0x17:1
            u8 state_visible : 1;        // 0x17:2
            u8 state_collected : 1;      // 0x17:3
            u8 state_drawn : 1;          // 0x17:4
            u8 state_draw_visible : 1;   // 0x17:5
            u8 state_alternate_type : 1; // 0x17:6
            u8 state_activated : 1;      // 0x17:7
        };
    }; // 0x17

    u8 activation_group; // 0x18
    u8 unknown_19[3];    // 0x19
    f32 floor;           // 0x1c
    u16 shadow_x;        // 0x20
    u16 shadow_z;        // 0x22

    union { // size 0x1
        i8 room;
        u8 collected;
    }; // 0x24

    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
} GIZMOPICKUP;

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

// 0x2c-byte entries of the list at WORLDINFO_s+0x5220.
struct Unk_WorldInfo5220Entry { // GIZMOPICKUP_s
    char name[8];               // 0x00
    nuvec_s position;           // 0x08
    char type_code;             // 0x14
    u8 b15;                     // 0x15, bit 1: add as a gizmo
    u8 b16;
    u8 b17; // 0x17

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    };

    u8 pad1[0x1c - 0x1a];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24, room
    u8 type_index; // 0x25
    u16 s26;       // 0x26
    f32 f28;       // 0x28
};

struct AREADATA_s;
struct GIZMOSYS_s;
struct Unk_WorldInfo5220;
struct LEVEL_OBJECT_RUNTIME_s;

typedef struct LEVELDATA_s {
    char dir[0x40];                  // 0x00
    char name[0x20];                 // 0x40
    i16 name_id;                     // 0x60
    i16 index;                       // 0x62
    u32 flags;                       // 0x64
    void (*fns[10])(void);           // 0x68; per-level callbacks set by Levels_FixUp
    f32 farclip_hack;                // 0x90
    f32 nearclip;                    // 0x94
    i16 farclip;                     // 0x98
    u8 backr_top;                    // 0x9a
    u8 backr_bottom;                 // 0x9b
    u8 backg_top;                    // 0x9c
    u8 backg_bottom;                 // 0x9d
    u8 backb_top;                    // 0x9e
    u8 backb_bottom;                 // 0x9f
    i16 sfx_ambient;                 // 0xa0
    u16 max_ter_platforms;           // 0xa2
    u16 max_ter_groups;              // 0xa4
    i16 music_other_index;           // 0xa6
    u8 mipmapmode;                   // 0xa8
    u8 blobshadow_alpha;             // 0xa9
    char dfs_mode;                   // 0xaa
    i8 area_index;                   // 0xab
    f32 cam_tilt;                    // 0xac
    f32 hover_height;                // 0xb0
    u8 waterripple_startcol_r;       // 0xb4
    u8 waterripple_startcol_g;       // 0xb5
    u8 waterripple_startcol_b;       // 0xb6
    u8 waterripple_startcol_a;       // 0xb7
    u8 waterripple_endcol_r;         // 0xb8
    u8 waterripple_endcol_g;         // 0xb9
    u8 waterripple_endcol_b;         // 0xba
    u8 waterripple_endcol_a;         // 0xbb
    f32 waterripple_life;            // 0xbc
    f32 cam_pullback_dist;           // 0xc0
    f32 cam_lateral_dist;            // 0xc4
    f32 cam_look_rot_mul_x;          // 0xc8
    f32 cam_look_rot_mul_y;          // 0xcc
    f32 reflect_y;                   // 0xd0
    i32 shadowtype;                  // 0xd4
    i8 area_level_index;             // 0xd8
    u8 blob_shadow_fade_near;        // 0xd9
    u8 blob_shadow_fade_far;         // 0xda
    u8 campos_seek;                  // 0xdb
    u8 camang_seek;                  // 0xdc
    u8 reflect_range;                // 0xdd
    u8 raycaststep;                  // 0xde
    u8 plat_scan_dist;               // 0xdf
    f32 conveyor_x_speed;            // 0xe0
    f32 conveyor_z_speed;            // 0xe4
    f32 char_clip_dist;              // 0xe8
    i16 max_gameantinodes;           // 0xec
    u16 max_gizmoblowups;            // 0xee
    u16 max_gizmoblowuptypes;        // 0xf0
    i16 max_pickups;                 // 0xf2
    i16 max_obstacle_objects;        // 0xf4
    i16 max_buildit_objects;         // 0xf6
    i16 max_force_objects;           // 0xf8
    i16 max_bombgen_objects;         // 0xfa
    u8 max_tightropes;               // 0xfc
    u8 max_timers;                   // 0xfd
    u8 max_signals;                  // 0xfe
    u8 max_levers;                   // 0xff
    u8 max_technos;                  // 0x100
    u8 max_zipups;                   // 0x101
    u8 max_grapples;                 // 0x102
    u8 max_obstacles;                // 0x103
    u8 max_buildits;                 // 0x104
    u8 max_shards;                   // 0x105
    u8 max_spinners;                 // 0x106
    u8 max_minicuts;                 // 0x107
    u8 max_minicutParts;             // 0x108
    u8 max_gizspecials;              // 0x109
    u8 max_attractos;                // 0x10a
    u8 max_climb_objects;            // 0x10b
    u8 max_ledges;                   // 0x10c
    u8 max_securitydoors;            // 0x10d
    u8 max_tubes;                    // 0x10e
    u8 max_gizpanels;                // 0x10f
    u8 max_force;                    // 0x110
    u8 max_pushblocks;               // 0x111
    u8 max_pushblock_endpos;         // 0x112
    u8 max_doors;                    // 0x113
    u8 max_teleports;                // 0x114
    u8 max_gizrandoms;               // 0x115
    u8 max_torpmachines;             // 0x116
    u8 max_spinneranim_objs;         // 0x117
    u8 max_turrets;                  // 0x118
    u8 max_bombgens;                 // 0x119
    u8 max_plugs;                    // 0x11a
    u8 max_railcreatures;            // 0x11b
    i16 max_flock_creatures;         // 0x11c
    u8 max_flocks;                   // 0x11e
    u8 max_flock_antinodes;          // 0x11f
    i16 max_dynamic_flock_creatures; // 0x120
    u8 max_dynamic_flocks;           // 0x122
    u8 max_dynamic_flock_antinodes;  // 0x123
    u8 max_whippers;                 // 0x124
    u8 maxdig_objects;               // 0x125
    u8 maxdig;                       // 0x126
    u8 max_puzzles;                  // 0x127
    f32 wind_speed;                  // 0x128
    f32 wind_size;                   // 0x12c
    i32 music_tracks[3][2];          // 0x130
    f32 slide_speed;                 // 0x148
    f32 lateral_slide_speed;         // 0x14c
} LEVELDATA;

struct nugscn_s;

struct GIZMOBLOWUP_s;

struct AISYS_s;

struct GIZTORPMACHINESYS_s;

struct Unk_WorldInfo5220 {
    Unk_WorldInfo5220Entry *list;      // 0x00
    Unk_WorldInfo5220Entry *temp_list; // 0x04
    i32 count;                         // 0x08
    u8 padc[0x10 - 0xc];
    i32 f10;           // 0x10
    f32 draw_distance; // 0x14
    f32 pickup_scale;  // 0x18
    f32 gravity;       // 0x1c
};

struct WORLDINFO_s {
    u8 pad0[0x80 - 0x0];
    char config_file[0x84]; // 0x80
    variptr_u buf104;       // 0x104
    variptr_u bufEnd108;    // 0x108
    i32 config_count;       // 0x10c
    u8 pad110[0x114 - 0x110];
    i32 i114; // 0x114, nonzero: Game_Exit dumps this world
    u8 pad118[0x11c - 0x118];
    u8 reset_flags; // 0x11c, bit 0 kill bombs on reset
    u8 pad11d[0x120 - 0x11d];
    i32 level_idx; // 0x120
    i32 i124;      // 0x124, SuperCounter_AreaCheck area
    u8 pad128[0x12c - 0x128];
    struct LEVELDATA_s *current_level; // 0x12c
    struct AREADATA_s *area;           // 0x130
    u8 pad134[0x138 - 0x134];
    void *p138; // 0x138
    u8 pad13c[0x140 - 0x13c];
    nugscn_s *scn140; // 0x140
    u8 pad144[0x148 - 0x144];
    nugscn_s *scn148; // 0x148
    u8 pad14c[0x2964 - 0x14c];
    void *terrain;                       // 0x2964
    struct GAMEANIMSYS_s *game_anim_sys; // 0x2968
    u8 pad296c[0x2974 - 0x296c];
    i32 i2974; // 0x2974
    u8 pad2978[0x299c - 0x2978];
    struct SOCKSYS_s *sock_sys;                // 0x299c
    struct Unk_WorldApiObjSys *api_object_sys; // 0x29a0, APIOBJECTSYS_s
    u8 pad29a4[0x2aa8 - 0x29a4];
    u8 *p2aa8;     // 0x2aa8, one byte per portal room (GizObstacles_Draw)
    i32 page_pp;   // 0x2aac
    i32 page_part; // 0x2ab0
    u8 pad2ab4[0x2abc - 0x2ab4];
    void *burnset;      // 0x2abc
    void *cutscene_sys; // 0x2ac0
    void *rtl_set;      // 0x2ac4
    u8 pad2ac8[0x2ad0 - 0x2ac8];
    LEVEL_OBJECT_RUNTIME_s *lev_objs; // 0x2ad0, saga name
    u8 pad2ad4[0x2ad8 - 0x2ad4];
    GIZMOSYS_s *gizmoSys2b0c; // 0x2ad8
    void *p2adc;              // 0x2adc
    u8 pad2ae0[0x2bb8 - 0x2ae0];
    struct CHARPLATFORMSYS_s *char_platform_sys; // 0x2bb8
    u8 pad2bbc[0x2bc4 - 0x2bbc];
    AISYS_s *aiSys2bf8;                           // 0x2bc4
    i32 processor_count;                          // 0x2bc8
    u8 processors[0x4780 - 0x2c00];               // 0x2bcc, 0xdc-byte LEVELSCRIPTPROCESS
    void *ai_path_cnx_control_sys;                // 0x474c
    void *ai_path_cnx_helper_sys;                 // 0x4750
    struct AITRIGGERSETSYS_s *ai_trigger_set_sys; // 0x4754
    u8 pad4758[0x475c - 0x4758];
    struct TELEPORT_s *teleports; // 0x475c
    i32 teleport_count;           // 0x4760
    struct ZIPUP_s *zipups;       // 0x4764
    i32 zipup_count;              // 0x4768
    struct TUBE_s *tubes;         // 0x476c
    i32 tube_count;               // 0x4770
    u8 pad4774[0x4780 - 0x4774];
    struct GIZOBSTACLESYS_s *giz_obstacle_sys; // 0x4780
    struct GIZBUILDITSYS_s *giz_buildit_sys;   // 0x4784
    u8 pad4788[0x478c - 0x4788];
    struct GIZFORCESYS_s *giz_force_sys;               // 0x478c
    struct GIZDIGSYS_s *giz_dig_sys;                   // 0x4790
    struct EQUIVALENTOBJECTGROUP_s *equivalent_groups; // 0x4794
    i32 equivalent_group_count;                        // 0x4798
    struct PUSHBLOCK_s *pushblocks;                    // 0x479c
    i32 pushblock_count;                               // 0x47a0
    u8 pad47a4[0x47c0 - 0x47a4];
    struct SPINNER_s *spinners;       // 0x47c0
    i32 spinner_count;                // 0x47c4
    void *spinner_pool;               // 0x47c8
    struct GRABBERSYS_s *grabber_sys; // 0x47cc
    u8 pad47d0[0x47d4 - 0x47d0];
    struct RIPPLEEFFECT_s *ripple_effects; // 0x47d4
    i32 ripple_effect_count;               // 0x47d8
    i32 ripple_effect_indices[2];          // 0x47dc
    struct sGizFlockSys *gizflock_sys;     // 0x47e4
    u8 pad47e8[0x5138 - 0x47e8];
    struct FADER_s *faders; // 0x5138
    i32 fader_count;        // 0x513c
    u8 pad5140[0x514c - 0x5140];
    struct PORTALDOOR_s *portal_doors; // 0x514c
    i32 portal_door_count;             // 0x5150
    u8 pad5154[0x5158 - 0x5154];
    struct SPECIALMINIKITSYS_s *special_minikits; // 0x5158
    struct TIGHTROPE_s *tightropes;               // 0x515c
    i32 tightrope_count;                          // 0x5160
    struct SIGNAL_s *signals;                     // 0x5164
    i32 signal_count;                             // 0x5168
    struct LEVER_s *levers;                       // 0x516c
    i32 lever_count;                              // 0x5170
    struct GIZPANELSYS_s *gizpanel_sys;           // 0x5174
    u8 pad5178[0x517c - 0x5178];
    struct TECHNO_s *technos;                     // 0x517c
    i32 techno_count;                             // 0x5180
    struct GRAPPLE_s *grapples;                   // 0x5184
    i32 grapple_count;                            // 0x5188
    struct SHARD_s *shards;                       // 0x518c
    i32 shard_count;                              // 0x5190
    struct WHIPPER_s *whippers;                   // 0x5194
    i32 whipper_count;                            // 0x5198
    struct ATTRACTO_s *attractos;                 // 0x519c
    i32 attracto_count;                           // 0x51a0
    struct LEDGE_s *ledges;                       // 0x51a4
    i32 ledge_count;                              // 0x51a8
    struct SECURITYDOORSYS_s *securitydoor_sys;   // 0x51ac
    Unk_WorldInfo5220 *p51b0;                     // 0x51b0
    i32 gizmo_blowup_type_count;                  // 0x51b4
    i32 gizmo_blowup_count;                       // 0x51b8
    struct GIZMOBLOWUPTYPE_s *gizmo_blowup_types; // 0x51bc
    GIZMOBLOWUP_s *gizmo_blowups;                 // 0x51c0
    u8 pad51c4[0x51e0 - 0x51c4];
    struct numtx_s *gizmo_blowup_mtx_buffer; // 0x51e0
    u8 pad51e4[0x51e8 - 0x51e4];
    i32 gizmo_blowup_extra_types;                     // 0x51e8
    f32 f51ec;                                        // 0x51ec
    struct MINICUT_s *minicuts;                       // 0x51f0
    struct MINICUTPART_s *minicut_parts;              // 0x51f4
    i32 minicut_count;                                // 0x51f8
    struct GIZTIMER_s *giz_timers;                    // 0x51fc
    i32 giz_timer_count;                              // 0x5200
    struct GIZTORPMACHINESYS_s *giz_torp_machine_sys; // 0x5204, saga name
    struct GIZRANDOMSYS_s *giz_randoms;               // 0x5208
    struct GIZSPECIALSYS_s *giz_special_sys;          // 0x520c
    struct GAMEANTINODESYS_s *game_antinode_sys;      // 0x5210
    struct EDGIZSHADOW_s *shadow_editor;              // 0x5214
    struct GIZBOMBGENSYS_s *giz_bombgen_sys;          // 0x5218
    u8 pad521c[0x5280 - 0x521c];
    struct PLUGSYS_s *plug_sys;     // 0x5280
    struct PUZZLESYS_s *puzzle_sys; // 0x5284
    u8 pad5288[0x532c - 0x5288];
    void *shop;
    u8 pad5330[0x5344 - 0x5330];
};

// from lb1 gameapi/unk_00616130.cpp
struct GIZMOPICKUPSYS_s_616130 {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0x8 - 0x4];
    u16 count; // 0x08
    u8 pada;
    i8 type_b; // 0x0b
    i8 type_c; // 0x0c
    i8 type_d; // 0x0d
    i8 type_e; // 0x0e
};

void Unk_00615d40(void) {
}

static f32 NuSinApprox_00615d50(i32 angle) {
    f32 x;
    f64 x2;
    f64 x3;
    f64 x5;
    f64 x7;
    f64 x9;

    angle &= 0xffff;
    if (angle > 0xc000) {
        angle -= 0xc000;
    } else if (angle > 0x4000) {
        angle = 0xc000 - angle;
    } else {
        angle += 0x4000;
    }
    x = (f32)angle * (2.0 * 3.1415927f / 65536.0);
    x = x - 3.1415927f / 2.0;
    x2 = x * x;
    x3 = x * x2;
    x5 = x3 * x2;
    x7 = x5 * x2;
    x9 = x7 * x2;
    return x + (x3 * -0.16666657f) + (x5 * 0.0083330255f) + (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

f32 Unk_InlineUser_00615d50(i32 angle) {
    return NuSinApprox_00615d50(angle);
}

static f32 NuCosApprox_00615df0(i32 angle) {
    return NuSinApprox_00615d50(angle + 0x4000);
}

f32 Unk_InlineUser_00615df0(i32 angle) {
    return NuCosApprox_00615df0(angle);
}

void Unk_InlineUser_00615e00(f32 *dst, f32 *src) {
    NuVec4Copy(dst, src);
}

static void VuVecSet_00615e20(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00615e20(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00615e20(v, x, y, z, w);
}

static void PickupSetRotationX(f32 *matrix, i32 angle) {
    f32 cosine = NuCosApprox_00615df0(angle);
    f32 sine = NuSinApprox_00615d50(angle);
    NuVec4Copy(&matrix[0], &vumtx_identity.m00);
    matrix[4] = 0.0f;
    matrix[5] = cosine;
    matrix[6] = sine;
    matrix[7] = 0.0f;
    matrix[8] = 0.0f;
    matrix[9] = -sine;
    matrix[10] = cosine;
    matrix[11] = 0.0f;
    NuVec4Copy(&matrix[12], &vumtx_identity.m30);
}

static void NuMtxSetRotationYInline_00615ed0(f32 *m, i32 a) {
    f32 *id = (f32 *)&vumtx_identity;
    f32 c = NuCosApprox_00615df0(a);
    f32 s = NuSinApprox_00615d50(a);
    m[0] = c;
    m[1] = 0.0f;
    m[2] = -s;
    m[3] = 0.0f;
    m[4] = id[4];
    m[5] = id[5];
    m[6] = id[6];
    m[7] = id[7];
    m[8] = s;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[10] = c;
    m[12] = id[12];
    m[13] = id[13];
    m[14] = id[14];
    m[15] = id[15];
}

static void NuMtxRotateYInline_00615f70(f32 *m, i32 a) {
    f32 cosx = NuCosApprox_00615df0(a);
    f32 sinx = NuSinApprox_00615d50(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = m00 * cosx + m[2] * sinx;
    m[2] = m[2] * cosx - m00 * sinx;
    m[4] = m10 * cosx + m[6] * sinx;
    m[6] = m[6] * cosx - m10 * sinx;
    m[8] = m20 * cosx + m[10] * sinx;
    m[10] = m[10] * cosx - m20 * sinx;
    m[12] = m30 * cosx + m[14] * sinx;
    m[14] = m[14] * cosx - m30 * sinx;
}

void Unk_InlineUser_00615f70(f32 *m, i32 a) {
    NuMtxRotateYInline_00615f70(m, a);
}

static void NuMtxRotateZInline_00616040(f32 *m, i32 a) {
    f32 cosx = NuCosApprox_00615df0(a);
    f32 sinx = NuSinApprox_00615d50(a);
    f32 m00 = m[0];
    f32 m10 = m[4];
    f32 m20 = m[8];
    f32 m30 = m[12];

    m[0] = -(m[1] * sinx) + m00 * cosx;
    m[1] = m00 * sinx + m[1] * cosx;
    m[4] = m10 * cosx - m[5] * sinx;
    m[5] = m10 * sinx + m[5] * cosx;
    m[8] = m20 * cosx - m[9] * sinx;
    m[9] = m20 * sinx + m[9] * cosx;
    m[12] = m30 * cosx - m[13] * sinx;
    m[13] = m30 * sinx + m[13] * cosx;
}

void Unk_InlineUser_00616040(f32 *m, i32 a) {
    NuMtxRotateZInline_00616040(m, a);
}

// from lb1 gameapi/unk_006334f0.cpp
void Unk_00616110(GIZMOPICKUPSYS_s *value) {
    GizmoPickupSys = value;
}

// from lb1 gameapi/unk_006334f0.cpp
GIZMOPICKUPSYS_s *GetGizmoPickupSys() {
    return GizmoPickupSys;
}

// from lb1 gameapi/unk_00616130.cpp
static i32 FindPickupTypeIndex(u8 type_code) {
    i32 index;
    for (index = 0; index < (*(GIZMOPICKUPSYS_s_616130 **)&GizmoPickupSys)->count; ++index) {
        if ((u8)(*(GIZMOPICKUPSYS_s_616130 **)&GizmoPickupSys)->types[index].code == type_code) {
            return index;
        }
    }
    return 0;
}

struct GIZMOPICKUP_s;

struct GIZMOPICKUP_s {
    char name[8];     // 0x00
    nuvec_s position; // 0x08
    char type_code;   // 0x14
    u8 b15;           // 0x15

    union {
        struct {
            u8 model_variant; // 0x16
            u8 b17;
        };

        struct {
            u8 : 8;
            u8 flag_active : 1; // 0x17
            u8 flag_1 : 1;
            u8 flag_visible : 1;
            u8 flag_collected : 1;
            u8 flag_drawn : 1;
            u8 flag_enabled : 1;
            u8 flag_alternate : 1;
        };
    }; // 0x16

    union {
        struct {
            u16 state_bit0 : 1;  // 0x18
            u16 enabled : 1;     // bit 1
            u16 visible : 1;     // bit 2
            u16 collected : 1;   // bit 3
            u16 state_bits4 : 3; //
            u16 activated : 1;   // bit 7
            u16 state_hi : 8;    //
        };

        u16 state; // 0x18
    }; // 0x18

    u8 pad1a[0x1c - 0x1a];
    f32 shadow_y;  // 0x1c
    u16 rot_x;     // 0x20
    u16 rot_z;     // 0x22
    u8 b24;        // 0x24
    u8 type_index; // 0x25
    u16 rotation;  // 0x26
    f32 timer;     // 0x28
};

// from lb1 gameapi/unk_006334c0.cpp
GIZMOPICKUP_s *FUN_00616160(WORLDINFO_s *world, nuvec_s *position, f32 *distance_squared) {
    if (0) {
        // Something in this object calls these and the call is optimised out: the
        // original has a copy of each. Which function it is isn't known.
        FindPickupTypeIndex(0);
    }
    GIZMOPICKUP_s *pickup = (GIZMOPICKUP_s *)world->p51b0->list;
    GIZMOPICKUP_s *nearest = NULL;
    f32 best_distance = 1000000000.0f;
    f32 distance;
    i32 index;
    for (index = 0; index < world->p51b0->count; ++index, ++pickup) {
        distance = NuVecDistSqr(position, &pickup->position, NULL);
        if (distance < best_distance) {
            best_distance = distance;
            nearest = pickup;
        }
    }
    if (distance_squared != NULL) {
        *distance_squared = best_distance;
    }
    return nearest;
}

void EnableShadowMapRendering(i32 enable);
struct Unk633ec0Type;

struct Unk633ec0Type {
    u8 pad0[0xe - 0x0];
    u8 flags;           // 0x0e
    u8 disabled;        // 0x0f
    i16 first_model_id; // 0x10
    u8 pad12[0x14 - 0x12];
    f32 shadow_radius_x; // 0x14
    u8 pad18[0x2e - 0x18];
    i16 overlay_model_id;  // 0x2e
    i16 overlay_model_id2; // 0x30
    u8 pad32[0x3c - 0x32];
};
struct MISSIONSYS_s;
extern "C" i32 Missions_PickupsOff(MISSIONSYS_s *ms);
typedef struct MISSIONSYS_s MISSIONSYS;
extern MISSIONSYS *MissionSys;
extern i32 VehicleArea;

struct GIZMOPICKUPSYS_s {
    GIZMOPICKUPTYPE_s *types; // 0x00
    u8 pad4[0x8 - 0x4];
    u16 count; // 0x08
    u8 pada;   // 0x0a
    i8 type_b; // 0x0b
    i8 type_c; // 0x0c
    i8 type_d; // 0x0d
    i8 type_e; // 0x0e
};

struct SOCKROT_s {
    u16 x; // 0x00
    u16 y; // 0x02
};
typedef struct SOCKROT_s SOCKROT;

struct SOCKPOSITION_s {
    u8 unknown_0;              // 0x00
    i8 sock_index;             // 0x01
    i16 segment;               // 0x02
    f32 ratio;                 // 0x04
    NUVEC midpoint;            // 0x08
    NUVEC camera_position;     // 0x14
    SOCKROT camera_rotation;   // 0x20
    SOCKROT midpoint_rotation; // 0x24
    i16 next_segment;          // 0x28
    i8 candidate_count;        // 0x2a
    u8 flags;                  // 0x2b
    f32 distance;              // 0x2c
    f32 normalized_distance;   // 0x30
    u32 candidate_mask;        // 0x34
};
typedef struct SOCKPOSITION_s SOCKPOSITION;

struct GAMECAMERA_s {
    SOCKPOSITION sock_position;       // 0x00
    NUMTX mtx;                        // 0x38
    NUMTX target_mtx;                 // 0x78
    NUMTX render_mtx;                 // 0xb8
    NUVEC shaken_right;               // 0xf8
    NUVEC shaken_up;                  // 0x104
    NUVEC dir;                        // 0x110
    NUVEC position;                   // 0x11c
    NUVEC target;                     // 0x128
    NUVEC blend_start_position;       // 0x134
    NUVEC desired_position;           // 0x140
    NUVEC blend_end_position;         // 0x14c
    NUVEC blend_destination_position; // 0x158
    NUVEC blend_start_target;         // 0x164
    u8 unknown_170[0xc];              // 0x170
    NUVEC blend_end_target;           // 0x17c
    NUVEC blend_destination_target;   // 0x188
    NUVEC shake_offset;               // 0x194
    NUVEC shake_direction;            // 0x1a0
    NUVEC shake_target;               // 0x1ac
    i32 seek_override;                // 0x1b8
    f32 blend_time;                   // 0x1bc
    f32 blend_duration;               // 0x1c0
    f32 blend_curve;                  // 0x1c4
    f32 judder_time;                  // 0x1c8
    f32 judder_duration;              // 0x1cc
    f32 shake_amplitude;              // 0x1d0
    f32 shake_intensity;              // 0x1d4
    f32 shake_decay;                  // 0x1d8
    f32 shake_freq;                   // 0x1dc
    f32 position_seek;                // 0x1e0
    f32 angle_seek;                   // 0x1e4
    f32 pullback_target;              // 0x1e8
    f32 pullback;                     // 0x1ec
    f32 lateral_target;               // 0x1f0
    f32 lateral;                      // 0x1f4
    i32 pitch;                        // 0x1f8

    union { // size 0x4
        i32 yaw;
        i32 input_yaw;
    }; // 0x1fc

    i32 roll;              // 0x200
    u16 blend_start_pitch; // 0x204
    u8 pad206[0x21e - 0x206];
    u16 desired_pitch;         // 0x21e
    u16 blend_start_yaw;       // 0x220
    u16 desired_yaw;           // 0x222
    u16 blend_start_roll;      // 0x224
    u16 desired_roll;          // 0x226
    u8 judder_reverse;         // 0x228
    u8 judder_axis;            // 0x229
    u8 reset_blend;            // 0x22a
    u8 blend_mode;             // 0x22b
    i8 mode;                   // 0x22c
    i8 previous_mode;          // 0x22d
    i8 previous_camera_mode;   // 0x22e
    u8 unknown_22f;            // 0x22f
    f32 unknown_230[4];        // 0x230
    f32 look_pitch_target;     // 0x240
    f32 look_yaw_target;       // 0x244
    f32 look_pitch;            // 0x248
    f32 look_yaw;              // 0x24c
    f32 adjusted_pitch_offset; // 0x250
    f32 adjusted_yaw_offset;   // 0x254
};

extern GAMECAMERA_s *GameCam;

struct LEVEL_OBJECT_RUNTIME_s {
    nuhspecial_s special; // 0x00
    i16 platform_id;      // 0x0c
    u8 active;            // 0x0e
    u8 padf;              // 0x0f
};

extern "C" f32 AreaPickupScale;
void ResetShadowMapRendering(void);

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void FUN_006f5710(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);

// from lb1 gameapi/unk_006334c0.cpp
static void FUN_006161e0(GIZMOPICKUP_s *pickup, WORLDINFO_s *world, i32 count) {
    i32 index;
    i32 model_index;
    Unk633ec0Type *type;
    f32 matrix[16];
    nuvec_s shadow_position;
    nuvec_s scale;
    f32 maximum_distance_squared;
    f32 shadow_distance_squared;
    f32 dx;
    f32 dz;
    f32 distance_squared;
    f32 factor;
    if (pickup == NULL || Missions_PickupsOff((MISSIONSYS_s *)MissionSys)) {
        return;
    }
    NuFmod(GameTimer.time_elapsed_mod_seconds, 0.5f);
    maximum_distance_squared = world->p51b0->draw_distance * world->p51b0->draw_distance;
    shadow_distance_squared = (world->p51b0->draw_distance * 0.5) * (world->p51b0->draw_distance * 0.5);
    for (index = 0; index < count; ++index, ++pickup) {
        if (!pickup->flag_active) {
            continue;
        }
        pickup->flag_drawn = 0;
        if (!pickup->flag_visible || pickup->flag_collected || !pickup->flag_enabled ||
            ((i8)pickup->b24 >= 0 && world->p2aa8[(i8)pickup->b24] == 0)) {
            continue;
        }
        if ((pickup->b17 & 0x40) && GizmoPickupSys->type_c != -1) {
            type = &((Unk633ec0Type *)GizmoPickupSys->types)[GizmoPickupSys->type_c];
        } else {
            type = &((Unk633ec0Type *)GizmoPickupSys->types)[pickup->type_index];
        }
        if (type->disabled != 0) {
            continue;
        }
        dx = pickup->position.x - GameCam->position.x;
        dz = pickup->position.z - GameCam->position.z;
        distance_squared = dx * dx + dz * dz;
        if (distance_squared > maximum_distance_squared) {
            continue;
        }
        model_index = type->first_model_id + pickup->model_variant;
        if (world->lev_objs[model_index].active != 0) {
            if (type->flags & 1) {
                PickupSetRotationX(matrix, (i32)(NuSinApprox_00615d50(pickup->rotation * 2) * 1820.0));
                NuMtxRotateYInline_00615f70(matrix, pickup->rotation);
                NuMtxTranslate((numtx_s *)matrix, &pickup->position);
            } else if (type->flags & 2) {
                NuMtxSetRotationYInline_00615ed0(matrix, pickup->rotation);
                NuMtxTranslate((numtx_s *)matrix, &pickup->position);
            } else {
                NuMtxSetTranslation((numtx_s *)matrix, &pickup->position);
            }
            if (AreaPickupScale != 1.0f) {
                NuMtxPreScaleU((numtx_s *)matrix, AreaPickupScale);
            }
            if (pickup->b15 & 8) {
                ResetShadowMapRendering();
            }
            pickup->flag_drawn = NuSpecialDrawAt(&world->lev_objs[model_index].special, (numtx_s *)matrix) != 0;
            if (pickup->flag_drawn && (type->overlay_model_id != -1 || type->overlay_model_id2 != -1)) {
                ResetShadowMapRendering();
                scale.x = scale.y = scale.z = AreaPickupScale;
                if (world->lev_objs[type->overlay_model_id].active != 0) {
                    NuMtxSetScale((numtx_s *)matrix, &scale);
                    NuMtxRotateZInline_00616040(matrix, -(i32)(u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
                    NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
                    NuMtxTranslate((numtx_s *)matrix, &pickup->position);
                    NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id].special, (numtx_s *)matrix);
                }
                if (world->lev_objs[type->overlay_model_id2].active != 0) {
                    NuMtxSetScale((numtx_s *)matrix, &scale);
                    NuMtxRotateZInline_00616040(matrix, (u16)(i32)(NuFmod(GameTimer.time_elapsed, 15.0f) / 15.0 * 65536.0));
                    NuMtxMulR((numtx_s *)matrix, (numtx_s *)matrix, &GameCam->render_mtx);
                    NuMtxTranslate((numtx_s *)matrix, &pickup->position);
                    NuSpecialDrawAt(&world->lev_objs[type->overlay_model_id2].special, (numtx_s *)matrix);
                }
                EnableShadowMapRendering(0);
            }
            if (pickup->b15 & 8) {
                EnableShadowMapRendering(0);
            }
        }
        if (VehicleArea == 0 && pickup->shadow_y != 2000000.0 && distance_squared < shadow_distance_squared) {
            shadow_position.x = pickup->position.x;
            shadow_position.y = pickup->shadow_y + 0.005f;
            shadow_position.z = pickup->position.z;
            factor = 1.0f - distance_squared / shadow_distance_squared;
            FUN_006f5710(&shadow_position, type->shadow_radius_x, (i32)(factor * world->current_level->blobshadow_alpha), pickup->rot_x, 0,
                         pickup->rot_z);
        }
    }
}

// from lb1 gameapi/unk_006334c0.cpp
void GizmoPickups_Draw(char *obj) {
    if (obj != 0) {
        if (CUTSTOPGAME == 0 || (((WORLDINFO_s *)obj)->current_level->flags & 0xe0) == 0) {
            EnableShadowMapRendering(0);
            Unk_WorldInfo5220 *p = ((WORLDINFO_s *)obj)->p51b0;
            FUN_006161e0(((struct GIZMOPICKUP_s *)p->list), (WORLDINFO_s *)obj, p->count);
            FUN_006161e0(((struct GIZMOPICKUP_s *)((WORLDINFO_s *)obj)->p51b0->temp_list), (WORLDINFO_s *)obj, 0x40);
            ResetShadowMapRendering();
        }
    }
}

void EnableShadowMapRendering(i32 enable);
void FUN_00633ef0(Unk_WorldInfo5220Entry *pickup, WORLDINFO_s *world, i32 count);
void ResetShadowMapRendering(void);

void Unk_InlineUser_00616130(u8 *codes, i32 *out) {
    out[0] = FindPickupTypeIndex(codes[0]);
    out[1] = FindPickupTypeIndex(codes[1]);
}

i32 GizmoPickups_GetMaxGizmos(void *world_ptr) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    if (world != NULL) {
        return (u16)world->current_level->max_pickups;
    }
    return 0;
}

extern "C" GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);

// from lb1 gameapi/unk_006334f0.cpp
void GizmoPickups_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr, void *unused) {
    WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
    for (i32 i = 0; i < world->p51b0->count; i++) {
        Unk_WorldInfo5220Entry *pickup = &world->p51b0->list[i];
        if (pickup->b15 & 2) {
            AddGizmo(gizmo_sys, type_id, NULL, pickup);
        }
    }
}

char *GizmoPickup_GetGizmoName(GIZMO *gizmo) {
    return gizmo != NULL ? ((Unk_WorldInfo5220Entry *)gizmo->object)->name : NULL;
}
