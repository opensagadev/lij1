// gameapi/unk_00637ce0.cpp: ported from lb1.
#include "lb1/nu2api/numath/numtx_api.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nu3d/nuhspecial.h"
#include "lb1/nu2api/nucore/numem.h"
char *g_unk00939eb4 = "EDSPLINE v. ";
i32 g_unk00939eb8 = -2;
struct WORLDINFO_s;
struct WORLDINFO_s;

struct IndexEntryView {
    char *name;
    i32 *idx;
};

extern i32 g_unk00939ebc;
static IndexEntryView *g_unk00ad2c60;
extern i32 g_unk00ad2c64;

void edSpline_RegisterSplineTypes(IndexEntryView *entries) {
    i32 n = 0;
    g_unk00939eb8 = -2;
    g_unk00939ebc = -1;
    g_unk00ad2c64 = 0;
    g_unk00ad2c60 = entries;
    while (entries[n].idx != 0) {
        i32 *p = entries[n].idx;
        *p = ++n;
    }
}

struct VtxSet00637d20 {
    i16 count;
    i16 stride;
    char *name;
    char *verts;
};

struct SpecialObj00637d20 {
    VtxSet00637d20 *src;
    VtxSet00637d20 *dst;
    char special[12];
    i16 index;
    i16 pad16;
};

extern "C" int NuSpecialExistsFn(void *sp);

extern "C" void *NuSpecialGetDrawMtx(void *sp);

static void edSpline_UpdateFromOffset(SpecialObj00637d20 *o) {
    if (o) {
        if (NuSpecialExistsFn(o->special)) {
            void *m = NuSpecialGetDrawMtx(o->special);
            for (int i = 0; i < o->src->count; i++) {
                NuVecMtxTransform((nuvec_s *)(o->src->verts + i * 12), (nuvec_s *)(o->dst->verts + i * 12), (numtx_s *)m);
            }
        }
    }
}

struct nugscn_s {
    char pad0[0x30];
    i32 spline_count;
    VtxSet00637d20 *splines;
};

struct WORLDINFO_s {
    u8 pad0[0x140 - 0x0];
    nugscn_s *scene;
    u8 pad144[0x47e8 - 0x144];
    SpecialObj00637d20 *splines;
    i32 spline_count;
};

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" char EdFileReadChar(void);
extern "C" i32 EdFileClose(void);
extern "C" i32 EdFileReadInt(void);

struct VtxSet0065e720 {
    i16 count;
    i16 stride;
    char *name;
    char *verts;
};

struct SpecialObj0065e720 {
    VtxSet0065e720 *src;
    VtxSet0065e720 *dst;
    char special[12];
    i16 index;
    i16 pad16;
};

extern "C" void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
extern "C" i16 EdFileReadShort(void);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" i32 NuStrICmp(const char *a, const char *b);

