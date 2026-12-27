// legogame/pc/openautomate_unk.cpp: ported from lb1 (tools/mapping/port.py).

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

void PCSoundAlreadyPlayingHook(void) {
}

extern "C" void PCSoundFailure(void) {
}
