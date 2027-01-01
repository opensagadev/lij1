// legoapi/charconfig.cpp: ported from saga-pc.
#include <new>
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/motion/move.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
CHARCONFIG charconfig = {0};

/* Defined at the end of this file; called with and without a path. */
/* MATCH-EXCEPTION: it is also called with no arguments or with a number first; those calls go through a type
 * without a prototype, as C allows no other way. */
#define CHARCONFIG_PAK_DIAGNOSTIC_UNPROTOTYPED ((void (*)(...))CharConfigPakDiagnostic)

static i32 CC_ReadNumericLayerMask(NUFPAR *parser, u32 *mask) {
    i32 count = 0;
    *mask = 0;
    while (NuFParGetWord(parser) != 0) {
        u32 layer = (u32)NuAToI(parser->word_buffer_ptr);
        if (layer <= 31) {
            *mask |= 1u << layer;
            ++count;
        }
    }
    return count;
}

static i32 CC_ReadNamedLayerMask(NUFPAR *parser, u32 *mask) {
    i32 count = 0;
    *mask = 0;
    while (NuFParGetWord(parser) != 0) {
        i32 layer = LayerFromName(charconfig.runtime, parser->word_buffer_ptr);
        if (layer != -1) {
            *mask |= 1u << layer;
            ++count;
        }
    }
    return count;
}

i32 CC_ReadLayerMask(NUFPAR *parser, u32 *mask) {
    if (charconfig.named_layers == 0) {
        return CC_ReadNumericLayerMask(parser, mask);
    }
    return CC_ReadNamedLayerMask(parser, mask);
}

void CC_layers_special(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->layer_mask_special;
    i32 count = CC_ReadLayerMask(parser, mask);
    if (count != 0) {
        charconfig.runtime->layer_mask = charconfig.runtime->layer_mask_medium = charconfig.runtime->layer_mask_low =
            charconfig.runtime->layer_mask_dead = charconfig.runtime->layer_mask_special;
    }
}

void CC_layers_high(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->layer_mask;
    i32 count = CC_ReadLayerMask(parser, mask);
    if (count != 0) {
        charconfig.runtime->layer_mask_medium = charconfig.runtime->layer_mask_low = charconfig.runtime->layer_mask;
    }
}

void CC_layers_medium(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->layer_mask_medium;
    i32 count = CC_ReadLayerMask(parser, mask);
    if (count != 0) {
        charconfig.runtime->layer_mask_low = charconfig.runtime->layer_mask_medium;
    }
}

void CC_layers_low(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->layer_mask_low;
    i32 count = CC_ReadLayerMask(parser, mask);
}

void CC_layers_dead(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->layer_mask_dead;
    i32 count = CC_ReadLayerMask(parser, mask);
}

void CC_ride_layersoff(NUFPAR *parser) {
    u32 *mask = &charconfig.runtime->ride_layers_off;
    i32 count = CC_ReadLayerMask(parser, mask);
}

/* Reads the next word as a locator index; zero when the line has no more words. */
// MATCH-EXCEPTION: the original inlines this reader into both callers with no out-of-line copy and without
// rotating the loop; a static inline function leaves a COMDAT in the object, so it is written as a macro.
#define CC_READ_LOCATOR_INDEX(parser, locator) (NuFParGetWord(parser) == 0 ? 0 : (*(locator) = NuAToI((parser)->word_buffer_ptr), 1))

#ifdef __cplusplus
extern "C" {
#endif
#ifdef __cplusplus
}
#endif