// from lb1 gameapi/unk_0065e670.cpp
i32 LoadEditorSplines(WORLDINFO_s *world, char *path, variptr_u *buf, variptr_u *buf_end) {
    world->splines = 0;
    world->spline_count = 0;
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0)) {
        i32 len = NuStrLen(g_unk00939eb4);
        for (i32 c = 0; c < len; c++) {
            if (g_unk00939eb4[c] != EdFileReadChar()) {
                EdFileClose();
                return 0;
            }
        }

        i32 version = EdFileReadInt();
        i32 count = EdFileReadInt();
        EdFileReadInt();
        EdFileReadInt();
        world->splines = (SpecialObj00637d20 *)(GameBufferAlloc(buf, buf_end, count * sizeof(SpecialObj0065e720)));

        for (i32 i = 0; i < count; i++) {
            EdFileReadChar();
            i32 name_length = EdFileReadInt();
            i32 points = EdFileReadInt();

            world->splines[i].src = (VtxSet00637d20 *)(GameBufferAlloc(buf, buf_end, sizeof(VtxSet0065e720)));
            world->splines[i].src->name = (char *)GameBufferAlloc(buf, buf_end, name_length);
            world->splines[i].src->count = points;
            world->splines[i].src->verts = (char *)GameBufferAlloc(buf, buf_end, points * 12);
            world->splines[i].src->stride = 12;

            for (i32 j = 0; j < name_length; j++) {
                world->splines[i].src->name[j] = EdFileReadChar();
            }

            if (version >= 2) {
                char special_name[256] = {0};
                i32 n = EdFileReadShort();
                for (i32 k = 0; k < n; k++) {
                    special_name[k] = EdFileReadChar();
                }

                i32 has_offset;
                if (n != 0 && NuSpecialFind(world->scene, (nuhspecial_s *)world->splines[i].special, special_name, 0)) {
                    has_offset = 1;
                    world->splines[i].dst = (VtxSet00637d20 *)(GameBufferAlloc(buf, buf_end, sizeof(VtxSet0065e720)));
                    world->splines[i].dst->name = (char *)GameBufferAlloc(buf, buf_end, NuStrLen("_offset") + name_length);
                    NuSPrintf(world->splines[i].dst->name, "%s_offset", world->splines[i].src->name);
                    world->splines[i].dst->count = points;
                    world->splines[i].dst->verts = (char *)GameBufferAlloc(buf, buf_end, points * 12);
                    world->splines[i].dst->stride = 12;
                } else {
                    has_offset = 0;
                }

                NuSpecialGetDrawMtx((nuhspecial_s *)world->splines[i].special);
                for (i32 p = 0; p < world->splines[i].src->count; p++) {
                    nuvec_s *v = has_offset ? &((nuvec_s *)world->splines[i].dst->verts)[p] : &((nuvec_s *)world->splines[i].src->verts)[p];
                    v->x = EdFileReadFloat();
                    v->y = EdFileReadFloat();
                    v->z = EdFileReadFloat();
                }
                if (has_offset) {
                    edSpline_UpdateFromOffset(&world->splines[i]);
                }
            } else {
                for (i32 p = 0; p < world->splines[i].src->count; p++) {
                    ((nuvec_s *)world->splines[i].src->verts)[p].x = EdFileReadFloat();
                    ((nuvec_s *)world->splines[i].src->verts)[p].y = EdFileReadFloat();
                    ((nuvec_s *)world->splines[i].src->verts)[p].z = EdFileReadFloat();
                }
            }

            if (version >= 3) {
                char type_length = EdFileReadChar();
                char type_name[128];
                memset(type_name, 0, sizeof(type_name));
                world->splines[i].index = 0;
                if (type_length > 0) {
                    EdFileRead(type_name, type_length);
                    for (i32 t = 0; g_unk00ad2c60[t].name; t++) {
                        if (NuStrICmp(g_unk00ad2c60[t].name, type_name) == 0) {
                            world->splines[i].index = *(i16 *)g_unk00ad2c60[t].idx;
                            break;
                        }
                    }
                }
            } else {
                world->splines[i].index = 0;
            }

            world->spline_count++;
        }

        EdFileClose();
        return count;
    }
    world->splines = 0;
    return 0;
}

// from lb1 gameapi/unk_0065e670.cpp
i32 edSpline_SplineFindType(WORLDINFO_s *world, i32 type, VtxSet0065e720 **out, i32 max) {
    i32 count = 0;
    if (world->splines != 0) {
        for (i32 i = 0; i < world->spline_count; i++) {
            if (world->splines[i].index == type) {
                out[count++] = (VtxSet0065e720 *)world->splines[i].src;
                if (max == count) {
                    break;
                }
            }
        }
    }
    return count;
}

struct Unk006382b0Item {
    char pad0[4];
    char *name;
};

struct Unk006382b0Slot {
    Unk006382b0Item *item;
    char pad4[0x14];
};

struct Unk006382b0Owner {
    u8 pad0[0x140 - 0x0];
    void *scene;
    u8 pad144[0x47e8 - 0x144];
    Unk006382b0Slot *slots;
    i32 slot_count;
};

extern "C" i32 NuStrICmp(const char *a, const char *b);

extern "C" struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

// from lb1 gameapi/unk_0065e670.cpp
void *edSpline_SplineFind(WORLDINFO_s *owner_, char *name) {
    Unk006382b0Owner *owner = (Unk006382b0Owner *)owner_;
    void *scene = owner->scene;
    i32 i;
    if (owner->slots != 0) {
        for (i = 0; i < owner->slot_count; i++) {
            if (NuStrICmp(owner->slots[i].item->name, name) == 0) {
                return owner->slots[i].item;
            }
        }
    }
    if (scene != 0) {
        return (void *)NuSplineFind((nugscn_s *)scene, name);
    }
    return 0;
}

extern "C" void *NuSpecialGetInstAnim(void *sp);

