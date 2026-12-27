// legoapi/episodes.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "legoapi/world/levels/episode.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

extern "C" {
    EPISODEDATA *EDataList = 0;
    i32 EPISODECOUNT = 0;
}

i32 Episode_ContainsArea(i32 area_id, i32 *area_index) {
    i32 i;
    i32 j;
    for (i = 0; i < EPISODECOUNT; ++i) {
        EPISODEDATA *episode = &EDataList[i];
        for (j = 0; j < episode->area_count; ++j) {
            if (episode->area_ids[j] == area_id) {
                if (area_index != NULL) {
                    *area_index = j;
                }
                return i;
            }
        }
    }
    if (area_index != NULL) {
        *area_index = -1;
    }
    return -1;
}

extern "C" {}

extern "C" i32 Episode_FindByArea(i32 area) {
    for (i32 episode = 0; episode < EPISODECOUNT; ++episode) {
        for (i32 i = 0; i < EDataList[episode].area_count; ++i) {
            if (EDataList[episode].area_ids[i] == area) {
                return episode;
            }
        }
    }
    return -1;
}

extern "C" {}
