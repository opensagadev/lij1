// legogame/pcgame.cpp: ported from lb1.
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/numath/nuinline_unk.h"
#include "nu2api/nucore/nuvuvec.h"
#include "nu2api/PCInput.h"
#include "lb1/nu2api/nucore/numem.h"
#include "lb1/nu2api/numath/nutrig_unk.h"

SAGA_DEFINE_VUVEC_CONSTANTS()
extern const i32 g_unk0081df6c = 5;
extern const i32 g_unk0081df70 = 8;
extern const i32 g_unk0081df74 = 14;
extern const i32 g_unk0081df78 = 4;
extern const i32 g_unk0081df7c = 12;

extern "C" i16 tACCEPT;
extern i16 g_unk009c5274;
extern i16 g_unk009c5bb4;
extern i16 g_unk009c5bb8;
extern i16 g_unk009c5bc0;
extern i16 g_unk009c5bc4;
extern i16 g_unk009c5bbc;
extern i16 g_unk009c5634;
extern i16 g_unk009c5638;
extern i16 g_unk009c563c;
extern i16 g_unk009c5640;
extern i16 g_unk009c5644;
extern i16 g_unk009c5648;
extern i16 g_unk009c564c;
extern i16 g_unk009c5650;
extern i16 g_unk009c5654;
extern i16 g_unk009c5658;
extern i16 g_unk009c565c;
extern i16 g_unk009c5bc8;
extern i16 g_unk009c5bcc;
extern i16 g_unk009c5bd0;
extern i16 g_unk009c5bd4;
extern i16 g_unk009c5bf8;
extern i16 g_unk009c5278;
extern i16 g_unk009c527c;
extern i16 g_unk009c5bd8;
extern i16 g_unk009c5bdc;
extern i16 g_unk009c5be0;
extern i16 g_unk009c5be4;
extern i16 g_unk009c5be8;
extern i16 g_unk009c5bec;
extern i16 g_unk009c5bf0;
extern i16 g_unk009c5bf4;
extern i16 g_unk009c5bfc;
extern i16 g_unk009c5c00;
extern i16 g_unk009c5c04;
extern i16 g_unk009c5680;
extern i16 g_unk009c567c;
extern i16 g_unk009c5674;
extern i16 g_unk009c5678;
extern i16 g_unk009c56b0;
extern i16 g_unk009c5b78;
extern i16 g_unk009c5b74;
extern i16 g_unk0098e538;
extern i16 g_unk0098e53c;

i16 *PcControlTextIds[45] = {&tACCEPT,       &g_unk009c5274, &g_unk009c5bb4, &g_unk009c5bb8, &g_unk009c5bc0, &g_unk009c5bc4, &g_unk009c5bbc,
                             &g_unk009c5634, &g_unk009c5638, &g_unk009c563c, &g_unk009c5640, &g_unk009c5644, &g_unk009c5648, &g_unk009c564c,
                             &g_unk009c5650, &g_unk009c5654, &g_unk009c5658, &g_unk009c565c, &g_unk009c5bc8, &g_unk009c5bcc, &g_unk009c5bd0,
                             &g_unk009c5bd4, &g_unk009c5bf8, &g_unk009c5278, &g_unk009c527c, &g_unk009c5bd8, &g_unk009c5bdc, &g_unk009c5be0,
                             &g_unk009c5be4, &g_unk009c5be8, &g_unk009c5bec, &g_unk009c5bf0, &g_unk009c5bf4, &g_unk009c5bfc, &g_unk009c5c00,
                             &g_unk009c5c04, &g_unk009c5680, &g_unk009c567c, &g_unk009c5674, &g_unk009c5678, &g_unk009c56b0, &g_unk009c5b78,
                             &g_unk009c5b74, &g_unk0098e538, &g_unk0098e53c};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_ITEM { // size 0x8
    u8 kind;             // 0x0
    u8 command;          // 0x1
    u8 label;            // 0x2

    union { // size 0x1
        u8 flags;

        struct {                     // size 0x1
            u8 port_mode : 3;        // 0x3:0
            u8 flag_08 : 1;          // 0x3:3
            u8 flag_10 : 1;          // 0x3:4
            u8 unbound_player1 : 1;  // 0x3:5
            u8 unbound_player2 : 1;  // 0x3:6
            u8 unbound_selected : 1; // 0x3:7
        };
    }; // 0x3

    f32 pulse; // 0x4
};

PC_CONTROL_ITEM g_unk009040b8[25] = {
    {0, 0, 7, {1}}, {0, 1, 8, {2}}, {0, 2, 9, {3}}, {0, 3, 10, {4}}, {0, 12, 11}, {0, 13, 12}, {0, 14, 13},    {0, 15, 14}, {0, 16, 16},
    {0, 18, 15},    {0, 23, 17},    {0, 4, 18},     {0, 5, 19},      {0, 6, 20},  {0, 7, 21},  {0, 8, 36},     {0, 10, 37}, {0, 11, 38},
    {0, 9, 39},     {2, 0, 22},     {4, 0, 3},      {4, 0, 40},      {4},         {4, 0, 1},   {255, 255, 255}};
PC_CONTROL_ITEM *PcControlRows[2] = {g_unk009040b8};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_ROW {     // size 0xc
    i32 count;              // 0x0
    i32 selected;           // 0x4
    PC_CONTROL_ITEM *items; // 0x8
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_TEXT { // size 0x128

    PC_CONTROL_TEXT() {
    }

    char text[0x100];  // 0x000
    f32 fade;          // 0x100
    f32 x;             // 0x104
    f32 y;             // 0x108
    f32 z;             // 0x10c
    f32 x_scale;       // 0x110
    f32 y_scale;       // 0x114
    f32 wrap_width;    // 0x118
    u32 colour;        // 0x11c
    u32 key;           // 0x120
    i8 alignment;      // 0x124
    u8 refreshed;      // 0x125
    u8 unknown_126[2]; // 0x126
};

typedef struct numtl_s {
    u8 pad0[0x2c4 - 0x0];
} NUMTL;

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_CONFIG {                  // size 0x14
    struct vufnt_s *font;                   // 0x00
    void (*draw_background)(f32, f32, f32); // 0x04
    PC_CONTROL_ITEM **rows;                 // 0x08
    void (*play_sound)(i32);                // 0x0c
    const char *blocked_keys;               // 0x10
};

struct FRAME_PAD {
    char pad0[0x70];
    u32 digital_buttons; // 0x70
    char pad74[0x92 - 0x74];
    u8 analog_left_x; // 0x92
    u8 analog_left_y; // 0x93
};

// TCS layout, from saga-pc gameapi/apitext.h
struct PC_CONTROL_SCREEN {                  // size 0xec4
    i32 result;                             // 0x000
    i32 player_count;                       // 0x004
    u8 active;                              // 0x008
    u8 initialized;                         // 0x009
    u8 drop_in;                             // 0x00a
    u8 unknown_0b;                          // 0x00b
    f32 opacity;                            // 0x00c
    f32 pulse_level;                        // 0x010
    f32 fade;                               // 0x014
    i32 phase;                              // 0x018
    i32 row_count;                          // 0x01c
    i32 selected_row;                       // 0x020
    i32 capture_state;                      // 0x024
    i32 release_frames;                     // 0x028
    i32 release_reset;                      // 0x02c
    f32 x_scale;                            // 0x030
    f32 y_scale;                            // 0x034
    i32 selected_player;                    // 0x038
    i32 ports[4];                           // 0x03c
    i32 original_ports[4];                  // 0x04c
    i32 saved_ports[4];                     // 0x05c
    u32 config_hash;                        // 0x06c
    u8 missing_binding;                     // 0x070
    u8 unknown_71[3];                       // 0x071
    void (*draw_background)(f32, f32, f32); // 0x074
    f32 deadzone[4];                        // 0x078
    f32 saved_deadzone[4];                  // 0x088
    f32 keyboard_deadzone;                  // 0x098
    f32 saved_keyboard_deadzone;            // 0x09c
    struct vufnt_s *font;                   // 0x0a0
    PC_CONTROL_ROW rows[4];                 // 0x0a4
    u8 unknown_d4[4];                       // 0x0d4
    PC_CONTROL_TEXT text[12];               // 0x0d8
    f32 elapsed;                            // 0xeb8
    struct numtl_s *material;               // 0xebc
    void (*play_sound)(i32);                // 0xec0
    i32 ItemAllowsBinding(PC_CONTROL_ROW *, i32, i32);
    void AdvanceSelection(PC_CONTROL_ROW *);
    i32 CountPlayerRows(PC_CONTROL_ROW *);
    u32 ScaleAlpha(f32, u32);
    u32 ScaleColour(f32, f32, u32);
    u32 HashString(const char *);
    u8 PortAllowed(i32, i32, i32);
    u8 HasMissingBindings(void);
    void RefreshItems(void);
    void Register(PC_CONTROL_CONFIG *, VARIPTR *, VARIPTR *);
    void Initialize(i32, i32, i32);
    i32 HashConfiguration(void);
    void SaveConfiguration(void);
    i32 WaitForRelease(void);
    i32 Update(struct FRAME_PAD *, struct FRAME_PAD *, f32);
    void DrawDeadzone(f32, f32, f32, f32, f32, f32, f32, f32);
    void QueueText(char *, f32, f32, f32, i32, f32, f32, u32, f32, f32, u32);
    f32 DrawText(char *, f32, f32, f32, i32, f32, f32, u32, i32, f32);
    void DrawQueuedText(f32);
    i32 IsScreenActive(void);
    i32 GetSavedPort(i32);
    void SetPlaySoundFn(void (*)(i32));
    PC_CONTROL_SCREEN();
    ~PC_CONTROL_SCREEN();
    void BeginFadeOut(i32);
    void PlaySoundCallback(i32);
    void ResetReleaseFrames(void);
    void DrawBarMeter(f32, f32, f32, f32, f32, f32, f32, f32);
    void ClearTextKeys(void);

    void Draw(void);
};

PC_CONTROL_SCREEN PcControlScreen;

extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void);