// from lb1 gameapi/unk_0065e670.cpp
void FUN_00638340(char *obj) {
    char *e = *(char **)(obj + 0x47e8);
    if (e != 0) {
        for (int i = 0; i < *(int *)(obj + 0x47ec); i++) {
            if (NuSpecialExistsFn((nuhspecial_s *)(e + 8))) {
                char *anim = (char *)NuSpecialGetInstAnim((nuhspecial_s *)(e + 8));
                if ((*(u8 *)(e + 0x16) & 1) || (anim != 0 && (*(u8 *)(anim + 0x50) & 1))) {
                    edSpline_UpdateFromOffset((SpecialObj00637d20 *)e);
                }
            }
            e += 0x18;
        }
    }
}

struct EDSPLINE_s;

// from lb1 gameapi/unk_0065e640.cpp
static void Unk_00637c60(...) {
}

struct nugspline_s {
    i16 length;          // 0x00
    i16 pt_size;         // 0x02
    char *name;          // 0x04
    struct nuvec_s *pts; // 0x08
};

struct EDSPLINE_s {
    nugspline_s *src;     // 0x00
    nugspline_s *dst;     // 0x04
    nuhspecial_s special; // 0x08
    i16 index;            // 0x14
    u16 always_update : 1;
};

// from lb1 gameapi/unk_0065e640.cpp
void FUN_006383b0(WORLDINFO_s *world) {
    nugscn_s *scene = world->scene;
    if (((struct EDSPLINE_s *)world->splines) != 0) {
        for (i32 i = 0; i < world->spline_count; i++) {
            Unk_00637c60(i, ((struct EDSPLINE_s *)world->splines)[i].src->name);
        }
    }
    if (scene != 0) {
        nugspline_s *spline = ((struct nugspline_s *)scene->splines);
        for (i32 i = 0; i < scene->spline_count; i++, spline++) {
            Unk_00637c60(i, spline->name);
        }
    }
}

extern "C" i32 NuStrNICmp(const char *a, const char *b, i32 n);

