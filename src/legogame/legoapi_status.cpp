// legogame/legoapi_status.cpp: ported from saga-pc.
#include <new>
#include <stdio.h>
#include "batman.h"
#include "legoapi/core/input/gamepads.h"
#include "legoapi/items/base/collection.h"
#include "legoapi/menus/core/text.h"
#include "legoapi/menus/screens/gamestatus_lsw.h"
#include "legoapi/world/levels.h"
#include "legoapi/items/collect/minikits.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
i32 goldbrickmsgcount = 0;

extern "C" {
    STATUS_STAGE_s *FindStatusStage(i32 type) {
        i32 index;
        for (index = 0; StatusStages[index].type != -1; ++index) {
            if (StatusStages[index].type == type) {
                return &StatusStages[index];
            }
        }
        return NULL;
    }

    void StatusStage_Reset(STATUS_STAGE_s *stage) {
        if (stage != NULL) {
            stage->step = STATUS_STEP_WAITING;
            stage->step_time = 0.0f;
            stage->shown = 0;
            stage->step_duration = 1.0f;
        }
    }

    void NextStatusStage(STATUSPACKET_s *packet) {
        if (packet->stage != NULL && packet->stage->step == STATUS_STEP_WAITING && packet->stage->step_time < packet->stage_delay) {
            packet->flags_word |= 2;
            return;
        }
        if (packet->stage != NULL) {
            packet->stage->shown = 1;
        }
        packet->previous_stage_2 = packet->previous_stage;
        packet->current_gold_brick = (i8)((u8)packet->current_gold_brick + 1);
        packet->previous_stage = packet->stage;
        packet->stage = packet->next_stage;
        packet->next_stage = FindStatusStage(packet->stage_types[packet->current_gold_brick + 1]);
        while (packet->stage == NULL || packet->next_stage == NULL) {
            if (packet->stage == NULL && packet->next_stage != NULL) {
                packet->stage = packet->next_stage;
                packet->next_stage = NULL;
            }
            packet->current_gold_brick = (i8)((u8)packet->current_gold_brick + 1);
            if (packet->current_gold_brick + 1 >= packet->stage_count) {
                packet->next_stage = FindStatusStage(STATUS_STAGE_EXIT);
            } else {
                packet->next_stage = FindStatusStage(packet->stage_types[packet->current_gold_brick + 1]);
            }
        }
        StatusStage_Reset(packet->stage);
        packet->flags_word &= ~2u;
        status_prompt = 0;
        if ((packet->stage != NULL && packet->stage->type == STATUS_STAGE_SAVE) || packet->stage->type == STATUS_STAGE_EXIT) {
            ResetRumble(&packet->rumble[0]);
            ResetRumble(&packet->rumble[1]);
        }
        if (packet->stage != NULL && packet->stage->type == STATUS_STAGE_SAVE) {
            ReCalculateCompletionPoints();
        }
    }

    i32 AddGoldBrickMessage(STATUSPACKET_s *packet, i16 brick) {
        i32 count = goldbrickmsgcount;
        if (count < 16) {
            packet->gold_brick_messages[count] = brick;
            goldbrickmsgcount = count + 1;
        }
        AddToGoldBricks();
        return 1;
    }

    void AddStatusStage(STATUSPACKET_s *packet, i32 type, i32 gold_brick_enabled) {
        packet->stage_types[packet->stage_count] = (i8)(type);
        packet->gold_brick_enabled[packet->stage_count] = (u8)(gold_brick_enabled);
        ++packet->stage_count;
    }

    // from lb1 gameapi/gamestatus_lsw_unk.cpp
    void StatusPacket_Clear(STATUSPACKET_s *packet) {
        struct STATUSPACKET_LSW_s *lsw_packet = packet->lsw_packet;
        i32 (*init_callback)(struct WORLDINFO_s *arg0, struct STATUSPACKET_s *arg1) = packet->init_callback;
        i32 (*finish_callback)(struct WORLDINFO_s *arg0, struct STATUSPACKET_s *arg1, i32 arg2) = packet->finish_callback;
        f32 stage_delay = packet->stage_delay;
        void (*draw_background_callback)(struct STATUSPACKET_s *arg0) = packet->draw_background_callback;
        void (*area_callback)(struct area_data_s *area) = packet->area_callback;
        void *completed_callback = packet->completed_callback;
        void (*reset_callback)(struct STATUSPACKET_s *arg0) = packet->reset_callback;
        if (reset_callback != NULL) {
            reset_callback(packet);
        }
        memset(packet, 0, sizeof(*packet));
        packet->lsw_packet = lsw_packet;
        packet->init_callback = init_callback;
        packet->finish_callback = finish_callback;
        packet->draw_background_callback = draw_background_callback;
        packet->area_callback = area_callback;
        packet->completed_callback = completed_callback;
        packet->reset_callback = reset_callback;
        packet->stage_delay = stage_delay;
    }
}
