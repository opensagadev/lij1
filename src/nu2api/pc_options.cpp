// nu2api/pc_options.cpp: ported from saga-pc (tools/mapping/port.py).
#include "nu2api/nuwin32/pcapi.h"
#include <stdio.h>
#include <shlobj.h>
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern "C" {}

// FUNCTION: LEGOINDY 0x0051d6e0
void PC_WINDOW_OPTIONS::SetDofEnabled(u8 value) {
    dofenabled = value;
}
