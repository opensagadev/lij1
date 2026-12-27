// legogame/radio.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/audio/radio.h"
#include "legoapi/gizmo/base/gizmo.h"
#include "legoapi/gizmo/object/gizmoblowups.h"
#include "legoapi/gizmos/object/newblowup.h"
#include "legoapi/world/world.h"
#include "nu2api/nuanimation_gen.h"
#include "nu2api/nucore/nustring.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
f32 RadioLifetime = 20.0f;

extern "C" {
    i32 radios_playing = 0;
    RADIO_ENTRY RadioEntries[8] = {0};
}

void PlayRadio(char *special_name, char *blowup_name, i32 play) {
    RADIO_ENTRY *pool = RadioEntries;
    if (special_name != NULL || blowup_name != NULL) {
        if (play != 0) {
            RADIO_ENTRY *radio;
            i32 i;
            for (i = 0, radio = pool; i < 8; ++i, ++radio) {
                if (radio->time <= 0.0f) {
                    if (blowup_name != NULL) {
                        GIZMO *gizmo = GizmoFindByName(WORLD->gizmo_sys, blowup_gizmotype_id, blowup_name);
                        if (gizmo == NULL) {
                            return;
                        }
                        radio->blowup = gizmo->blowup;
                    } else if (special_name == NULL || NuSpecialFind(WORLD->current_gscn, &radio->special, special_name, 1) == 0) {
                        return;
                    }
                    radio->time = RadioLifetime;
                    radios_playing = 1;
                    return;
                }
            }
            return;
        }
        RADIO_ENTRY *radio;
        i32 i;
        for (i = 0, radio = pool; i < 8; ++i, ++radio) {
            if (blowup_name != NULL) {
                if (radio->blowup != NULL && NuStrICmp(radio->blowup->name, blowup_name) == 0) {
                    GizmoBlowupUpdateMatrix(radio->blowup);
                    radio->blowup->status_flags |= 0x10000;
                    memset(radio, 0, sizeof(*radio));
                    return;
                }
                if (special_name != NULL) {
                    char *name = NuSpecialGetName(&radio->special);
                    if (name != NULL && NuStrICmp(name, special_name) == 0) {
                        NUMTX *source = NuSpecialGetMtx(&radio->special);
                        NUMTX *instance = NuSpecialGetInstanceMtx(&radio->special);
                        *instance = *source;
                        NuSpecialUpdate(&radio->special);
                        memset(radio, 0, sizeof(*radio));
                        return;
                    }
                }
            }
        }
    }
}