static inline i32 PortIsKeyboard(i32 port) {
    if (port < 10) {
        return 0;
    }
    if (port >= 14) {
        return 0;
    }
    return 1;
}

// from lb1 legogame/pcbatman.cpp
i32 PC_CONTROL_SCREEN::IsScreenActive(void) {
    return active;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
i32 PC_CONTROL_SCREEN::GetSavedPort(i32 player) {
    return saved_ports[player];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::SetPlaySoundFn(void (*callback)(i32)) {
    play_sound = callback;
}

// from lb1 legogame/pcbatman.cpp
PC_CONTROL_SCREEN::PC_CONTROL_SCREEN() {
    fade = 0.0f;
    deadzone[3] = 32.0f;
    active = 0;
    deadzone[2] = 32.0f;
    initialized = 0;
    deadzone[1] = 32.0f;
    row_count = 0;
    deadzone[0] = 32.0f;
    selected_row = 0;
    keyboard_deadzone = 5.0f;
    capture_state = 0;
    release_reset = 0;
    x_scale = 0.9f;
    release_frames = 0;
    selected_player = 0;
    y_scale = 0.8f;
    missing_binding = 0;
    phase = 0;
    for (i32 i = 3; i >= 0; --i) {
        saved_ports[i] = -1;
    }
    play_sound = 0;
}

#define PC_CONTROL_FADE_OUT 3

f32 Unk_InlineUser_00403e10(i32 angle) {
    return NuSinApprox(angle);
}

PC_CONTROL_SCREEN::~PC_CONTROL_SCREEN() {
}

extern "C" void PcInputSetBlockedKeys(const char *keys);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 plane);
numtl_s *NuMtlCreate(i32 count);
void NuMtlUpdate(numtl_s *mtl);

typedef struct numtlattrib_s {
    union {
        struct {
            u32 alpha_mode : 4;
            u32 filter_mode : 2;
            u32 mip_mode : 2;
            u32 u_address : 2;
            u32 v_address : 2;
            u32 cull_mode : 2;
            u32 z_mode : 2;
            u32 lighting : 2;
            u32 vertex_colour : 1;
            u32 attrib19 : 13;
        };

        u32 word;
    };

    u32 word2;
} NUMTLATTRIB;

// from lb1 legogame/pcbatman.cpp
void PC_CONTROL_SCREEN::Register(PC_CONTROL_CONFIG *config, VARIPTR *, VARIPTR *) {
    PC_CONTROL_ITEM **list = config->rows;
    draw_background = config->draw_background;
    play_sound = config->play_sound;
    initialized = 1;
    font = config->font;
    PcInputSetBlockedKeys(config->blocked_keys);
    i32 plane = NuMtlSetCurrentRenderPlane(2);
    material = NuMtlCreate(1);
    (*(NUMTLATTRIB *)((u8 *)(material) + 0x40)).word = ((*(NUMTLATTRIB *)((u8 *)(material) + 0x40)).word & 0xfffffff1) | 1;
    (*(NUMTLATTRIB *)((u8 *)(material) + 0x40)).word &= 0xffffcfff;
    (*(NUMTLATTRIB *)((u8 *)(material) + 0x40)).word |= 0xc000;
    NuMtlUpdate(material);
    NuMtlSetCurrentRenderPlane(plane);
    row_count = 0;
    PC_CONTROL_ITEM *item;
    while ((item = list[row_count]) != 0) {
        rows[row_count].items = item;
        i32 count = 0;
        while (item[count].label != 255) {
            item[count].pulse = 0.0f;
            ++count;
        }
        rows[row_count].count = count;
        rows[row_count].selected = 0;
        ++row_count;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::BeginFadeOut(i32) {
    phase = PC_CONTROL_FADE_OUT;
}

// from lb1 batman/pccontrol_unk.cpp
i32 PC_CONTROL_SCREEN::HashConfiguration(void) {
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    i32 hash = runtime->HashAuxiliaryBindings();
    hash = runtime->ConfigChecksumStep(hash, (u32)keyboard_deadzone);
    for (i32 i = 0; i < 4; ++i) {
        hash = runtime->ConfigChecksumStep(hash, (u32)deadzone[i]);
    }
    return hash;
}

i32 PcInput_HashAuxiliaryBindings(void);

extern "C" i32 PcInputMixConfigurationHash(i32 previous, i32 value);

extern "C" void PcInputResetMouseMotion();

extern "C" i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind, i32 *value, i32 skip_active);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
i32 PC_CONTROL_SCREEN::WaitForRelease(void) {
    if (release_frames == 0) {
        return 1;
    }
    PcInputResetMouseMotion();
    i32 kind;
    i32 value;
    if (PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 0) < 0) {
        release_frames -= 1;
    } else {
        release_frames = release_reset;
    }
    return release_frames == 0;
}

void PC_CONTROL_SCREEN::PlaySoundCallback(i32 sound_id) {
    if (play_sound != 0) {
        play_sound(sound_id);
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::ResetReleaseFrames(void) {
    release_frames = release_reset = 3;
    PcInputResetMouseMotion();
}

// from lb1 batman/pccontrol_unk.cpp
u8 PC_CONTROL_SCREEN::PortAllowed(i32 player, i32 port, i32 allow_keyboard_sharing) {
    i32 keyboard_used = 0;
    if (port == ports[player]) {
        return 1;
    }
    for (i32 i = 0; i < player_count; ++i) {
        if (i != player) {
            if (PortIsKeyboard(ports[i])) {
                keyboard_used = 1;
            }
            if (port == ports[i]) {
                return 0;
            }
        }
    }
    if (!allow_keyboard_sharing && keyboard_used && port >= 10 && port <= 13) {
        return 0;
    }
    return 1;
}

// from lb1 batman/pccontrol_unk.cpp
void PC_CONTROL_SCREEN::SaveConfiguration(void) {
    i32 changed = 0;
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    for (i32 i = 0; i < player_count; ++i) {
        if (original_ports[i] < 0) {
            continue;
        }
        i32 port = ports[i];
        changed = 1;
        PcInputSetDeadzone(port, (i32)deadzone[i]);
        if (port >= 10 && port <= 13) {
            PcInputSetAlternateDeadzone(port, (i32)keyboard_deadzone);
        }
        PcInputCopyBindings(port, 0, i);
        PC_INPUT_CONFIG config;
        runtime->ExportConfig(port, &config, 1, i, i);
        runtime->PromotePrimaryConfig(&config);
    }
    if (changed) {
        runtime->SaveConfiguration();
    }
}

int NuPadGetPlayer(int pad);
void NuPadMapPlayerToPort(i32 player, i32 port);
void NuPadSetConnected(int pad, char connected);

// from lb1 batman/unk_0051e8d0.cpp
extern "C" void PcInputLoadPlayerConfigs(i32 player) {
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    PC_INPUT_CONFIG config;
    for (i32 port = 0; port < 14; ++port) {
        i32 owner = NuPadGetPlayer(port);
        if (runtime->devices[port].kind != 0 && (owner == -1 || owner == player)) {
            PC_INPUT_CONFIG *found = runtime->FindConfig(3, port, player);
            if (found == NULL) {
                found = runtime->FindConfig(3, port, -1);
                if (found == NULL) {
                    continue;
                }
                runtime->InstallConfig(found, port, player, 1, player);
                runtime->ExportConfig(port, &config, 1, player, player);
                runtime->PromotePrimaryConfig(&config);
                runtime->SaveConfiguration();
                runtime->InstallConfig(&config, port, player, 0, -1);
            }
            NuPadMapPlayerToPort(player, port);
            NuPadSetConnected(port, 1);
            return;
        }
    }
}

extern "C" void PcInputSetDeadzone(i32 port, i32 value);
extern "C" i32 PcInput_PortIsKeyboard(i32 port);
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value);
void PcInputCopyCapture(i32 idx, i32 flag, i32 slot);
extern "C" void PcInputStageAuxiliaryConfig(i32 port, i32 bank, i32 key);
void PcInputSaveConfiguration(void);

extern "C" i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary, i32 bank);

// from lb1 legogame/pcbatman.cpp
u8 PC_CONTROL_SCREEN::HasMissingBindings(void) {
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    for (i32 player = 0; player < player_count; ++player) {
        if (ports[player] < 0 || original_ports[player] < 0) {
            continue;
        }
        for (i32 row = 0; row < row_count; ++row) {
            PC_CONTROL_ITEM *item = rows[row].items;
            for (i32 index = 0; index < rows[row].count; ++index, ++item) {
                if (item->kind != 0) {
                    continue;
                }
                i32 blocked = 0;
                if (player == 0) {
                    if (item->flags & 0x20) {
                        blocked = 1;
                    }
                } else if (player == 1) {
                    if (item->flags & 0x40) {
                        blocked = 1;
                    }
                } else {
                    blocked = 1;
                }
                if (blocked) {
                    continue;
                }
                if (item->flags & 8) {
                    continue;
                }
                if (!runtime->IsActionBound(0, item->command, 1, player)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

extern "C" i32 PcInput_PortIsKeyboard(i32 port);

extern "C" i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary, i32 bank);

i32 PC_CONTROL_SCREEN::ItemAllowsBinding(PC_CONTROL_ROW *row, i32 index, i32 device) {
    PC_CONTROL_ITEM *item = &row->items[index];
    i32 kind = item->kind;
    u8 flags = item->flags;
    if (!(flags & 0x10) && (kind == 0 || kind == 2)) {
        if ((device == 0 && (flags & 0x20)) || (device == 1 && (flags & 0x40))) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// from lb1 legogame/pcbatman.cpp
// does not compile yet: C2065: 'PC_CONTROL_ITEM_UNBOUND_PLAYER1' : undeclared
// identifier from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::AdvanceSelection(PC_CONTROL_ROW *row) {
    PC_CONTROL_ITEM *items = row->items;
    for (;;) {
        if (!(selected_player == 0 && (items[row->selected].flags & 0x20)) &&
            !(selected_player == 1 && (items[row->selected].flags & 0x40)) && !(items[row->selected].flags & 0x80)) {
            return;
        }
        if (++row->selected >= row->count) {
            row->selected = 0;
        }
    }
}
struct VUFNT;

u16 NuQFntEncodeUnicodeChar(VUFNT *font, u16 character);
extern "C" VUFNT *system_qfont;

struct PcFontGlyph {
    u32 a;
    u32 b;
    f32 width;
};

struct PcFontView {
    char pad0[0x14];
    f32 height;
    char pad1[0x1c];
    PcFontGlyph *glyphs;
};

extern "C" void PcControlFontScale(VUFNT *fontp, f32 width, f32 height, f32 *sx, f32 *sy) {
    if (!fontp) {
        fontp = system_qfont;
    }
    if (!fontp) {
        return;
    }
    PcFontView *font = (PcFontView *)fontp;
    u16 glyph = NuQFntEncodeUnicodeChar(fontp, 'M');
    if (glyph != 0xffff) {
        *sx = (f32)(width * 7.0 / font->glyphs[glyph].width);
        *sy = (f32)(height * 18.0 / font->height);
    } else {
        f32 scale = (f32)(height * 18.0 / font->height);
        *sy = scale;
        *sx = scale / height;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
u32 PC_CONTROL_SCREEN::ScaleColour(f32 brightness, f32 alpha, u32 colour) {
    f32 a = (colour >> 24) * alpha;
    if (a > 255.0) {
        a = 255.0f;
    }
    f32 r = (colour & 0xff) * brightness;
    if (r > 255.0) {
        r = 255.0f;
    }
    f32 g = ((colour >> 8) & 0xff) * brightness;
    if (g > 255.0) {
        g = 255.0f;
    }
    f32 b = ((colour >> 16) & 0xff) * brightness;
    if (b > 255.0) {
        b = 255.0f;
    }
    return (((i32)b & 0xff) << 16) | ((i32)a << 24) | (((i32)g & 0xff) << 8) | ((i32)r & 0xff);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
u32 PC_CONTROL_SCREEN::ScaleAlpha(f32 alpha, u32 colour) {
    f32 scaled = (colour >> 24) * alpha;
    if (scaled > 255.0) {
        scaled = 255.0f;
    }
    return ((u32)scaled << 24) | (colour & 0xffffff);
}

void FUN_006cc500(i32 a, i32 b, void *c);

void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);

void NuPrimFlushCount(void);

void PC_CONTROL_SCREEN::DrawDeadzone(f32 x, f32 y, f32 z, f32 width, f32 height, f32 brightness, f32 alpha, f32 deadzone_value) {
    u32 colour = ScaleAlpha(alpha * opacity, 0x40c88080);
    FUN_006cc500(13, 5, material);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - width, y - height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - width, y + height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + width, y - height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + width, y + height, z);
    NuPrimFlushCount();
    f32 step = (f32)(width / 20.0);
    f32 half_height = (f32)(height * 0.5);
    f32 offset = 0.0f;
    i32 a = (i32)(alpha * 96.0);
    FUN_006cc500(14, 5, material);
    colour = ScaleAlpha(opacity, (a << 24) | 0xc8c8c8);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - width, y, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + width, y, z);
    u32 major = ScaleAlpha(opacity, (a << 24) | 0xffc864);
    u32 minor = ScaleAlpha(opacity, (a << 24) | 0xff9678);
    height = (f32)(height * 0.800000011920929);
    for (i32 i = 0; i < 20; ++i) {
        f32 tick = height;
        colour = major;
        if (i & 3) {
            tick = half_height;
            colour = minor;
        }
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(x + offset, y + tick, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(x + offset, y - tick, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(x - offset, y + tick, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(x - offset, y - tick, z);
        offset += step;
    }
    NuPrimFlushCount();
    offset = (f32)(width * deadzone_value / 100.0);
    colour = ScaleColour(brightness, opacity, 0x400000c8);
    FUN_006cc500(13, 5, material);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - offset, y - half_height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - offset, y + half_height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + offset, y - half_height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + offset, y + half_height, z);
    NuPrimFlushCount();
}

void PC_CONTROL_SCREEN::DrawBarMeter(f32 x, f32 y, f32 z, f32 width, f32 height, f32 brightness, f32 bars, f32 level) {
    f32 base = height * 0.5f;
    u32 colour = ScaleAlpha(opacity * brightness, 0x40c88080);
    FUN_006cc500(13, 5, material);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - width, y - base, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x - width, y + base, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + width, y - height, z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZ(x + width, y + height, z);
    NuPrimFlushCount();
    f32 step = (width + width) / bars;
    i32 i = 0;
    f32 rise = (f32)(height - base) / bars;
    f32 left = x - width;
    step += 0.20000000298023224 * step / bars;
    i32 count = level;
    for (; i < count; ++i) {
        colour = ScaleColour((i * 0.05000000074505806 + brightness), opacity, 0x804040c8);
        FUN_006cc500(13, 5, material);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(left, y - base, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(left, y + base, z);
        NuPrim2DAddCLR(colour);
        f32 right = left + step * 0.800000011920929;
        f32 top = base + rise * 0.800000011920929;
        NuPrim2DAddXYZ(right, y - top, z);
        NuPrim2DAddCLR(colour);
        NuPrim2DAddXYZ(right, y + top, z);
        NuPrimFlushCount();
        base += rise;
        left += step;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::ClearTextKeys(void) {
    for (i32 i = 0; i < 12; ++i) {
        text[i].key = 0;
    }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/control_setup.cpp
u32 PC_CONTROL_SCREEN::HashString(const char *string) {
    i32 count = NuStrLen(string);
    if (!count) {
        return 0;
    }
    i32 prefix = (u32)string & 3;
    if (prefix > count) {
        prefix = count;
    }
    u32 hash = 0;
    for (i32 i = 0; i < prefix; ++i) {
        hash = (hash << 8) | (i8)*string++;
    }
    count -= prefix;
    i32 tail = count & 3;
    count -= tail;
    for (i32 i = 0; i < count; i += 4) {
        hash = (hash & 0x80000000) ? (hash << 1) | 1 : hash << 1;
        hash ^= *(const u32 *)string;
        string += 4;
    }
    if (tail) {
        u32 value = 0;
        for (i32 i = 0; i < tail; ++i) {
            value = (value << 8) | (i8)*string++;
        }
        hash = ((hash & 0x80000000) ? (hash << 1) | 1 : hash << 1) ^ value;
    }
    return hash;
}

void TextDecode(char *source, u8 *destination);

// from lb1 legogame/pcbatman.cpp
void PC_CONTROL_SCREEN::QueueText(char *string, f32 x, f32 y, f32 z, i32 alignment, f32 sx, f32 sy, u32 colour, f32 brightness, f32 wrap,
                                  u32 key) {
    char decoded[0x400];
    if (!string || !*string) {
        return;
    }
    TextDecode(string, (u8 *)decoded);
    if (!key) {
        key = HashString(decoded);
        PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
        key = runtime->ConfigChecksumStep(key, *(i32 *)&x);
        key = runtime->ConfigChecksumStep(key, *(i32 *)&y);
    }
    i32 index;
    for (index = 0; index < 12; ++index) {
        if (text[index].key == key) {
            break;
        }
    }
    if (index == 12) {
        for (index = 0; index < 12; ++index) {
            if (!text[index].key) {
                text[index].fade = 0;
                text[index].key = key;
                break;
            }
        }
        if (index == 12) {
            return;
        }
    }
    NuStrCpy(text[index].text, decoded);
    text[index].colour = ScaleColour(brightness, 1.0f, colour);
    text[index].x = x;
    text[index].y = y;
    text[index].z = z;
    text[index].alignment = (i8)alignment;
    text[index].refreshed = 1;
    text[index].x_scale = sx;
    text[index].y_scale = sy;
    text[index].wrap_width = wrap;
}

i32 PC_CONTROL_SCREEN::CountPlayerRows(PC_CONTROL_ROW *row) {
    i32 count = 0;
    PC_CONTROL_ITEM *item = row->items;
    i32 n = row->count;
    for (i32 i = 0; i < n; i++, item++) {
        if (item->kind == 2 || item->kind == 0) {
            u8 flags = item->flags;
            if (!(flags & 0x20) || !(flags & 0x40)) {
                count++;
            }
        }
    }
    return count;
}

extern const char *PcControlText[];
extern "C" char **TTab;

void PcControlRegister(PC_CONTROL_CONFIG *config, VARIPTR *buffer, VARIPTR *end) {
    if (!config->rows) {
        config->rows = PcControlRows;
    }
    for (i32 i = 0; i < 45; ++i) {
        PcControlText[i] = TTab[*PcControlTextIds[i]];
        if (!PcControlText[i]) {
            PcControlText[i] = "????";
        }
    }
    PcControlScreen.Register(config, buffer, end);
}

extern u8 g_unk00904238;

i32 FUN_004058d0(void) {
    return g_unk00904238;
}

i32 PC_CtrlConfigGetPlayerPort(i32 player) {
    if (player < 0) {
        return -1;
    }
    extern i32 pc_ctrl_port[];
    return pc_ctrl_port[player];
}

// from lb1 batman/pccontrol_unk.cpp
void PC_CONTROL_SCREEN::RefreshItems(void) {
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    PC_INPUT_CONFIG *configuration;
    for (i32 i = 0; i < 2; ++i) {
        configuration = runtime->FindConfig(1, ports[selected_player], i);
        if (configuration) {
            break;
        }
    }
    PC_CONTROL_ROW *row;
    for (i32 r = 0; r < row_count; ++r) {
        row = &rows[r];
        PC_CONTROL_ITEM *item = row->items;
        for (i32 i = 0; i < row->count; ++i, ++item) {
            item->flags &= 0x1f;
            if (item->kind == 4) {
                if (ports[selected_player] < 0 && (item->label == 0x28 || item->label == 0x2b)) {
                    item->flags |= 0x80;
                }
                if (item->label == 0x28 && !configuration) {
                    item->flags |= 0x80;
                }
                if (item->label == 0x2b && !PortIsKeyboard(ports[selected_player])) {
                    item->flags |= 0x80;
                }
            }
            if (item->kind == 2) {
                if (!(ports[0] >= 0 && ports[0] < 10)) {
                    item->flags |= 0x20;
                }
                if (!(ports[1] >= 0 && ports[1] < 10)) {
                    item->flags |= 0x40;
                }
            }
            if (item->kind == 0) {
                item->unbound_player1 = ports[0] < 0;
                item->unbound_player2 = ports[1] < 0;
                item->unbound_selected = ports[selected_player] < 0;
                if ((item->flags & 7) == 1) {
                    item->label = 7;
                }
                if ((item->flags & 7) == 2) {
                    item->label = 8;
                }
                if ((item->flags & 7) == 3) {
                    item->label = 9;
                }
                if ((item->flags & 7) == 4) {
                    item->label = 10;
                }
                if ((item->flags & 7) == 1 || (item->flags & 7) == 2) {
                    if (ports[0] == 10 || ports[0] == 12) {
                        item->flags |= 0x20;
                    }
                    if (ports[1] == 10 || ports[1] == 12) {
                        item->flags |= 0x40;
                    }
                }
                if (ports[selected_player] == 10 || ports[selected_player] == 12) {
                    if ((item->flags & 7) == 3) {
                        item->label = 0x29;
                    }
                    if ((item->flags & 7) == 4) {
                        item->label = 0x2a;
                    }
                }
                if ((item->command >= 4 && item->command <= 7) || (item->command >= 8 && item->command <= 11)) {
                    if (PortIsKeyboard(ports[0])) {
                        item->flags |= 0x20;
                    }
                    if (PortIsKeyboard(ports[1])) {
                        item->flags |= 0x40;
                    }
                }
                if (item->flags & 8) {
                    if (PortIsKeyboard(ports[0])) {
                        item->flags |= 0x20;
                    }
                    if (PortIsKeyboard(ports[1])) {
                        item->flags |= 0x40;
                    }
                }
            }
            if (item->kind == 2) {
                i32 player = selected_player;
                if (!player) {
                    if (item->flags & 0x20) {
                        player = 1;
                    }
                } else if (item->flags & 0x40) {
                    --player;
                }
                item->label = 0x22;
                if (PortIsKeyboard(ports[player])) {
                    item->label = 0x23;
                }
            }
            if (((item->flags & 0x20) && selected_player == 0) || ((item->flags & 0x40) && selected_player != 0)) {
                item->flags |= 0x80;
            }
        }
    }
    AdvanceSelection(row);
}

extern i32 PcInput_GetCtrlStringPlayer(void);

void NuPadMapPlayerToPort(i32 player, i32 port);
extern "C" i32 NuKeyboard(i32 key);
static u32 PcControlButtons;
static i32 PcControlPulseAngle;
static f32 PcControlRepeat[2];
static u32 PcControlHeld[2];
static u32 PcControlPressed[2];
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot);
void PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
void PcInput_Call520220(i32 a, i32 b);
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port);
extern "C" i32 PcInputAlternateDeadzone(i32 port);
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
void PcInputForward521f40(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g, i32 h);
extern "C" void FUN_005226d0(i32 bank, i32 bank_count);
extern "C" i32 PcInputCapturedPort(void);
extern "C" i32 PcInputIsMouseDevice(i32 port);
extern "C" void PcInputSetCapturedPort(i32 port);
extern "C" struct PC_INPUT_CONFIG *PcInput_FindConfig(u8 mask, i32 port, i32 key);
void PcInput_Call0051a230(i32 bank, i32 count);
extern "C" i32 PcInputGetDeadzone(i32 port);
extern "C" i32 PcInputGetAlternateDeadzone(i32 port);
void PcInputForward00519260(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
extern "C" void FUN_0051a250(i32 bank, i32 bank_count);

// from lb1 batman/pccontrol_unk.cpp
i32 PC_CONTROL_SCREEN::Update(FRAME_PAD *first, FRAME_PAD *second, f32 dt) {
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    i32 player = PcInput_GetCtrlStringPlayer();
    i32 device;
    if (player >= 0) {
        device = player;
    } else {
        // Keeps device in its stack slot, as in the original: a plain store gives it a register.
        memset(&device, 0, sizeof(device));
    }
    elapsed = dt;
    active = 1;
    switch (phase) {
        case 0:
            active = 0;
            return 0;
        case 1:
            fade = fade + dt;
            if (fade > 1.0f) {
                fade = 1.0f;
                phase = 2;
            }
            opacity = fade;
            break;
        case 4:
            phase = 3;
            return 4;
        case 3:
            fade = fade - dt;
            if (fade < 0.0f) {
                PcInputSuppressKeyOne(0);
                fade = 0.0f;
                phase = 0;
                active = 0;
                for (i32 i = 0; i < player_count; ++i) {
                    saved_ports[i] = ports[i];
                }
                if (result == 3) {
                    if (config_hash != (u32)HashConfiguration()) {
                        SaveConfiguration();
                    }
                    for (i32 i = 0; i < player_count; ++i) {
                        if (original_ports[i] >= 0) {
                            NuPadMapPlayerToPort(i, ports[i]);
                        }
                    }
                }
                return result;
            }
            opacity = fade;
            break;
        case 2: {
            FRAME_PAD *pads[2] = {first, second};
            u32 buttons[2];
            i32 escape = NuKeyboard(1);
            for (i32 i = 0; i < player_count; ++i) {
                PcControlPressed[i] = 0;
                if (!pads[i]) {
                    continue;
                }
                buttons[i] = pads[i]->digital_buttons;
                if (pads[i]->analog_left_y > 0xe0) {
                    buttons[i] |= 0x4000;
                }
                if (pads[i]->analog_left_y < 0x20) {
                    buttons[i] |= 0x1000;
                }
                if (pads[i]->analog_left_x > 0xe0) {
                    buttons[i] |= 0x2000;
                }
                if (pads[i]->analog_left_x < 0x20) {
                    buttons[i] |= 0x8000;
                }
                if (buttons[i] == PcControlHeld[i] && buttons[i]) {
                    PcControlRepeat[i] = PcControlRepeat[i] - elapsed;
                    if (PcControlRepeat[i] <= 0.0f) {
                        PcControlPressed[i] = PcControlHeld[i];
                        PcControlRepeat[i] = (f32)(PcControlRepeat[i] + 0.10000000149011612);
                    }
                } else {
                    PcControlHeld[i] = buttons[i];
                    PcControlRepeat[i] = 0.5f;
                    PcControlPressed[i] = buttons[i];
                }
            }
            PcControlPulseAngle += (i32)(elapsed * 65535.0);
            pulse_level = (f32)((f32)(NuSinApprox(PcControlPulseAngle) + 1.0) * 0.5);
            PcControlButtons = PcControlPressed[device];
            if (!WaitForRelease()) {
                return active;
            }
            PC_CONTROL_ROW *row = &rows[selected_row];
            switch (capture_state) {
                case 2:
                    if (escape) {
                        if (play_sound) {
                            play_sound(0);
                        }
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    } else {
                        i32 kind;
                        i32 value;
                        i32 port = PcInput_ScanForAnyInput(0, 0x1a, &kind, &value, 1);
                        port = PcInput_RemapVirtualKeyboard(port, selected_player);
                        if (port >= 0) {
                            release_frames = release_reset = 3;
                            PcInputResetMouseMotion();
                            if (PortAllowed(selected_player, port, 1)) {
                                if (play_sound) {
                                    play_sound(2);
                                }
                                ports[selected_player] = port;
                                PcInput_SafeGetMapping(port, selected_player, selected_player);
                                if (port >= 10 && port <= 13) {
                                    PcInput_Call0051a230(selected_player, player_count);
                                }
                                capture_state = 0;
                                if (!HasMissingBindings()) {
                                    missing_binding = 0;
                                }
                                deadzone[selected_player] = (f32)PcInputGetDeadzone(port);
                                if (port >= 10 && port <= 13) {
                                    keyboard_deadzone = (f32)PcInputGetAlternateDeadzone(port);
                                }
                                RefreshItems();
                            } else if (play_sound) {
                                play_sound(6);
                            }
                        }
                    }
                    break;
                case 1:
                    if (escape) {
                        if (play_sound) {
                            play_sound(0);
                        }
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    } else {
                        i32 kind;
                        i32 value;
                        i32 port = PcInput_ScanForAnyInput(0, 0x13, &kind, &value, 1);
                        port = PcInput_RemapVirtualKeyboard(port, selected_player);
                        if (port >= 0 && port == ports[selected_player]) {
                            if (PcInput_BindingAvailable(selected_player, player_count, kind, value)) {
                                PcInputForward00519260(row->items[row->selected].command, port, kind, value, 1, 1, selected_player, 0);
                                PcInput_Call0051a230(selected_player, player_count);
                                FUN_0051a250(selected_player, player_count);
                            }
                            capture_state = 0;
                            release_frames = release_reset = 3;
                            PcInputResetMouseMotion();
                            if (!HasMissingBindings()) {
                                missing_binding = 0;
                            }
                        }
                    }
                    break;
                case 4:
                    if (PcControlButtons & 0x3000) {
                        keyboard_deadzone = (f32)(keyboard_deadzone + 1.0);
                        i32 sound = 5;
                        if (keyboard_deadzone > 10.0f) {
                            keyboard_deadzone = 10.0f;
                            sound = 6;
                            if (play_sound) {
                                play_sound(sound);
                            }
                        } else {
                            if (play_sound) {
                                play_sound(sound);
                            }
                        }
                    }
                    if (PcControlButtons & 0xc000) {
                        keyboard_deadzone = (f32)(keyboard_deadzone - 1.0);
                        i32 sound = 5;
                        if (keyboard_deadzone < 1.0f) {
                            keyboard_deadzone = 1.0f;
                            sound = 6;
                            if (play_sound) {
                                play_sound(sound);
                            }
                        } else {
                            if (play_sound) {
                                play_sound(sound);
                            }
                        }
                    }
                    if (escape) {
                        if (play_sound) {
                            play_sound(0);
                        }
                        keyboard_deadzone = saved_keyboard_deadzone;
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    }
                    if (PcControlButtons & 0x40) {
                        if (play_sound) {
                            play_sound(1);
                        }
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    }
                    break;
                case 3:
                    if (PcControlButtons & 0x3000) {
                        deadzone[selected_player] = (f32)(deadzone[selected_player] + 5.0);
                        i32 sound = 4;
                        if (deadzone[selected_player] > 100.0) {
                            deadzone[selected_player] = 100.0f;
                            sound = 6;
                            if (play_sound) {
                                play_sound(sound);
                            }
                        } else {
                            if (play_sound) {
                                play_sound(sound);
                            }
                        }
                    }
                    if (PcControlButtons & 0xc000) {
                        deadzone[selected_player] = (f32)(deadzone[selected_player] - 5.0);
                        i32 sound = 4;
                        if (deadzone[selected_player] < 16.0f) {
                            deadzone[selected_player] = 16.0f;
                            sound = 6;
                            if (play_sound) {
                                play_sound(sound);
                            }
                        } else {
                            if (play_sound) {
                                play_sound(sound);
                            }
                        }
                    }
                    if (escape) {
                        if (play_sound) {
                            play_sound(0);
                        }
                        deadzone[selected_player] = saved_deadzone[selected_player];
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    }
                    if (PcControlButtons & 0x40) {
                        if (play_sound) {
                            play_sound(1);
                        }
                        capture_state = 0;
                        release_frames = release_reset = 3;
                        PcInputResetMouseMotion();
                    }
                    break;
                case 0: {
                    if (PcControlButtons & 0x2000) {
                        i32 player = selected_player;
                        if (play_sound) {
                            play_sound(3);
                        }
                        if (++player >= player_count) {
                            player = 0;
                        }
                        selected_player = player;
                        RefreshItems();
                        AdvanceSelection(row);
                    }
                    if (PcControlButtons & 0x8000) {
                        i32 player = selected_player;
                        if (play_sound) {
                            play_sound(3);
                        }
                        if (--player < 0) {
                            player = player_count - 1;
                        }
                        selected_player = player;
                        RefreshItems();
                        AdvanceSelection(row);
                    }
                    if (PcControlButtons & 0x4000) {
                        if (play_sound) {
                            play_sound(3);
                        }
                        if (++row->selected >= row->count) {
                            row->selected = 0;
                        }
                        AdvanceSelection(row);
                    }
                    if (PcControlButtons & 0x1000) {
                        if (play_sound) {
                            play_sound(3);
                        }
                        do {
                            if (--row->selected < 0) {
                                row->selected = row->count - 1;
                            }
                        } while ((selected_player == 0 && (row->items[row->selected].flags & 0x20)) ||
                                 (selected_player == 1 && (row->items[row->selected].flags & 0x40)) ||
                                 (row->items[row->selected].flags & 0x80));
                    }
                    if ((PcControlButtons & 0x20) || escape) {
                        if (play_sound) {
                            play_sound(0);
                        }
                        phase = 3;
                        result = 2;
                    } else if (PcControlButtons & 0x40) {
                        switch (row->items[row->selected].kind) {
                            case 4:
                                if (play_sound) {
                                    play_sound(2);
                                }
                                switch (row->items[row->selected].label) {
                                    case 43: {
                                        i32 player = PcInputCapturedPort();
                                        if (player >= 0 && (ports[player] == 10 || ports[player] == 12)) {
                                            ++ports[player];
                                            PcInput_SafeGetMapping(ports[player], player, player);
                                        }
                                        ++player;
                                        if (player >= player_count) {
                                            player = -1;
                                        } else if (ports[player] >= 10 && ports[player] < 14) {
                                            if (ports[player] != 10 && ports[player] != 12) {
                                                --ports[player];
                                            }
                                            PcInput_SafeGetMapping(ports[player], player, player);
                                        } else {
                                            ++player;
                                            if (player >= player_count) {
                                                player = -1;
                                            } else if (ports[player] >= 10 && ports[player] < 14) {
                                                if (ports[player] != 10 && ports[player] != 12) {
                                                    --ports[player];
                                                }
                                                PcInput_SafeGetMapping(ports[player], player, player);
                                            }
                                        }
                                        PcInputSetCapturedPort(player);
                                        RefreshItems();
                                        break;
                                    }
                                    case 40: {
                                        i32 key = selected_player;
                                        for (i32 attempt = 0; attempt < 2; ++attempt) {
                                            PC_INPUT_CONFIG *config = runtime->FindConfig(1, ports[selected_player], key);
                                            if (config) {
                                                runtime->InstallConfig(config, ports[selected_player], selected_player, 1, selected_player);
                                                runtime->ResolveAuxiliaryConflicts(selected_player, player_count);
                                                deadzone[selected_player] = (f32)PcInputGetDeadzone(ports[selected_player]);
                                                break;
                                            }
                                            if (++key == 2) {
                                                key = 0;
                                            }
                                        }
                                        break;
                                    }
                                    case 3:
                                        release_frames = release_reset = 3;
                                        PcInputResetMouseMotion();
                                        capture_state = 2;
                                        break;
                                    case 1:
                                        if (play_sound) {
                                            play_sound(0);
                                        }
                                        phase = 3;
                                        result = 2;
                                        break;
                                    case 0:
                                        if (ports[selected_player] == -1) {
                                            if (play_sound) {
                                                play_sound(1);
                                            }
                                            phase = 3;
                                        }
                                        missing_binding = HasMissingBindings();
                                        if (!missing_binding) {
                                            result = 3;
                                            phase = 3;
                                            if (play_sound) {
                                                play_sound(1);
                                            }
                                        } else if (play_sound) {
                                            play_sound(6);
                                        }
                                        break;
                                }
                                break;
                            case 0:
                                if (!ItemAllowsBinding(row, row->selected, selected_player)) {
                                    if (play_sound) {
                                        play_sound(6);
                                    }
                                    break;
                                }
                                if (play_sound) {
                                    play_sound(2);
                                }
                                release_frames = release_reset = 3;
                                PcInputResetMouseMotion();
                                capture_state = 1;
                                break;
                            case 2:
                                if (!ItemAllowsBinding(row, row->selected, selected_player)) {
                                    if (play_sound) {
                                        play_sound(6);
                                    }
                                    break;
                                }
                                if (play_sound) {
                                    play_sound(2);
                                }
                                release_frames = release_reset = 3;
                                PcInputResetMouseMotion();
                                if (ports[selected_player] >= 10 && ports[selected_player] < 14) {
                                    capture_state = 4;
                                    saved_keyboard_deadzone = keyboard_deadzone;
                                } else {
                                    saved_deadzone[selected_player] = deadzone[selected_player];
                                    capture_state = 3;
                                }
                                break;
                        }
                    }
                    break;
                }
            }
            break;
        }
    }
    for (i32 r = 0; r < row_count; ++r) {
        PC_CONTROL_ITEM *item = rows[r].items;
        for (i32 i = 0; i < rows[r].count; ++i, ++item) {
            if (r == selected_row && i == rows[r].selected) {
                item->pulse = (f32)(item->pulse + elapsed * 8.0);
                if (item->pulse > 1.0f) {
                    item->pulse = 1.0f;
                }
            } else if (item->pulse > 0.0f) {
                item->pulse = (f32)(item->pulse - elapsed * 8.0);
                if (item->pulse < 0.0f) {
                    item->pulse = 0.0f;
                }
            }
        }
    }
    return active;
}

extern "C" i32 PcInputCapturedPort(void);

extern "C" void NuQFntSetPointSize(vufnt_s *font, f32 w, f32 h);

extern "C" f32 NuQFntHeight(vufnt_s *font);

extern "C" void NuQFntSet(vufnt_s *font);

extern "C" void NuQFntSetScale(vufnt_s *font, f32 x, f32 y);

extern void NuQFntSetScale2d(vufnt_s *font, f32 x, f32 y);

extern f32 NuQFntBaseline(vufnt_s *font);

f32 NuQFntStringWidthUTF8Unk(struct vufnt_s *font, char *string);

void Text3DEx(char *text, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz, u32 alignment, u32 red, u32 green, u32 blue, u8 alpha);

extern "C" i32 PcControlWrapText(char *string, f32 max_width);

f32 PC_CONTROL_SCREEN::DrawText(char *string, f32 x, f32 y, f32 z, i32 alignment, f32 sx, f32 sy, u32 colour, i32 mode, f32 wrap) {
    f32 scale_x;
    f32 scale_y;
    NuQFntSet(font);
    PcControlFontScale((VUFNT *)font, x_scale * sx, y_scale * sy, &scale_x, &scale_y);
    NuQFntSetScale(font, scale_x, scale_y);
    NuQFntSetScale2d(font, scale_x, scale_y);
    f32 height = NuQFntHeight(font);
    f32 baseline = NuQFntBaseline(font);
    y += baseline;
    if (wrap != 0.0f) {
        f32 length = NuQFntStringWidthUTF8Unk(font, string);
        if (length > wrap) {
            scale_x = wrap * scale_x / length;
        }
    }
    colour = ScaleAlpha(opacity, colour);
    Text3DEx(string, x, y, z, scale_x, scale_y, 1.0f, alignment, colour, colour >> 8, colour >> 16, colour >> 24);
    return height;
}

// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::DrawQueuedText(f32 delta) {
    delta += delta;
    PC_CONTROL_TEXT *entry = text;
    for (i32 i = 0; i < 12; ++i, ++entry) {
        if (!entry->key) {
            continue;
        }
        f32 x = entry->x;
        f32 y = entry->y;
        u32 colour = entry->colour;
        f32 sx = entry->x_scale;
        f32 sy = entry->y_scale;
        i32 alignment = entry->alignment;
        if (!entry->refreshed) {
            entry->fade -= delta;
            if (entry->fade < 0.0f) {
                entry->key = 0;
                continue;
            }
        } else {
            entry->refreshed = 0;
            entry->fade += delta;
            if (entry->fade > 1.0f) {
                entry->fade = 1.0f;
            }
        }
        colour = ScaleAlpha(entry->fade, colour);
        if (entry->wrap_width > 0.0f) {
            NuQFntSetPointSize(font, x_scale * sx, y_scale * sy);
            f32 spacing = (f32)(NuQFntHeight(font) * 0.800000011920929);
            i32 lines = PcControlWrapText(entry->text, entry->wrap_width);
            f32 line_y = (f32)(y - lines * spacing * 0.5);
            char *line = entry->text;
            for (i32 j = 0; j < lines; ++j) {
                char *end = NuStrChr(line, '\n');
                if (end) {
                    *end = 0;
                }
                DrawText(line, x, line_y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
                if (end) {
                    *end = ' ';
                    line_y += spacing;
                    line = end + 1;
                }
            }
        } else {
            DrawText(entry->text, x, y, 0.0f, alignment, sx, sy, colour, 1, 0.0f);
        }
    }
}

extern "C" void NuQFntPushPrintMode(u32 mode);

extern "C" void NuQFntPopPrintMode(void);

extern "C" void NuQFntPushCoordinateSystem(i32 mode);

extern "C" void NuQFntPopCoordinateSystem(void);

void SetUnklb1x00ad7470(i32 v);
extern f32 TextScaleX;
extern f32 TextScaleY;

extern "C" char *PcInputDeviceName(i32 port);

extern "C" void PcInputSetMouseField(i32 value);

// from saga-pc legoapi/control_setup.cpp
void PC_CONTROL_SCREEN::Draw(void) {
    u32 missing_colour = 0;
    if (!active) {
        return;
    }
    f32 left = 0.0f;
    f32 right = 0.0f;
    PC_INPUT_RUNTIME *runtime = PcInputGetRuntime();
    if (draw_background) {
        draw_background(0.0f, 0.0f, fade);
    }
    f32 label_x = 0.0f;
    f32 brightness = 1.0f;
    if (player_count > 1) {
        left = (f32)(label_x - 0.6499999761581421);
        right = (f32)(label_x + 0.6499999761581421);
    }
    f32 primary;
    f32 secondary;
    if (selected_player == 0) {
        primary = -0.65f;
        secondary = 0.65f;
    } else {
        primary = 0.65f;
        secondary = -0.65f;
    }
    NuQFntPushPrintMode(2);
    NuQFntPushCoordinateSystem(3);
    NuPrimPushCoordSystemInline(1);
    i32 port0 = ports[0];
    i32 port1 = ports[1];
    if (player_count == 1) {
        label_x = 0.3f;
    }
    DrawText((char *)PcControlText[2], 0.0f, 0.97f, 0.0f, 0x40, 2.0f, 2.0f, 0x80ff2080, 2, 0.0f);
    f32 pulse_alpha = (f32)(pulse_level * 0.5 + 0.5);
    f32 pulse = (f32)(pulse_level * 0.5 + 0.5);
    if (missing_binding) {
        missing_colour = ScaleColour(pulse, pulse_alpha, 0x800000ff);
    }
    u32 selected_colour = ScaleColour(pulse, pulse_alpha, 0x80c0c0c0);
    u32 capture_colour = ScaleColour(pulse, pulse_alpha, 0x80c0c000);
    for (i32 r = 0; r < row_count; ++r) {
        PC_CONTROL_ROW *row = &rows[r];
        PC_CONTROL_ITEM *item = row->items;
        i32 previous_kind = -1;
        u32 player0_colour;
        u32 player1_colour;
        if (selected_player == 0) {
            player0_colour = 0x80a0a0a0;
            player1_colour = 0x80303030;
        } else {
            player1_colour = 0x80a0a0a0;
            player0_colour = 0x80303030;
        }
        if (capture_state == 2) {
            if (selected_player == 0) {
                player0_colour = capture_colour;
            } else {
                player1_colour = capture_colour;
            }
        }
        u32 heading0 = 0x80808020;
        u32 heading1 = 0x80808020;
        if (selected_player == 0) {
            heading0 = ScaleColour(pulse, pulse_alpha, 0x80808020);
        } else {
            heading1 = ScaleColour(pulse, pulse_alpha, 0x80808020);
        }
        f32 sx;
        f32 sy;
        PcControlFontScale((VUFNT *)font, x_scale, y_scale, &sx, &sy);
        NuQFntSetScale((struct vufnt_s *)font, sx, sy);
        NuQFntSetScale2d((struct vufnt_s *)font, sx, sy);
        f32 line_height = NuQFntHeight((struct vufnt_s *)font);
        f32 y = (f32)(0.10000000149011612 - CountPlayerRows(row) * line_height * 0.5);
        runtime = PcInputGetRuntime();
        f32 device_y = y - line_height;
        if (port0 >= 0 || (player_count > 1 && port1 >= 0)) {
            if (port0 >= 0) {
                QueueText(runtime->devices[port0].name, left, device_y, 0.0f, 0x40, 1.4f, 0.8f, 0x80208020, 1.0f, 0.6f, 0);
            }
            if (port1 >= 0) {
                QueueText(runtime->devices[port1].name, (f32)(label_x + 0.6499999761581421), device_y, 0.0f, 0x40, 1.4f, 0.8f, 0x80208020,
                          1.0f, 0.6f, 0);
            }
            device_y = (f32)(device_y - line_height * 1.7999999523162842);
        }
        if (player_count > 1) {
            DrawText((char *)PcControlText[23], left, device_y, 0.0f, 0x40, 2.0f, 1.5f, heading0, 2, 0.0f);
            DrawText((char *)PcControlText[24], (f32)(label_x + 0.6499999761581421), device_y, 0.0f, 0x40, 2.0f, 1.5f, heading1, 2, 0.0f);
        }
        PcInputSetMouseField(1);
        i32 show_empty0 = 1;
        i32 show_empty1 = 1;
        for (i32 index = 0; index < row->count; ++index, ++item) {
            if ((((item->flags >> 6) & 1) & ((item->flags >> 5) & 1)) != 0) {
                continue;
            }
            u32 label_colour = item->kind == 4 ? 0x80408040 : 0x80408080;
            i32 capturing = 0;
            u32 binding0 = player0_colour;
            u32 binding1 = player1_colour;
            if (capture_state != 2) {
                brightness = (f32)(1.0 + item->pulse * 0.5);
                if (r == selected_row && index == row->selected) {
                    if (selected_player == 0) {
                        binding0 = selected_colour;
                    } else {
                        binding1 = selected_colour;
                    }
                    label_colour = selected_colour;
                    if (capture_state == 1) {
                        if (selected_player == 0) {
                            binding0 = capture_colour;
                            binding1 = player1_colour;
                        } else {
                            binding1 = capture_colour;
                            binding0 = player0_colour;
                        }
                        capturing = 1;
                        label_colour = capture_colour;
                    }
                }
            }
            if (item->kind == 2) {
                if (capture_state == 3 || capture_state == 4) {
                    label_colour = capture_colour;
                }
                for (i32 p = 0; p < player_count; ++p) {
                    i32 excluded = (item->flags >> 5) & 1;
                    if (p != 0) {
                        excluded = (item->flags >> 6) & 1;
                    }
                    if (ports[p] < 0 || excluded) {
                        continue;
                    }
                    f32 intensity = 1.0f;
                    if (selected_player == p && r == selected_row && index == row->selected) {
                        intensity = pulse;
                    }
                    if ((item->flags & 0x80) || p != selected_player) {
                        intensity = (f32)(intensity * 0.4000000059604645);
                    }
                    f32 x = player_count == 2 ? (p == 0 ? left : right) : (f32)(label_x - 0.6499999761581421);
                    if (ports[p] >= 10 && ports[p] < 14) {
                        continue;
                    }
                    DrawDeadzone(x, (f32)(y + line_height * 0.8999999761581421 * brightness), 0.0f, 0.25f,
                                 (f32)(brightness * 0.019999999552965164), intensity, intensity, deadzone[p]);
                }
            }
            if (item->kind == 0) {
                if (missing_binding && !capturing) {
                    if (!runtime->IsActionBound(0, item->command, 1, 0)) {
                        binding0 = missing_colour;
                    }
                    if (!runtime->IsActionBound(0, item->command, 1, 1)) {
                        binding1 = missing_colour;
                    }
                }
                char button[0x40];
                if (port0 >= 0) {
                    if (!(item->flags & 0x20)) {
                        runtime->ButtonName(port0, item->command, button, 1, 0, 1, 0, 0);
                        DrawText(button, (f32)(label_x - 0.6499999761581421), y, 0.0f, 0x40, 2.5f, brightness, binding0, 1, 0.45f);
                    }
                } else if (show_empty0) {
                    show_empty0 = 0;
                    DrawText((char *)PcControlText[6], (f32)(label_x - 0.6499999761581421), 0.0f, 0.0f, 0x40, 2.5f, 1.0f, player0_colour, 1,
                             0.45f);
                }
                if (player_count == 2) {
                    if (port1 >= 0) {
                        if (!(item->flags & 0x40)) {
                            runtime->ButtonName(port1, item->command, button, 1, 1, 1, 0, 0);
                            DrawText(button, (f32)(label_x + 0.6499999761581421), y, 0.0f, 0x40, 2.5f, brightness, binding1, 1, 0.45f);
                        }
                    } else if (show_empty1) {
                        show_empty1 = 0;
                        DrawText((char *)PcControlText[6], (f32)(label_x + 0.6499999761581421), 0.0f, 0.0f, 0x40, 2.5f, 1.0f,
                                 player1_colour, 1, 0.45f);
                    }
                }
            }
            if (previous_kind != 4 && item->kind == 4) {
                label_x = 0.0f;
                y = -0.65f;
            }
            char formatted[0x80];
            if (item->label == 43) {
                i32 player = PcInputCapturedPort();
                char *who = (char *)PcControlText[44];
                if (player == 0) {
                    who = (char *)PcControlText[23];
                } else if (player == 1) {
                    who = (char *)PcControlText[24];
                }
                NuSPrintf(formatted, "%s (%s)", (char *)PcControlText[item->label], who);
                if (item->flags & 0x80) {
                    label_colour = ScaleAlpha(0.4f, label_colour);
                }
                y += DrawText(formatted, label_x, y, 0.0f, 0x40, 2.5f, brightness, label_colour, 1, 0.6f);
            } else {
                if (item->flags & 0x80) {
                    label_colour = ScaleAlpha(0.4f, label_colour);
                }
                y += DrawText((char *)PcControlText[item->label], label_x, y, 0.0f, 0x40, 2.5f, brightness, label_colour, 1, 0.6f);
            }
            previous_kind = item->kind;
        }
        PcInputSetMouseField(0);
        char *prompt_left = 0;
        char *prompt_right = 0;
        i32 capturing_prompt = 0;
        switch (capture_state) {
            case 0:
                prompt_right = (char *)PcControlText[33];
                if (ports[selected_player] >= 0) {
                    if (row->items[row->selected].kind == 0) {
                        if (ItemAllowsBinding(row, row->selected, selected_player)) {
                            prompt_left = (char *)PcControlText[25];
                        }
                    } else if (row->items[row->selected].kind == 2) {
                        prompt_left = (char *)PcControlText[32];
                    } else {
                        prompt_left = (char *)PcControlText[26];
                    }
                }
                break;
            case 1:
                prompt_left = (char *)PcControlText[4];
                capturing_prompt = 1;
                break;
            case 2:
                prompt_left = (char *)PcControlText[5];
                capturing_prompt = 1;
                break;
            case 3:
                prompt_left = (char *)PcControlText[28];
                prompt_right = (char *)PcControlText[29];
                capturing_prompt = 1;
                break;
            case 4:
                prompt_left = (char *)PcControlText[30];
                prompt_right = (char *)PcControlText[31];
                capturing_prompt = 1;
                break;
        }
        if (capturing_prompt) {
            if (prompt_left) {
                QueueText(prompt_left, primary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f, 0x80c0c0c0, 1.0f, 0.6f, 0);
            }
            if (prompt_right) {
                QueueText(prompt_right, secondary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f, 0x80c0c0c0, 1.0f, 0.6f, 0);
            }
        } else {
            if (prompt_left) {
                QueueText(prompt_left, primary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f, 0x80c0c0c0, 1.0f, 0.6f, 0);
            }
            if (prompt_right) {
                QueueText(prompt_right, secondary, -0.8f, 0.0f, 0x40, 2.0f, 1.0f, 0x80c0c0c0, 1.0f, 0.6f, 0);
            }
        }
    }
    DrawQueuedText(elapsed);
    NuPrimPopCoordSystemInline();
    NuQFntPopCoordinateSystem();
    NuQFntPopPrintMode();
}

extern "C" i32 PcControlUpdate(struct FRAME_PAD *first, struct FRAME_PAD *second, f32 elapsed) {
    return PcControlScreen.Update(first, second, elapsed);
}

extern "C" void PcControlDraw(void) {
    PcControlScreen.Draw();
}

// from lb1 batman/levels_unk.cpp
void PcControlInit(i32 count, i32 player, i32 resolve_bank) {
    PcControlScreen.Initialize(count, player, resolve_bank);
}

int NuPadGetPort(int player);
extern "C" i32 PcInputGetDeadzone(i32 port);
extern "C" i32 PcInputGetAlternateDeadzone(i32 port);
void PcInput_Call0051a230(i32 bank, i32 count);

// from lb1 batman/pccontrol_unk.cpp
void PC_CONTROL_SCREEN::Initialize(i32 count, i32 player, i32 resolve_bank) {
    if (!initialized || active) {
        return;
    }
    if (count <= 0) {
        player_count = 2;
    } else {
        player_count = count;
    }
    if (player >= 0) {
        selected_player = player;
    }
    active = 1;
    missing_binding = 0;
    phase = 1;
    for (i32 i = 0; i < player_count; ++i) {
        ports[i] = NuPadGetPort(i);
        original_ports[i] = ports[i];
        if (ports[i] == -1) {
            ports[i] = saved_ports[i];
        } else {
            PcInputCopyBindings(ports[i], 1, i);
            deadzone[i] = (f32)PcInputGetDeadzone(ports[i]);
            if (PortIsKeyboard(ports[i])) {
                keyboard_deadzone = (f32)PcInputGetAlternateDeadzone(ports[i]);
            }
        }
    }
    config_hash = HashConfiguration();
    RefreshItems();
    for (i32 i = 0; i < 12; ++i) {
        text[i].key = 0;
    }
    PcInputSuppressKeyOne(1);
    if (resolve_bank >= 0) {
        PcInput_Call0051a230(resolve_bank, player_count);
    }
    missing_binding = HasMissingBindings();
    release_frames = release_reset = 3;
    PcInputResetMouseMotion();
}

void Unk_00408220(void) {
}

static void VuVecSet_00408230(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

void Unk_InlineUser_00408230(VuVec *v, f32 x, f32 y, f32 z, f32 w) {
    VuVecSet_00408230(v, x, y, z, w);
}
