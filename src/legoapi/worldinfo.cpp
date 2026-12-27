// legoapi/worldinfo.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include <new>
#include "decomp.h"
#include "legoapi/world/world_shared.h"
#include <stdio.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* World info, with GizmoSysClearLevelProgress (gizmo.c) before it and SetAreaPickupGravity
   (gizmopickups.c) after it. The PortalDoors functions stay in gizportal.c, which relies on C
   conversions. */

extern "C" {
    static WORLDINFO *LWORLD = &WorldInfo[0];
    WORLDINFO WorldInfo[2] = {0};

    void WorldInfo_Activate(void) {
        LOG_INFO("World activate begin: previous=%p next=%p", WORLD, LWORLD);
        WORLD = LWORLD;
        WorldInfo_Init(LWORLD);
        LOG_INFO("WorldInfo_Activate complete: world=%p", WORLD);
    }
}
