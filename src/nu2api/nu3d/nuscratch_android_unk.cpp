// nu2api/nu3d/nuscratch_android_unk.cpp: ported from lb1.
#include "lb1/nu2api/nu3d/nu3d_types.h"
#include <stddef.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
u8 PS2_SCRATCH_BASE[0x4000];
static u8 *ps2_scratch_free = PS2_SCRATCH_BASE;

struct BGPROC_HANDLER {
    BGPROC_HANDLER *next;  // 0x0
    u32 unk4;              // 0x4
    void (*handler)(void); // 0x8
};

extern i32 PcHandlersRunning;
extern BGPROC_HANDLER *PcFrameHandlers;
extern i32 g_unk009d0bec;
extern i32 PcVBlankHandlersEnabled;
extern BGPROC_HANDLER *PcVBlankHandlers;
extern volatile i32 g_unk009d0c24;

i32 BgProcRunHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    for (handler = PcFrameHandlers; handler != NULL; handler = handler->next) {
        handler->handler();
    }
    PcHandlersRunning = 0;
    return 1;
}

void Unk_00520d00(void) {
}

void Unk_00520d10(void) {
}

void Unk_00520d20(void) {
}

void Unk_00520d30(void) {
}

i32 PcRunVBlankHandlers(void) {
    BGPROC_HANDLER *handler;

    PcHandlersRunning = 1;
    ++g_unk009d0c24;
    if (PcVBlankHandlersEnabled) {
        for (handler = PcVBlankHandlers; handler != NULL; handler = handler->next) {
            handler->handler();
        }
    }
    PcHandlersRunning = 0;
    return 1;
}

void Unk_00520da0(void) {
}

void Unk_00520db0(void) {
}

void Unk_00520dc0(void) {
    if (PcVBlankHandlersEnabled) {
        PcRunVBlankHandlers();
    }
}

void Unk_00520dd0(void) {
    if (g_unk009d0bec) {
        BgProcRunHandlers();
    }
}

void Unk_00520de0(void) {
}

void Unk_00520df0(void) {
}

void NuScratchReset(void) {
    ps2_scratch_free = PS2_SCRATCH_BASE;
}

extern "C" void *NuScratchAlloc32(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 3) & ~3);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc64(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 7) & ~7);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

void *NuScratchAlloc128(i32 size) {
    u8 *previous = ps2_scratch_free;
    u8 *allocation = (u8 *)(((u32)ps2_scratch_free + 15) & ~15);
    ps2_scratch_free = allocation + ((size + 3) & ~3);
    *(u8 **)ps2_scratch_free = previous;
    ps2_scratch_free += sizeof(previous);
    return allocation;
}

extern "C" void NuScratchRelease(void) {
    ps2_scratch_free = *(u8 **)((u32)ps2_scratch_free - sizeof(ps2_scratch_free));
}

// TCS layout, from saga-pc gameapi/edtools/edui.h

extern "C" i32 GamePadReadBackend(struct FRAME_PAD *pad, i32 ignored);

void Unk_00520eb0(void) {
}

void Unk_00520ec0(void) {
}

void Unk_00520ed0(void) {
}

void Unk_00520ee0(void) {
}

i32 Unk_00520ef0(void) {
    return -1;
}