// from lb1 gameapi/unk_0065e640.cpp; the name is from saga-pc legoapi/edsplines.cpp
i32 edSpline_FindAllBeg(WORLDINFO_s *world, char *prefix, VtxSet0065e720 **out, i32 max) {
    nugscn_s *scene = world->scene;
    i32 count = 0;
    i32 i;
    VtxSet0065e720 *spline;
    if (max <= 0) {
        return 0;
    }
    if (world->splines != 0) {
        for (i = 0; i < world->spline_count; i++) {
            spline = (VtxSet0065e720 *)world->splines[i].src;
            if (NuStrNICmp(prefix, spline->name, -1) == 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    if (scene != 0) {
        spline = (VtxSet0065e720 *)scene->splines;
        for (i = 0; i < scene->spline_count; i++, spline++) {
            if (NuStrNICmp(prefix, spline->name, -1) == 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    return count;
}

// from lb1 gameapi/unk_0065e670.cpp
i32 FUN_00638500(WORLDINFO_s *world, char *substring, VtxSet0065e720 **out, i32 max) {
    nugscn_s *scene = world->scene;
    i32 count = 0;
    i32 i;
    VtxSet0065e720 *spline;
    if (max <= 0) {
        return 0;
    }
    if (world->splines != 0) {
        for (i = 0; i < world->spline_count; i++) {
            spline = (VtxSet0065e720 *)world->splines[i].src;
            if (NuStrIStr(spline->name, substring) != 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    if (scene != 0) {
        spline = (VtxSet0065e720 *)scene->splines;
        for (i = 0; i < scene->spline_count; i++, spline++) {
            if (NuStrIStr(spline->name, substring) != 0) {
                out[count++] = spline;
                if (count >= max) {
                    return count;
                }
            }
        }
    }
    return count;
}
union variptr_u;
struct nugscn_s;
struct nuhspecial_s;

extern "C" void EdFileSetMedia(i32 media);

extern "C" i32 EdFileOpen(char *filepath, i32 mode);

extern "C" i32 EdFileClose(void);

extern "C" void EdFileRead(void *buf, i32 len);

extern "C" f32 EdFileReadFloat(void);

extern "C" i32 EdFileReadInt(void);

extern "C" i16 EdFileReadShort(void);

extern "C" char EdFileReadChar(void);

void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);

extern "C" void *NuSpecialGetInstAnim(void *sp);

struct Unklb1x0065ecb0Item {
    char pad0[4];
    char *name;
};

struct Unklb1x0065ecb0Slot {
    Unklb1x0065ecb0Item *item;
    char pad4[0x14];
};

struct Unklb1x0065ecb0Owner {
    char pad0[0x140];
    void *scene;
    char pad144[0x4818 - 0x144 + 4];
    Unklb1x0065ecb0Slot *slots;
    i32 slot_count;
};

void FUN_lb1x0065ed40(char *obj) {
    char *e = *(char **)(obj + 0x481c);
    if (e != 0) {
        for (int i = 0; i < *(int *)(obj + 0x4820); i++) {
            if (NuSpecialExistsFn(e + 8)) {
                char *anim = (char *)NuSpecialGetInstAnim(e + 8);
                if ((*(u8 *)(e + 0x16) & 1) || (anim != 0 && (*(u8 *)(anim + 0x50) & 1))) {
                    edSpline_UpdateFromOffset((SpecialObj00637d20 *)e);
                }
            }
            e += 0x18;
        }
    }
}

struct Unk6385e0Vtx {
    u32 x, y, z;
    u32 pad0c[3];
    u32 color;
    u32 pad1c[2];
};

struct Unk65efe0Entry {
    i16 count;
    i16 off;
    i32 pad4;
    char *data;
};

struct Unk6385e0Obj {
    char pad0[0x30];
    i32 count;
    Unk65efe0Entry *entries;
};

extern i32 g_unk00ad2c7c;

extern "C" i32 NuRndrLine3d(Unk6385e0Vtx *vertices, void *material, void *matrix);

void FUN_006385e0(Unk6385e0Obj *obj) {
    Unk6385e0Vtx v[2];
    if (obj != 0) {
        i32 n = obj->count;
        g_unk00ad2c7c--;
        if (n != 0) {
            do {
                n--;
                Unk65efe0Entry *e = &obj->entries[n];
                char *p = e->data;
                v[0].x = ((u32 *)p)[0];
                v[0].y = ((u32 *)p)[1];
                v[0].z = ((u32 *)p)[2];
                v[0].color = 0xffff0000;
                for (i32 i = 1; i < e->count; i++) {
                    p += e->off;
                    v[1].x = ((u32 *)p)[0];
                    v[1].y = ((u32 *)p)[1];
                    v[1].z = ((u32 *)p)[2];
                    v[1].color = 0xffffffff;
                    NuRndrLine3d(v, 0, 0);
                    v[0] = v[1];
                }
            } while (n != 0);
        }
    }
}

struct Unk65efe0Vtx {
    u32 x, y, z;
    u32 pad0c[3];
    u32 color;
    u32 pad1c[2];
};

extern i32 g_unk00ad2c80;

struct Unk65f0d0Hdr {
    i16 count;
    i16 off;
    i32 pad4;
    char *data;
};

struct Unklb1x_65f_0d0Hdr {
    i16 count;
    i16 off;
    i32 pad4;
    char *data;
};

struct Unk65f0d0Elem {
    Unklb1x_65f_0d0Hdr *hdr;
    u8 pad4[0x14];
};

extern i32 g_unk009c41d8;

struct Unk65efe0Obj {
    char pad0[0x30];
    i32 count;
    Unk65efe0Entry *entries;
};

void FUN_006385e0(Unk65efe0Obj *obj);

// from lb1 gameapi/unk_0065e670.cpp
void FUN_006386d0(char *obj) {
    Unk65efe0Vtx v[2];
    g_unk00ad2c80--;
    char *base = *(char **)(obj + 0x140);
    if (*(char **)(obj + 0x47e8) != 0) {
        for (i32 j = 0; j < *(i32 *)(obj + 0x47ec); j++) {
            Unk65f0d0Hdr *h = (Unk65f0d0Hdr *)((*(Unk65f0d0Elem **)(obj + 0x47e8))[j].hdr);
            char *p = h->data;
            v[0].x = ((u32 *)p)[0];
            v[0].y = ((u32 *)p)[1];
            v[0].z = ((u32 *)p)[2];
            v[0].color = 0xffff0000;
            for (i32 i = 1; i < h->count; i++) {
                p += h->off;
                v[1].x = ((u32 *)p)[0];
                v[1].y = ((u32 *)p)[1];
                v[1].z = ((u32 *)p)[2];
                v[1].color = 0xffffffff;
                NuRndrLine3d((Unk6385e0Vtx *)((struct RndrVtx3d_s *)v), 0, 0);
                v[0] = v[1];
            }
        }
    }
    if (g_unk009c41d8 != 0) {
        FUN_006385e0((Unk65efe0Obj *)base);
        Unk65efe0Obj *o = *(Unk65efe0Obj **)(obj + 0x144);
        if (o != 0) {
            FUN_006385e0(o);
        }
    }
}

f32 NuLineToPointDistSqrEx(nuvec_s *start, nuvec_s *end, nuvec_s *point, nuvec_s *closest);

f32 FUN_00638800(nugspline_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2) {
    f32 distance;
    nuvec_s best_position;
    best_position.x = 1.0e9f;
    best_position.y = 1.0e9f;
    best_position.z = 1.0e9f;
    f32 best;
    i32 segment = -1;
    if (spline == NULL) {
        return 1.0e9f;
    }
    best = 1.0e9f;
    char *data = (char *)spline->pts;
    nuvec_s start = *(nuvec_s *)data;
    for (i32 i = 1; i < spline->length; i++) {
        data += spline->pt_size;
        nuvec_s end = *(nuvec_s *)data;
        nuvec_s position;
        distance = NuLineToPointDistSqrEx(&start, &end, point, &position);
        if (distance < best) {
            best = distance;
            best_position = position;
            segment = i - 1;
        }
        start = end;
    }
    if (nearest != NULL) {
        *nearest = best_position;
    }
    if ((point_1 != NULL || point_2 != NULL) && segment != -1) {
        if (NuVecDistSqr(&best_position, &spline->pts[segment], NULL) < NuVecDistSqr(&best_position, &spline->pts[segment + 1], NULL)) {
            if (point_1 != NULL) {
                *point_1 = segment;
            }
            if (point_2 != NULL) {
                *point_2 = segment + 1;
            }
        } else {
            if (point_1 != NULL) {
                *point_1 = segment + 1;
            }
            if (point_2 != NULL) {
                *point_2 = segment;
            }
        }
    }
    return best;
}

extern i32 g_unk00939eb8;
extern i32 g_unk00939ebc;
extern i32 g_unk00ad2c64;
f32 FUN_00638800(nugspline_s *spline, nuvec_s *point, nuvec_s *nearest, i32 *point_1, i32 *point_2);

void *FUN_006389a0(WORLDINFO_s *world, nuvec_s *position, f32 *distance_out, nuvec_s *nearest_out, i32 type, void **entry_out) {
    nugscn_s *scene = world->scene;
    nugspline_s *best_spline = NULL;
    EDSPLINE_s *best_entry = NULL;
    if (scene == NULL || position == NULL || type == g_unk00939ebc) {
        return NULL;
    }
    f32 distance;
    f32 best = 1.0e9f;
    i32 count = scene->spline_count;
    nuvec_s best_position;
    nuvec_s nearest;
    if (world->splines != NULL) {
        for (i32 i = 0; i < world->spline_count; i++) {
            if (type == g_unk00939eb8 || type == ((EDSPLINE_s *)world->splines)[i].index) {
                nugspline_s *spline = ((EDSPLINE_s *)world->splines)[i].src;
                distance = FUN_00638800(spline, position, &nearest, NULL, NULL);
                if (distance < best) {
                    best = distance;
                    best_position = nearest;
                    best_spline = spline;
                    best_entry = &((EDSPLINE_s *)world->splines)[i];
                }
            }
        }
    }
    if (type == g_unk00939eb8 || type == g_unk00ad2c64) {
        while (count != 0) {
            count--;
            nugspline_s *spline = &((nugspline_s *)scene->splines)[count];
            distance = FUN_00638800(spline, position, &nearest, NULL, NULL);
            if (distance < best) {
                best = distance;
                best_position = nearest;
                best_spline = spline;
                best_entry = NULL;
            }
        }
    }
    if (entry_out != NULL) {
        *entry_out = best_entry;
    }
    if (best_spline != NULL) {
        if (distance_out != NULL) {
            *distance_out = best;
        }
        if (nearest_out != NULL) {
            *nearest_out = best_position;
        }
        return best_spline;
    }
    return NULL;
}

// from lb1 gameapi/unk_0065e670.cpp
void Unk_00638b80(void) {
}

struct nuvec_s;

struct Unklb1x_65f_4b0Path {
    i16 count;
    i16 stride;
    i32 pad4;
    char *data;
};

struct Unk65f4b0Entry {
    void *path;
    u8 pad4[0x14 - 4];
    i16 id;
    u8 pad16[2];
};
