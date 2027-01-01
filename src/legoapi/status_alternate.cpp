// legoapi/status_alternate.cpp: ported from saga-pc.
#include <new>
#include "legoapi/menus/core/text.h"
#include "legoapi/misc/utilities.h"
#include "legogame/gamestatus.h"
#include <stdio.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* A second status-screen stage set, registered from the non-LSW branch of
   LoadPermData. The functions below compile to the same code as their LSW
   counterparts; the stage type in each comment comes from its stage table. */

extern "C" {
    static f32 StatusAltScale = 1.0f;
    static f32 StatusAltTitleY = 0.5f;

    void Coins_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void Stage6_Alt_Skip(STATUS_STAGE_s *, STATUSPACKET_s *);

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *, STATUSPACKET_s *, i32);

    void Fade_Alt_Update(STATUS_STAGE_s *, STATUSPACKET_s *, f32);

    void Unk_00473c00(void) {
    }

    void Unk_00473c10(void) {
    }

    static f32 StatusAltTextScale = StatusAltScale;

    /* Stage type 6. */
    void Stage6_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        if (stage->step == STATUS_STEP_START) {
            stage->step = STATUS_STEP_RUNNING;
        }
        NextStatusStage(packet);
        if (packet->stage->type == 7) {
            NextStatusStage(packet);
        }
    }

    /* Stage type 12. */
    void Fade_Alt_Update(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, f32 elapsed) {
        switch (stage->step) {
            case STATUS_STEP_START:
                stage->step = STATUS_STEP_RUNNING;
                stage->step_time = 0.0f;
                stage->step_duration = 0.6f;
                break;
            case STATUS_STEP_RUNNING: {
                f32 accumulated = stage->step_time;
                accumulated += elapsed;
                stage->step_time = accumulated;
                if (stage->step_time >= stage->step_duration) {
                    FinishStatusPacket(packet->prompt_choice);
                }
                break;
            }
        }
    }

    /* Stage type 3. */
    void Coins_Alt_Skip(STATUS_STAGE_s *stage, STATUSPACKET_s *packet) {
        u32 remaining;
        remaining = packet->coins_remaining[0] + packet->coins_remaining[1];
        IncreaseScore(packet->score, remaining, 0);
        packet->coins_remaining[0] = 0;
        packet->coins_remaining[1] = 0;
        NextStatusStage(packet);
    }

    void BonusComplete_Alt_Draw(STATUS_STAGE_s *stage, STATUSPACKET_s *packet, i32 current) {
        if (current == 0) {
            return;
        }
        if (stage->step > STATUS_STEP_START && packet->newly_completed != 0) {
            f32 alpha;
            if (stage->step_time < 0.5f) {
                alpha = (f64)stage->step_time * 2.0;
            } else if (stage->step_time < 3.5) {
                alpha = 1.0f;
            } else {
                alpha = 1.0 - ((f64)stage->step_time - 3.5) * 2.0;
            }
            if (alpha > 0.0f) {
                i32 opacity = (i32)((f64)alpha * 128.0);
                SmartTextEx(TTab[dat_00880728], 0.0f, StatusAltTitleY, 1.0f, StatusAltTextScale, StatusAltTextScale, StatusAltTextScale, 0,
                            (u8)StatusRed, (u8)StatusGreen, (u8)StatusBlue, 1.7f, 1, NULL, 0, (u32)opacity);
            }
        }
    }
}

f32 Fabs_00475060(f32 f) {
    f32 result;
    *(i32 *)&result = *(i32 *)&f & 0x7fffffff;
    return result;
}