i32 Unk_00520f00(void) {
    return 1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuDebugPadRead(FRAME_PAD *pad) {
    return GamePadReadBackend(pad, -1);
}

void Unk_00520f20(void) {
}

void Unk_00520f30(void) {
}

void Unk_00520f40(void) {
}

void Unk_00520f50(void) {
}

i32 Unk_00520f60(void) {
    return 0;
}

void Unk_00520f70(void) {
}

// One half of a 16-byte PS2 DMA tag: the transfer words, then the two VIF
// codes.
struct DmaTagHalfPc {
    u32 word0;
    u32 word1;
};

struct DmaTagPc {
    DmaTagHalfPc transfer;
    DmaTagHalfPc vif_codes;
};

DmaTagPc g_dmaTag00921d00 = {{0x60000000}};

extern u32 *g_dmaPacket009d0b90;

void Unk_00520f80(void) {
}

void Unk_00520f90(void) {
}

// name is a pairing hint (saga-pc-guess): verify
u32 *FUN_00520fa0(u32 *end) {
    *(u16 *)g_dmaPacket009d0b90 = (u16)((u32)((u8 *)end - (u8 *)g_dmaPacket009d0b90) / 16 - 1);
    g_dmaPacket009d0b90 = 0;
    return end;
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
u32 *FUN_00520fd0(u32 *packet, u32 vif_code0, u32 vif_code1) {
    DmaTagPc *tag = (DmaTagPc *)packet;
    DmaTagHalfPc vif_codes = {vif_code0, vif_code1};
    g_dmaPacket009d0b90 = packet;
    tag->transfer = g_dmaTag00921d00.transfer;
    tag->vif_codes = vif_codes;
    g_dmaTag00921d00.vif_codes = vif_codes;
    return packet + 4;
}

void Unk_00521010(void) {
}

extern i32 g_unk009ccb78;

i32 Unk_00521020(void) {
    return g_unk009ccb78;
}

void Unk_00521030(void) {
}

i32 Unk_00521040(void) {
    return 0;
}

extern i32 g_unk009d0c14;

void Unk_00521050(void) {
    g_unk009d0c14 = 1;
}

extern NUMTX g_unk009d0b98;

void Unk_00521060(NUVEC *out, NUVEC *in) {
    out->x = in->z * g_unk009d0b98.m20 + (in->x * g_unk009d0b98.m00 + in->y * g_unk009d0b98.m10) + g_unk009d0b98.m30;
    out->y = in->z * g_unk009d0b98.m21 + (in->x * g_unk009d0b98.m01 + in->y * g_unk009d0b98.m11) + g_unk009d0b98.m31;
    out->z = in->z * g_unk009d0b98.m22 + (in->x * g_unk009d0b98.m02 + in->y * g_unk009d0b98.m12) + g_unk009d0b98.m32;
}

i32 Unk_005210e0(void) {
    return 0;
}

i32 Unk_005210f0(void) {
    return 0;
}

void Unk_00521100(void) {
}

void Unk_00521110(void) {
}

// from saga-pc nu2api/nuwin32/Stubs.cpp
i32 NuPs2ApplyDeadZone(i32 v, i32 deadrng) {
    i32 dx;

    v -= 128;
    if (v > deadrng) {
        dx = (v - deadrng) * 127 / (127 - deadrng);
    } else if (v < -deadrng) {
        dx = (v + deadrng) * 127 / (127 - deadrng);
    } else {
        dx = 0;
    }
    return dx;
}

i32 Unk_00521160(void) {
    return 1;
}

i32 Unk_00521170(void) {
    return 1;
}

void Unk_00521180(void) {
}

void Unk_00521190(void) {
}

i32 Unk_005211a0(void) {
    return 0;
}

i32 Unk_005211b0(void) {
    return 0;
}

i32 Unk_005211c0(void) {
    return 0;
}

i32 Unk_005211d0(void) {
    return 0;
}

i32 Unk_005211e0(void) {
    return 0;
}

void Unk_005211f0(void) {
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/Stubs.cpp
extern "C" i32 fun_lb1x006decf0(i32 *value) {
    *value = 0;
    return 0;
}

struct PCStringEntry {
    i32 id;          // 0x00
    const char *str; // 0x04
};

PCStringEntry g_pcStrings_lang3[39] = {{0, "Quit"},
                                       {1, "Quit to Windows"},
                                       {2, "Quit to Demos Menu"},
                                       {3, "Return to game"},
                                       {4, "Low"},
                                       {5, "Medium"},
                                       {6, "High"},
                                       {7, "Resume"},
                                       {8, "Accept"},
                                       {10, "Back"},
                                       {9, "Decline"},
                                       {11, "Yes"},
                                       {12, "No"},
                                       {13, "OK"},
                                       {14, "Cancel"},
                                       {15, "On"},
                                       {16, "Off"},
                                       {17, "Reset To Defaults"},
                                       {18, "Video Settings"},
                                       {19, "Screen Resolution"},
                                       {20, "Refresh Rate"},
                                       {21, "Vertical Sync"},
                                       {22, "Aspect Ratio"},
                                       {23, "Enhanced Graphics"},
                                       {24, "From Screen-Res"},
                                       {25, "Use current settings"},
                                       {26, "Texture Quality"},
                                       {27, "Revert"},
                                       {28, "You must restart the game for these changes to take effect!"},
                                       {29, "Effects Settings"},
                                       {30, "FSAA"},
                                       {31, "Externally Set"},
                                       {32, "Shadows"},
                                       {33, "Bloom"},
                                       {34, "Depth of Field"},
                                       {35, "Speed Blur"},
                                       {36, "Dynamic Light Quality"},
                                       {37, "Edge AA"},
                                       {38}};
PCStringEntry g_pcStrings_default[39] = {{0, "Quit"},
                                         {1, "Quit to Windows"},
                                         {2, "Quit to Demos Menu"},
                                         {3, "Return to game"},
                                         {4, "Low"},
                                         {5, "Medium"},
                                         {6, "High"},
                                         {7, "Resume"},
                                         {8, "Accept"},
                                         {9, "Decline"},
                                         {10, "Back"},
                                         {11, "Yes"},
                                         {12, "No"},
                                         {13, "OK"},
                                         {14, "Cancel"},
                                         {15, "On"},
                                         {16, "Off"},
                                         {17, "Reset To Defaults"},
                                         {18, "Video Settings"},
                                         {19, "Screen Resolution"},
                                         {20, "Refresh Rate"},
                                         {21, "Vertical Sync"},
                                         {22, "Aspect Ratio"},
                                         {23, "Enhanced Graphics"},
                                         {24, "From Screen-Res"},
                                         {25, "Use current settings"},
                                         {26, "Texture Quality"},
                                         {27, "Revert"},
                                         {28, "You must restart the game for these changes to take effect!"},
                                         {29, "Effects Settings"},
                                         {30, "FSAA"},
                                         {31, "Externally Set"},
                                         {32, "Shadows"},
                                         {33, "Bloom"},
                                         {34, "Depth of Field"},
                                         {35, "Speed Blur"},
                                         {36, "Dynamic Light Quality"},
                                         {37, "Edge AA"},
                                         {38}};
PCStringEntry g_pcStrings_lang5[39] = {{0, "Quitter"},
                                       {1, "Revenir sous Windows"},
                                       {2, "Quitter au menu D\xc3\xa9mo"},
                                       {3, "Reprendre la partie"},
                                       {4, "Faible"},
                                       {5, "Moyenne"},
                                       {6, "Elev\xc3\xa9"
                                           "e"},
                                       {7, "Reprendre"},
                                       {8, "Accepter"},
                                       {9, "Refuser"},
                                       {10, "Retour"},
                                       {11, "Oui"},
                                       {12, "Non"},
                                       {13, "OK"},
                                       {14, "Annuler"},
                                       {15, "Avec"},
                                       {16, "Sans"},
                                       {17, "Param\xc3\xa8tres par d\xc3\xa9"
                                            "faut"},
                                       {18, "Param\xc3\xa8tres vid\xc3\xa9o"},
                                       {19, "R\xc3\xa9solution"},
                                       {20, "Taux de rafra\xc3\xae"
                                            "chissement"},
                                       {21, "Synchronisation verticale"},
                                       {22, "Format"},
                                       {23, "Graphismes am\xc3\xa9lior\xc3\xa9s"},
                                       {24, "R\xc3\xa9solution \xc3\xa9"
                                            "cran"},
                                       {25, "Utiliser les param\xc3\xa8tres actuels"},
                                       {26, "Qualit\xc3\xa9 Textures"},
                                       {27, "Inverser"},
                                       {28, "Vous devez red\xc3\xa9marrer le jeu pour que ces changements prennent effet."},
                                       {29, "Param\xc3\xa8tres d'effets"},
                                       {30, "FSAA"},
                                       {31, "D\xc3\xa9"
                                            "fini en externe"},
                                       {32, "Ombres"},
                                       {33, "Luminosit\xc3\xa9"},
                                       {34, "Distance d'affichage"},
                                       {35, "Flou (effet de vitesse)"},
                                       {36, "Qualit\xc3\xa9 lumi\xc3\xa8re dynamique"},
                                       {37, "Lissage des ar\xc3\xaates"},
                                       {38}};

PCStringEntry g_pcStrings_lang4[39] = {{0, "Ende"},
                                       {1, "Zur\xc3\xbc"
                                           "ck zu Windows"},
                                       {2, "Schlie\xc3\x9f"
                                           "en und zum Demo-Men\xc3\xbc"},
                                       {3, "Zur\xc3\xbc"
                                           "ck zum Spiel"},
                                       {4, "Gering"},
                                       {5, "Mittel"},
                                       {6, "Hoch"},
                                       {7, "Fortsetzen"},
                                       {8, "Annehmen"},
                                       {9, "Ablehnen"},
                                       {10, "Zur\xc3\xbc"
                                            "ck"},
                                       {11, "Ja"},
                                       {12, "Nein"},
                                       {13, "OK"},
                                       {14, "Abbrechen"},
                                       {15, "Ein"},
                                       {16, "Aus"},
                                       {17, "Zur\xc3\xbc"
                                            "cksetzen auf Standardwerte"},
                                       {18, "Grafikeinstellungen"},
                                       {19, "Bildschirmaufl\xc3\xb6sung"},
                                       {20, "Bildwiederholfrequenz"},
                                       {21, "Vertikales Synchr."},
                                       {22, "Seitenverh\xc3\xa4ltnis"},
                                       {23, "Erh\xc3\xb6hte Graphiken"},
                                       {24, "Aufl\xc3\xb6sung"},
                                       {25, "Aktuelle Einstellungen verwenden"},
                                       {26, "Qualit\xc3\xa4t der Texturen"},
                                       {27, "Umkehren"},
                                       {28, "Du musst das Spiel erneut starten, damit diese \xc3\x84nderungen in Kraft treten."},
                                       {29, "Effekteinstellungen"},
                                       {30, "FSAA"},
                                       {31, "Extern konfiguriert"},
                                       {32, "Schatten"},
                                       {33, "Bloomeffekt"},
                                       {34, "Sch\xc3\xa4rfentiefe"},
                                       {35, "Geschwindigkeitsunsch\xc3\xa4rfe"},
                                       {36, "Qualit\xc3\xa4t der dynamischen Beleuchtungsverh\xc3\xa4ltnisse"},
                                       {37, "Kantengl\xc3\xa4ttung"},
                                       {38}};
PCStringEntry g_pcStrings_lang7[39] = {{0, "Esci"},
                                       {1, "Torna a Windows"},
                                       {2, "Esci al Menu Demo"},
                                       {3, "Torna al gioco"},
                                       {4, "Bassa"},
                                       {5, "Media"},
                                       {6, "Alta"},
                                       {7, "Riprendi"},
                                       {8, "Accetta"},
                                       {9, "Annulla"},
                                       {10, "Indietro"},
                                       {11, "S\xc3\xac"},
                                       {12, "No"},
                                       {13, "OK"},
                                       {14, "Annulla"},
                                       {15, "On"},
                                       {16, "Off"},
                                       {17, "Impostazioni predefinite"},
                                       {18, "Video"},
                                       {19, "Risoluzione schermo"},
                                       {20, "Frequenza di aggiornamento"},
                                       {21, "Sincronizzazione verticale"},
                                       {22, "Rapporto"},
                                       {23, "Grafica migliorata"},
                                       {24, "Da risoluzione"},
                                       {25, "Usa impostazioni attuali"},
                                       {26, "Qualit\xc3\xa0 texture"},
                                       {27, "Ripristina"},
                                       {28, "Devi riavviare il gioco affinch\xc3\xa9 le modifiche abbiano effetto."},
                                       {29, "Effetti"},
                                       {30, "FSAA"},
                                       {31, "Impostato esternamente"},
                                       {32, "Ombre"},
                                       {33, "Luminosit\xc3\xa0"},
                                       {34, "Profondit\xc3\xa0 di campo"},
                                       {35, "Sfumatura movimento"},
                                       {36, "Qualit\xc3\xa0 luci dinamiche"},
                                       {37, "Edge AA"},
                                       {38}};
PCStringEntry g_pcStrings_lang6[39] = {{0, "Salir"},
                                       {1, "Salir a Windows"},
                                       {2, "Salir al menu del demo"},
                                       {3, "Volver al juego"},
                                       {4, "Baja"},
                                       {5, "Media"},
                                       {6, "Alta"},
                                       {7, "Reanudar"},
                                       {8, "Aceptar"},
                                       {9, "Rechazar"},
                                       {10, "Atr\xc3\xa1s"},
                                       {11, "S\xc3\xad"},
                                       {12, "No"},
                                       {13, "Aceptar"},
                                       {14, "Cancelar"},
                                       {15, "S\xc3\xad"},
                                       {16, "No"},
                                       {17, "Restablecer predeterminados"},
                                       {18, "Ajustes de v\xc3\xad"
                                            "deo"},
                                       {19, "Resoluci\xc3\xb3n"},
                                       {20, "Tasa de actualizaci\xc3\xb3n"},
                                       {21, "Sincronizaci\xc3\xb3n vertical"},
                                       {22, "Relaci\xc3\xb3n de aspecto"},
                                       {23, "Gr\xc3\xa1"
                                            "ficos mejorados"},
                                       {24, "R. pantalla"},
                                       {25, "Usar ajustes de actuales"},
                                       {26, "Calidad de textura"},
                                       {27, "Revertir"},
                                       {28, "Debes reiniciar el juego para que estos cambios tengan efecto"},
                                       {29, "Ajustes de efectos"},
                                       {30, "AAPC"},
                                       {31, "Ajustado externamente"},
                                       {32, "Sombras"},
                                       {33, "Bloom"},
                                       {34, "Profundidad de campo"},
                                       {35, "Distorsi\xc3\xb3n de velocidad"},
                                       {36, "Calidad de luz din\xc3\xa1mica"},
                                       {37, "Suavizado de bordes"},
                                       {38}};
PCStringEntry g_pcStrings_lang10[39] = {{0, "Forlad"},
                                        {1, "Forlad til Windows"},
                                        {2, "Slut og g\xc3\xa5 til Demo-menuen"},
                                        {3, "Vend tilbage til spillet"},
                                        {4, "Lav"},
                                        {5, "Mellem"},
                                        {6, "H\xc3\xb8j"},
                                        {7, "Genoptag"},
                                        {8, "Accepter"},
                                        {9, "Afsl\xc3\xa5"},
                                        {10, "Tilbage"},
                                        {11, "Ja"},
                                        {12, "Nej"},
                                        {13, "OK"},
                                        {14, "Annuller"},
                                        {15, "Til"},
                                        {16, "Fra"},
                                        {17, "Nulstil"},
                                        {18, "Grafikindstillinger"},
                                        {19, "Sk\xc3\xa6rmopl\xc3\xb8sning"},
                                        {20, "Billedfrekvens"},
                                        {21, "Sk\xc3\xa6rmopdatering"},
                                        {22, "St\xc3\xb8rrelsesforhold"},
                                        {23, "Forbedret grafik"},
                                        {24, "Fra sk\xc3\xa6rmopl\xc3\xb8sning"},
                                        {25, "Brug nuv\xc3\xa6rende grafikindstillinger"},
                                        {26, "Teksturkvalitet"},
                                        {27, "Vend tilbage"},
                                        {28, "Du skal genstarte spillet for at \xc3\xa6ndringerne tr\xc3\xa6"
                                             "der i kraft."},
                                        {29, "Effektindstilling"},
                                        {30, "Anti-aliasing, fuld sk\xc3\xa6rm"},
                                        {31, "Ekstern"},
                                        {32, "Skygger"},
                                        {33, "Bloom"},
                                        {34, "Synsdybde"},
                                        {35, "Sl\xc3\xb8ring"},
                                        {36, "Dynamisk lys-kvalitet"},
                                        {37, "Kant-AA"},
                                        {38}};

i32 NuLanguageGet(void);
extern const char *g_pcStringTable[38];
extern i32 g_pcStringsInit;

// from lb1 nu2api/nu3d/unk_00528c90.cpp
void PCInitStrings(void) {
    PCStringEntry *e = g_pcStrings_default;

    switch (NuLanguageGet()) {
        case 3:
            e = g_pcStrings_lang3;
            break;
        case 5:
            e = g_pcStrings_lang5;
            break;
        case 4:
            e = g_pcStrings_lang4;
            break;
        case 7:
            e = g_pcStrings_lang7;
            break;
        case 6:
            e = g_pcStrings_lang6;
            break;
        case 10:
            e = g_pcStrings_lang10;
            break;
    }
    memset(g_pcStringTable, 0, sizeof(g_pcStringTable));
    while (e->str != 0) {
        g_pcStringTable[e->id] = e->str;
        e++;
    }
    g_pcStringsInit = 1;
}

// from lb1 nu2api/nu3d/unk_00528cb0.cpp
void Unk_00521350(void) {
}

// from lb1 nu2api/nu3d/unk_00528cb0.cpp
void Unk_00521360(void) {
}

struct Unk_00521390_s {
    u8 unk_00[0x438];
    u8 value; // 0x438
    u8 Get();
};
