// legoapi/charconfig_00601fa0.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/characters/core/charconfig.h"
#include "legoapi/characters/motion/move.h"
#include "nu2api/nucore/nustring.h"
#include "nu2api/numusic/sfx.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern CHARCONFIG charconfig;

/* Defined at the end of this file; called with and without a path. */
/* MATCH-EXCEPTION: it is also called with no arguments or with a number first; those calls go through a type
 * without a prototype, as C allows no other way. */
#define CHARCONFIG_PAK_DIAGNOSTIC_UNPROTOTYPED ((void (*)(...))CharConfigPakDiagnostic)

void CC_layer(NUFPAR *parser) {
    u32 bit;
    i32 i;
    if ((charconfig.flags & CHARCONFIG_LAYERS) == 0 || charconfig.runtime->layer_count >= 32) {
        return;
    }
    if (NuFParGetWord(parser) == 0 || NuStrLen(parser->word_buffer_ptr) >= 24) {
        return;
    }
    NuStrCpy(charconfig.runtime->layers[charconfig.runtime->layer_count].name, parser->word_buffer_ptr);
    bit = NuFParGetInt(parser);
    if (bit > 31) {
        return;
    }
    for (i = 0; i < charconfig.runtime->layer_count; ++i) {
        if (charconfig.runtime->layers[i].mask_bit == (i32)bit) {
            return;
        }
    }
    charconfig.runtime->layers[charconfig.runtime->layer_count].mask_bit = (i16)bit;
    charconfig.runtime->layers[charconfig.runtime->layer_count].hierarchy_layer_index = -1;
    charconfig.runtime->layer_count++;
    charconfig.named_layers = 1;
    charconfig.runtime->make_layer_list = MakeLayerList_Name;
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
