// legogame/powerup_unk.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/numath/nurand.h"
#include "lb1/legogame/game_types.h"
#include "lb1/legogame/worldinfo_unk.h"
#include <string.h>
// GLOBAL: LEGOINDY 0x00933e94
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOINDY 0x00aae1f0
extern char *Player[2];

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *pos, i32 type, i32 variant, GameObject_s *object, i32 flags);

extern "C" void FUN_0048be00(i32 a, void *out);

// FUNCTION: LEGOINDY 0x0048c490
void FUN_0048c490(char *obj) {
    char buf[0x2c];
    if (netclient == 0 && (*(u32 *)(obj + 0x148) & 0x200)) {
        char *p = Player[0];
        i32 ea = p && (p[0x1fc] & 0x80);
        i32 eb = Player[1] && (Player[1][0x1fc] & 0x80);
        if (ea) {
            if (eb) {
                p = Player[qrand() / 0x8000];
            }
        } else if (eb) {
            p = Player[1];
        } else {
            return;
        }
        if (p) {
            FUN_0048be00(*(i16 *)(obj + 0x142), buf);
            GizmoPickup_CollectCoin(WORLD, (nuvec_s *)(obj + 0x30), *(u8 *)(buf + 0x25), *(u8 *)(buf + 0x16), (GameObject_s *)p, 1);
        }
    }
}
