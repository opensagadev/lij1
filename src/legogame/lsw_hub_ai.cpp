// legogame/lsw_hub_ai.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/ai/game/lsw_hub_ai.h"
#include "legoapi/gizmo/base/gizmessage.h"
#include "legoapi/world/levels/levels.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
HUB_AI_STATE HubAiMusicState = {0};
const char *HubAreaNames[10] = {"MAINROOM", "EPISODE1", "EPISODE2", "EPISODE3", "EPISODE4",
                                "EPISODE5", "EPISODE6", "JUNKYARD", "BONUS",    "BOUNTY"};

void LSW_Hub_InitAI(WORLDINFO *world) {
    i32 area;
    i32 locator;
    i32 counter;
    i32 index;
    char name[32];
    memset(&HubAiMusicState, 0, sizeof(HubAiMusicState));
    for (area = 0; area < 10; ++area) {
        HubAiMusicState.areas[area] = AISysFindArea(world->ai_sys, (char *)HubAreaNames[area]);
        HubAiMusicState.paths[area] = AISysFindPath(world->ai_sys, (char *)HubAreaNames[area]);
        for (locator = 0; locator < 4; ++locator) {
            sprintf(name, "%s_%d", HubAreaNames[area], locator + 1);
            HubAiMusicState.area_locators[area][locator] = AIPathFindLocator(world->ai_sys, name);
        }
    }
    HubAiMusicState.area = -1;
    HubAiMusicState.area_message = SetGizAIMessage(gizaimessagesys, "Area", 0.0f, NULL);
    HubAiMusicState.serving_customer_message = SetGizAIMessage(gizaimessagesys, "ServingCustomer", 0.0f, NULL);
    HubAiMusicState.counter_count = 0;
    for (counter = 0; counter < 4; ++counter) {
        sprintf(name, "CounterA_%d", counter);
        HubAiMusicState.counter_locators[0][counter] = AIPathFindLocator(world->ai_sys, name);
        sprintf(name, "CounterB_%d", counter);
        HubAiMusicState.counter_locators[1][counter] = AIPathFindLocator(world->ai_sys, name);
        if (HubAiMusicState.counter_locators[0][counter] == NULL || HubAiMusicState.counter_locators[1][counter] == NULL) {
            break;
        }
        ++HubAiMusicState.counter_count;
    }
    HubAiMusicState.serve_player = AIPathFindLocator(world->ai_sys, "ServePlayer");
    HubAiMusicState.table_count = 0;
    for (index = 0; index < 8; ++index) {
        HubAiMusicState.table_locators[index] = NULL;
    }
}
