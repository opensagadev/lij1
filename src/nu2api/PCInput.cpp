// nu2api/PCInput.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#define _WIN32_WINNT 0x0501 // NOLINT(readability-identifier-naming): SDK-required Windows XP API selector.
#include <WbemIdl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include "nu2api/nucore/nuapi.h"
#include "nu2api/nucore/nupad.h"
#include "nu2api/numath/nufloat.h"
#include "nu2api/platform_files.h"
#include "pc_fmv_native.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

/* C view of PC_INPUT_RUNTIME (a C++ class): devices[].action_keys_active and captured_port. */
typedef struct NuKeyboardActionRecord { // size 0x17c
    u8 unknown_00_to_27[0x28];          // 0x000
    u8 active;                          // 0x028
    u8 unknown_29_to_17b[0x17c - 0x29]; // 0x029
} NuKeyboardActionRecord;

typedef struct NuKeyboardActionState {        // size 0x660c
    u8 unknown_0000_to_4e33[0x4e34];          // 0x0000
    NuKeyboardActionRecord records[14];       // 0x4e34
    u8 unknown_62fc_to_6607[0x6608 - 0x62fc]; // 0x62fc
    i32 fallback_action;                      // 0x6608
} NuKeyboardActionState;

/*2975970..29759ef*/
// GLOBAL: LEGOINDY 0x008314b8
extern const GUID PcWbemClassId = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
// GLOBAL: LEGOINDY 0x008314c8
extern const GUID PcWbemInterfaceId = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
extern "C" {}

struct PC_DI_JOYSTICK_STATE { // size 0x110
    i32 axes[8];              // 0x000
    i32 pov[4];               // 0x020
    u8 buttons[128];          // 0x030
    i32 extended_axes[24];    // 0x0b0
};

// Uncompiled PC control-flow reconstruction. All indexed records require native initialized domains.
// GLOBAL: LEGOINDY 0x009caee8
extern u8 PcMouseAxisModes[8];
// GLOBAL: LEGOINDY 0x009caae8
extern "C" const char *PcKeyboardLayoutNames[256];
// GLOBAL: LEGOINDY 0x009cb150
extern "C" char PcKeyboardLayoutText[512];

// Append to input_runtime.cpp. Extend config unknown_44 with metadata named in B-layout.txt.
struct PC_INPUT_EXPORT_METADATA { // size 0xc
    i16 button_count;             // 0x0
    i16 pov_count;                // 0x2
    i16 axis_count;               // 0x4
    u16 deadzone_word;            // 0x6
    u16 alternate_deadzone_word;  // 0x8
    i16 key;                      // 0xa
};

extern "C" {}

/* DIJOYSTATE2 (dinput.h): the joystick state whose axes ConfigureJoystickRanges gives a range, by offset. */
struct PC_DI_JOYSTATE2 {          // size 0x110
    LONG x;                       // 0x000
    LONG y;                       // 0x004
    LONG z;                       // 0x008
    LONG rx;                      // 0x00c
    LONG ry;                      // 0x010
    LONG rz;                      // 0x014
    LONG sliders[2];              // 0x018
    DWORD pov[4];                 // 0x020
    BYTE buttons[128];            // 0x030
    LONG velocity_x;              // 0x0b0
    LONG velocity_y;              // 0x0b4
    LONG velocity_z;              // 0x0b8
    LONG angular_velocity_x;      // 0x0bc
    LONG angular_velocity_y;      // 0x0c0
    LONG angular_velocity_z;      // 0x0c4
    LONG velocity_sliders[2];     // 0x0c8
    LONG acceleration_x;          // 0x0d0
    LONG acceleration_y;          // 0x0d4
    LONG acceleration_z;          // 0x0d8
    LONG angular_acceleration_x;  // 0x0dc
    LONG angular_acceleration_y;  // 0x0e0
    LONG angular_acceleration_z;  // 0x0e4
    LONG acceleration_sliders[2]; // 0x0e8
    LONG force_x;                 // 0x0f0
    LONG force_y;                 // 0x0f4
    LONG force_z;                 // 0x0f8
    LONG torque_x;                // 0x0fc
    LONG torque_y;                // 0x100
    LONG torque_z;                // 0x104
    LONG force_sliders[2];        // 0x108
};

/* DirectInput's C++ device interface, as far as ConfigureJoystickRanges calls it. */
struct PC_DI_DEVICE_INTERFACE {
    virtual HRESULT __stdcall QueryInterface(REFIID, void **) = 0;
    virtual ULONG __stdcall AddRef(void) = 0;
    virtual ULONG __stdcall Release(void) = 0;
    virtual HRESULT __stdcall GetCapabilities(PC_DI_CAPS *) = 0;
    virtual HRESULT __stdcall EnumObjects(void *, void *, DWORD) = 0;
    virtual HRESULT __stdcall GetProperty(REFGUID, PC_DI_PROPERTY_HEADER *) = 0;
    virtual HRESULT __stdcall SetProperty(REFGUID, const PC_DI_PROPERTY_HEADER *) = 0;
};

extern "C" {}
extern "C" {}

extern "C" {}

/* The SDK's inline NuFabs (nufloat.h): a masked copy of the float bits. */
// Not paired with a LIJ1 address: the functions here need it.
static f32 PCInputFabs(f32 f) {
    f32 rv;

    *(i32 *)&rv = *(i32 *)&f & 0x7fffffff;
    return rv;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caee8
    u8 PcMouseAxisModes[8] = {0};
}

extern void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 player_index);

void GameCam_Judder(GAMECAMERA *camera, f32 amount, i32 axis, NUVEC *position);

extern GAMECAMERA *GameCam;

i32 qrand(void);

void TorpedoHitTarget(BOLT *bolt);

// FUNCTION: LEGOINDY 0x00502720
void Torpedo_EndBolt(BOLT *bolt) {
    f32 judder;
    TorpedoHitTarget(bolt);
    judder = qrand() < 0x8000 ? 0.4f : -0.4f;
    GameCam_Judder(GameCam, judder, 2, NULL);
    NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

extern u32 areaSuitBits;

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;

extern GIZAIMESSAGESYS_s *gizaimessagesys;

GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char *name, i32 a);

extern GIZAIMESSAGE_s *g_unk009c331c;

// FUNCTION: LEGOINDY 0x0050ba10
void FUN_0050ba10(void *world) {
    g_unk009c331c = CheckGizAIMessage(gizaimessagesys, "FoundArk", 0);
}

// GLOBAL: LEGOINDY 0x009c8750
extern "C" u32 g_unk009c8750;

// FUNCTION: LEGOINDY 0x0050c270
extern "C" void fun_004cca40(void) {
    g_unk009c8750 = 0xffffffff;
    areaSuitBits = 0xffffffff;
}

extern char g_unk009c8bac[];

extern char g_unk009c8bbc;

// from lb1 legogame/unk_0050d740.cpp
// FUNCTION: LEGOINDY 0x0050d740
static i32 PickNextDiscoTile(i32 value, i32 exclude) {
    i32 list[16];
    i32 count = 0;
    i32 i;
    for (i = 0; i < g_unk009c8bbc; i++) {
        if (i != exclude && g_unk009c8bac[i] == value) {
            list[count++] = i;
        }
    }
    if (count != 0) {
        return list[NuRand(0) % count];
    }
    return -1;
}

i32 Unk_InlineUser_0050d740(i32 value, i32 exclude) {
    return PickNextDiscoTile(value, exclude);
}

// FUNCTION: LEGOINDY 0x00515750
void PC_INPUT_RUNTIME::SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
    memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
    PcMouseAxisModes[0] = x_mode;
    PcMouseAxisModes[1] = y_mode;
    PcMouseAxisModes[2] = wheel_mode;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caef0
    static PC_INPUT_RUNTIME *nu_input_state = 0;
}

// FUNCTION: LEGOINDY 0x00515780
extern "C" PC_INPUT_RUNTIME *PcInputGetRuntime(void) {
    return nu_input_state;
}

// FUNCTION: LEGOINDY 0x00515810
i32 PC_INPUT_RUNTIME::FindConfigRecord(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            return index;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x00515860
i32 PC_INPUT_RUNTIME::ConfigChecksumStep(i32 previous, i32 value) {
    if (previous & 0x80000000) {
        return (previous * 2 + 1) ^ value ^ 0x12345678;
    }
    return (previous * 2) ^ value ^ 0x12345678;
}

// FUNCTION: LEGOINDY 0x005159a0
i32 PC_INPUT_RUNTIME::FindPrimaryConfig(PC_INPUT_CONFIG *config) {
    for (i32 index = 0; index < 64; ++index) {
        if (config->product_id == primary[index].product_id && config->key == primary[index].key) {
            return index;
        }
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x005159e0
void PC_INPUT_RUNTIME::PromoteConfig(PC_INPUT_CONFIG *records, i32 count, PC_INPUT_CONFIG *config) {
    i32 index = 0;
    for (; index < count; ++index) {
        if (config->product_id == records[index].product_id && config->key == records[index].key) {
            break;
        }
    }
    if (index == count) {
        index = count - 1;
    }
    if (index > 0) {
        PCByteCopy(records + 1, records, index * sizeof(*records));
    }
    PCByteCopy(records, config, sizeof(*records));
}

// FUNCTION: LEGOINDY 0x00515a60
void PC_INPUT_RUNTIME::PromotePrimaryConfig(PC_INPUT_CONFIG *config) {
    PromoteConfig(primary, 64, config);
}

// FUNCTION: LEGOINDY 0x00515a70
void PC_INPUT_RUNTIME::fun_006d3980(i32) {
}

// FUNCTION: LEGOINDY 0x00515ba0
void PC_INPUT_RUNTIME::InitConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    memset(primary, 0, sizeof(primary));
    ReadConfiguration(primary, directory);
}

// FUNCTION: LEGOINDY 0x00515c10
void PC_INPUT_RUNTIME::fun_006d3b10(i32) {
}

// FUNCTION: LEGOINDY 0x00515c30
void PC_INPUT_RUNTIME::SanitizeConfigName(const char *name, char *destination) {
    PCByteCopy(destination, name, 63);
    destination[63] = 0;
    char *out = destination;
    for (char *in = destination; *in; ++in) {
        char c = *in;
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
            *out++ = c;
        }
    }
    *out = 0;
}

// GLOBAL: LEGOINDY 0x00920180
const char *PcInputBindingKindNames[14] = {"NOTSET",          "PADDIGITAL",      "PADANALOGUEPOS", "PADANALOGUENEG", "MOUSEDIGITAL",
                                           "MOUSEMOVEPOS",    "MOUSEMOVENEG",    "KEYDIGITAL",     "KEYDIGITALPOS",  "KEYDIGITALNEG",
                                           "KEYANALOGUEPAIR", "PADANALOGUEPAIR", "FORCEDMOUSEX",   "FORCEDMOUSEY"};

// FUNCTION: LEGOINDY 0x00515d30
void PC_INPUT_RUNTIME::FormatConfigText(char *destination, PC_INPUT_CONFIG *config) {
    char text[256];
    char part[256];
    char character[2];
    sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id, config->guid_data2, config->guid_data3);
    for (i32 i = 0; i < 8; ++i) {
        i32 c = config->guid_data4[i];
        if (c < 32) {
            sprintf(part, "%d", c);
            strcat(text, part);
        } else {
            character[0] = (char)c;
            character[1] = 0;
            sprintf(part, "'%s'", character);
            strcat(text, part);
        }
        if (i < 7) {
            strcat(text, ",");
        } else {
            strcat(text, "}, //Guid stuff\n");
        }
    }
    NuStrCpy(destination, text);
    sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n", config->button_count, config->pov_count, config->axis_count,
            config->deadzone, config->alternate_deadzone, config->key);
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]], config->axes[i][1], config->axes[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue thumb sticks\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axis_bindings[i][0]], config->axis_bindings[i][1],
                config->axis_bindings[i][2]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//analogue shoulder buttons\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 0; i < 4; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//l2,r2,l1,r1\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 4; i < 8; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//rup,rright,rdown,rleft\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 8; i < 12; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//select,l3,r3,start\n");
    NuStrCat(destination, text);
    NuStrCpy(text, "\t");
    for (i32 i = 12; i < 16; ++i) {
        sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]], config->buttons[i][1]);
        NuStrCat(text, part);
    }
    NuStrCat(text, "//lup,lright,ldown,lleft\n");
    NuStrCat(destination, text);
}

// FUNCTION: LEGOINDY 0x00516cd0
i32 PC_INPUT_RUNTIME::fun_006d4790(i32) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00516ce0
void PC_INPUT_RUNTIME::InitXInputCaps(const PC_XINPUT_CAPABILITIES *caps, PC_INPUT_DEVICE *record) {
    record->pov_count = 0;
    record->button_count = 0;
    record->axis_count = 5;
    if (record->product.Data1 == 0x028e045e || record->product.Data1 == 0x0719045e) {
        record->button_count = 10;
        record->pov_count = 1;
        record->left_trigger = 0xffff;
        record->right_trigger = 0xffff;
    } else {
        record->left_trigger = caps->motor_left;
        record->right_trigger = caps->motor_right;
        for (i32 bit = 0; bit < 32; ++bit) {
            if (caps->gamepad.buttons & (1 << bit)) {
                ++record->button_count;
            }
        }
        if ((caps->gamepad.buttons & 15) == 15) {
            record->button_count -= 4;
            record->pov_count = 1;
        }
    }
}

// Native input_runtime.cpp member.
// FUNCTION: LEGOINDY 0x00516dc0
void PC_INPUT_RUNTIME::NormalizeAxisPair(i16 *x, i16 *y) {
    f32 vx = (f32)*x;
    f32 vy = (f32)*y;
    f32 ax = PCInputFabs(vx);
    f32 ay = PCInputFabs(vy);
    f32 square = ax * ax + ay * ay;
    f32 magnitude = NuFsqrt(square);
    f32 ratio;
    if (ay > ax) {
        ratio = (f32)(32767.0 / ay);
    } else if (ax != 0.0f) {
        ratio = (f32)(32767.0 / ax);
    } else {
        ratio = 1.0f;
    }
    f32 scale = ratio * magnitude;
    ratio = (f32)(scale * 0.000030517578125);
    vx = ratio * vx;
    vy = ratio * vy;
    if (vx < -32767.0) {
        vx = -32767.0f;
    }
    if (vx > 32767.0) {
        vx = 32767.0f;
    }
    if (vy < -32767.0) {
        vy = -32767.0f;
    }
    if (vy > 32767.0) {
        vy = 32767.0f;
    }
    *x = (i16)(i32)vx;
    *y = (i16)(i32)vy;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caae8
    const char *PcKeyboardLayoutNames[256] = {0};
    // GLOBAL: LEGOINDY 0x009cb150
    char PcKeyboardLayoutText[512] = {0};
}

// FUNCTION: LEGOINDY 0x00517a00
void PC_INPUT_RUNTIME::BuildKeyboardLayoutNames(u32 layout_id) {
    char *text = PcKeyboardLayoutText;
    char name[16];
    sprintf(name, "%08.8i32x", layout_id);
    HKL layout = LoadKeyboardLayoutA(name, 1);
    for (i32 key = 0; key < 255; ++key) {
        PcKeyboardLayoutNames[key] = "?";
        u32 character = MapVirtualKeyExA(key, 3, layout);
        if (character >= 0x20 && character <= 0x5a) {
            PcKeyboardLayoutNames[key] = text;
            text[0] = character;
            text[1] = 0;
            text += 2;
        }
    }
}

extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x00515c20
extern "C" void fun_006d3b20(void) {
}

// FUNCTION: LEGOINDY 0x00517ac0
extern "C" void fun_006d4d60(void) {
}

// FUNCTION: LEGOINDY 0x00517b30
extern "C" void PcInput_SetStringUCGfxRemapFn(void (*callback)(i32, char *)) {
    TextInputNameCallback = callback;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caef4
    i8 PcInputActionOrder[20] = {0};
}

// FUNCTION: LEGOINDY 0x00518530
extern "C" void PcInputSetActionOrder(const i8 *order) {
    i8 *destination;
    i32 value;
    PcInputActionOrder[0] = -1;
    if (order != NULL) {
        destination = PcInputActionOrder;
        do {
            value = *order++;
            *destination++ = value;
        } while (value >= 0);
    }
}

// The DirectX SDK "XInput and DirectInput" IsXInputDevice sample.
// FUNCTION: LEGOINDY 0x00518560
extern "C" BOOL IsXInputProduct(const GUID *product) {
    IWbemLocator *locator = NULL;
    IEnumWbemClassObject *enumerator = NULL;
    IWbemClassObject *devices[20] = {NULL};
    IWbemServices *services = NULL;
    BSTR namespace_name = NULL;
    BSTR device_id = NULL;
    BSTR class_name = NULL;
    DWORD returned = 0;
    bool is_xinput = false;
    UINT index = 0;
    VARIANT value;
    HRESULT hr;

    hr = CoInitialize(NULL);
    bool cleanup_com = SUCCEEDED(hr);

    hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER, PcWbemInterfaceId, (LPVOID *)&locator);
    if (FAILED(hr) || locator == NULL) {
        goto cleanup;
    }

    namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
    if (namespace_name == NULL) {
        goto cleanup;
    }
    class_name = SysAllocString(L"Win32_PNPEntity");
    if (class_name == NULL) {
        goto cleanup;
    }
    device_id = SysAllocString(L"DeviceID");
    if (device_id == NULL) {
        goto cleanup;
    }

    hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL, &services);
    if (FAILED(hr) || services == NULL) {
        goto cleanup;
    }

    CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL,
                      EOAC_NONE);

    hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
    if (FAILED(hr) || enumerator == NULL) {
        goto cleanup;
    }

    for (;;) {
        hr = enumerator->Next(10000, 20, devices, &returned);
        if (FAILED(hr)) {
            goto cleanup;
        }
        if (returned == 0) {
            break;
        }

        for (index = 0; index < returned; index++) {
            hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
            if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
                if (wcsstr(value.bstrVal, L"IG_")) {
                    DWORD pid = 0;
                    DWORD vid = 0;
                    WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
                    if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
                        vid = 0;
                    }
                    WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
                    if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
                        pid = 0;
                    }

                    DWORD vid_pid = MAKELONG(vid, pid);
                    if (vid_pid == product->Data1) {
                        is_xinput = true;
                        goto cleanup;
                    }
                }
            }
            if (devices[index]) {
                devices[index]->Release();
                devices[index] = NULL;
            }
        }
    }

cleanup:
    if (namespace_name) {
        SysFreeString(namespace_name);
    }
    if (device_id) {
        SysFreeString(device_id);
    }
    if (class_name) {
        SysFreeString(class_name);
    }
    for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
        if (devices[index]) {
            devices[index]->Release();
            devices[index] = NULL;
        }
    }
    if (enumerator) {
        enumerator->Release();
        enumerator = NULL;
    }
    if (locator) {
        locator->Release();
        locator = NULL;
    }
    if (services) {
        services->Release();
        services = NULL;
    }

    if (cleanup_com) {
        CoUninitialize();
    }

    return is_xinput;
}

// FUNCTION: LEGOINDY 0x00518870
extern "C" void ConfigureJoystickRanges(NuKeyboardDevice *device) {
    if (device == NULL) {
        return;
    }
    PC_DI_RANGE range;
    // MATCH-EXCEPTION: retail calls SetProperty through the C++ interface (method loaded before the arguments).
    PC_DI_DEVICE_INTERFACE *input = (PC_DI_DEVICE_INTERFACE *)device;
    range.header.size = 24;
    range.header.header_size = 16;
    range.header.how = 1;
    range.minimum = -32768;
    range.maximum = 32767;
    range.header.object = offsetof(PC_DI_JOYSTATE2, x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rx);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, ry);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, rz);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_velocity_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, velocity_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, angular_acceleration_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, acceleration_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_x);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_y);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, torque_z);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[0]);
    input->SetProperty(*(const GUID *)4, &range.header);
    range.header.object = offsetof(PC_DI_JOYSTATE2, force_sliders[1]);
    input->SetProperty(*(const GUID *)4, &range.header);
}

extern "C" {}

// FUNCTION: LEGOINDY 0x00518bf0
NuKeyboardOwner::~NuKeyboardOwner() {
    rescan_interval = 0.0f;
    rescan_count = 0;
    rescan_timer = 0.0f;
    device_count = 0;
}

// FUNCTION: LEGOINDY 0x00518c00
i32 NuKeyboardOwner::GetMouseCaps(i32 *axes, i32 *buttons) {
    if (mouse_axes != 0 && mouse_buttons != 0) {
        *axes = mouse_axes;
        *buttons = mouse_buttons;
        return 1;
    }
    *axes = 0;
    *buttons = 0;
    return 0;
}

// Native NuKeyboardOwner cohort, append to pc_input.cpp.
// FUNCTION: LEGOINDY 0x00518c40
i32 NuKeyboardOwner::SetMouseCooperative(i32 value) {
    i32 previous = mouse_cooperative;
    if (previous == value) {
        return value;
    }
    mouse_cooperative = value;
    if (mouse != NULL) {
        mouse->Unacquire();
        if (value) {
            mouse->SetCooperativeLevel(PCInputInstance, 5);
        } else {
            mouse->SetCooperativeLevel(PCInputInstance, 6);
        }
        mouse->Acquire();
    }
    return previous;
}

// FUNCTION: LEGOINDY 0x00518ca0
void NuKeyboardOwner::SetMouseEnabled(u8 enabled) {
    mouse_enabled = enabled;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caf20
    PC_DI_MOUSE_STATE PcMouseSamples[2] = {0};
    // GLOBAL: LEGOINDY 0x009cb358
    static i32 nu_keyboard_device_flags = 0;
    // GLOBAL: LEGOINDY 0x009cb353
    i8 PcMouseSampleIndex = 0;
}

// FUNCTION: LEGOINDY 0x00518cb0
const PC_DI_MOUSE_STATE *NuKeyboardOwner::PollMouse() {
    if ((nu_keyboard_device_flags & 1) || mouse == NULL || !mouse_enabled) {
        return NULL;
    }
    if (mouse->Poll() < 0) {
        mouse->Acquire();
        i32 old = mouse_cooperative;
        mouse_cooperative = old == 0;
        SetMouseCooperative(old);
        return NULL;
    }
    PcMouseSampleIndex ^= 1;
    mouse->GetDeviceState(20, &PcMouseSamples[PcMouseSampleIndex]);
    return &PcMouseSamples[PcMouseSampleIndex];
}

extern "C" { // GLOBAL: LEGOINDY 0x009200d4
    i32 dat_00824fb8 = 20;
}

// FUNCTION: LEGOINDY 0x00518d40
extern "C" void fun_006d5860(void) {
}

// FUNCTION: LEGOINDY 0x00518d50
extern "C" i32 fun_006d5870(void) {
    return dat_00824fb8;
}

// FUNCTION: LEGOINDY 0x00518d60
extern "C" i32 fun_006d5880(void) {
    return dat_00824fb8;
}

extern "C" { // GLOBAL: LEGOINDY 0x009caf1c
    static u32 mbuttons = 0;
}

// FUNCTION: LEGOINDY 0x00518d70
extern "C" void fun_006d5890(void) {
}

// FUNCTION: LEGOINDY 0x00518d80
void NuMouseRead(void) {
}

// FUNCTION: LEGOINDY 0x00518d90
u32 NuMouseReadButtons(void) {
    return mbuttons;
}

// GLOBAL: LEGOINDY 0x009cb148
static u32 PcMousePressedMask = 0;

// FUNCTION: LEGOINDY 0x00518da0
extern "C" u32 PcMouseGetPressedMask(void) {
    return PcMousePressedMask;
}

// FUNCTION: LEGOINDY 0x00518db0
extern "C" u32 NuMouseButtonDown(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & mbuttons;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00518dd0
extern "C" u32 PcMouseButtonPressed(i32 button) {
    if (button >= 0 && button < 4u) {
        return (1 << button) & PcMousePressedMask;
    }
    return 0;
}

/* Add out-of-line definitions to existing pc_input.cpp. The actual global
   nu_keyboard_owner in data.cpp then uses genuine VC8 CRT construction/destruction. */
// FUNCTION: LEGOINDY 0x00518e30
void NuKeyboardOwner::ScheduleRescan(f32 interval, i32 repetitions) {
    rescan_interval = interval;
    rescan_count = repetitions;
    rescan_timer = interval;
}

// FUNCTION: LEGOINDY 0x00518e50
i32 NuKeyboardOwner::HasMouse() {
    return mouse != NULL;
}

// FUNCTION: LEGOINDY 0x00518e60
i32 NuKeyboardOwner::HasDevice() {
    return device != NULL;
}

extern "C" {}

// FUNCTION: LEGOINDY 0x00518e20
void NuKeyboardOwner::fun_006d5940() {
}

// FUNCTION: LEGOINDY 0x00519020
extern "C" f32 PcMouseGetAccumulatedX(void) {
    PC_INPUT_RUNTIME *runtime = nu_input_state;
    return runtime->mouse.accumulated[0];
}

/* Eases the smoothed mouse axis towards the latest delta and returns it scaled, with a small dead zone. */
// Not paired with a LIJ1 address: the functions here need it.
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
    f32 value = nu_input_state->mouse.delta[axis] - nu_input_state->mouse.smoothed[axis];
    value = value * 0.125 + nu_input_state->mouse.smoothed[axis];
    nu_input_state->mouse.smoothed[axis] = value;
    value = value * 4.0;
    if (PCInputFabs(value) < 0.01f) {
        value = 0.0f;
    }
    return value;
}

// FUNCTION: LEGOINDY 0x005190b0
extern "C" f32 NuMouseReadXRel(void) {
    return NuMouseSmoothAxis(0);
}

// FUNCTION: LEGOINDY 0x005190c0
extern "C" f32 NuMouseReadYRel(void) {
    return NuMouseSmoothAxis(1);
}

// FUNCTION: LEGOINDY 0x00519170
extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
    nu_input_state->SetThresholds(threshold, motion, ramp);
}

// FUNCTION: LEGOINDY 0x005193f0
extern "C" i32 PcInputHasBinding(i32 port, i32 kind, i32 value) {
    return nu_input_state->HasBinding(port, kind, value);
}

// FUNCTION: LEGOINDY 0x00519440
extern "C" void PcInputCopyBindings(i32 port, i32 to_auxiliary, i32 bank) {
    nu_input_state->CopyBindings(port, to_auxiliary, bank);
}

// FUNCTION: LEGOINDY 0x00519480
extern "C" i32 PcInputPlayerOnKeyboardMouse(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005194a0
extern "C" i32 PcInputPlayerOnKeyboardMouse2(i32 player) {
    i32 port = NuPadGetPort(player);
    if (port == 10 || port == 12) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x005194c0
extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
    i32 port = NuPadGetPort(player);
    return port >= 10 && port <= 13;
}

// FUNCTION: LEGOINDY 0x005194e0
extern "C" void PcInputSetStateInitializedCallback(void (*callback)(PC_INPUT_RUNTIME *)) {
    PcInputStateInitializedCallback = callback;
}

// FUNCTION: LEGOINDY 0x005196d0
extern "C" i32 GamePadReadBackend(FRAME_PAD *pad, i32 ignored) {
    return NuPadRead(pad);
}

// FUNCTION: LEGOINDY 0x005196e0
extern "C" void fun_006d6030(void) {
}

// FUNCTION: LEGOINDY 0x005196f0
extern "C" i32 fun_006d6040(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00519700
extern "C" i32 fun_006d6050(void) {
    return 0;
}

// FUNCTION: LEGOINDY 0x00519710
extern "C" PC_DI_MOUSE_STATE *PcMouseCurrentSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex];
}

// FUNCTION: LEGOINDY 0x00519730
extern "C" PC_DI_MOUSE_STATE *PcMousePreviousSample(void) {
    return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

// FUNCTION: LEGOINDY 0x00519750
extern "C" i32 NuPad_Interface_GetMaxDevices(void) {
    return 14;
}

// FUNCTION: LEGOINDY 0x00519760
extern "C" void NuPadOpenPS(FRAME_PAD *pad) {
    pad->flags |= 4;
}

// FUNCTION: LEGOINDY 0x00519770
extern "C" void fun_006d60c0(void) {
}

// FUNCTION: LEGOINDY 0x00519780
extern "C" void NuPadClosePS(FRAME_PAD *pad) {
    pad->flags &= ~4;
}

// FUNCTION: LEGOINDY 0x00519850
void Unk_00519850(void) {
}

// FUNCTION: LEGOINDY 0x00519930
void Unk_00519930(void) {
}

// FUNCTION: LEGOINDY 0x00519960
void Unk_00519960(void) {
}

// GLOBAL: LEGOINDY 0x009cb38c
extern i32 g_unk009cb38c;

extern f32 FmvOverlayTimer;

extern i32 nu_keyboard_no_key_state;

// FUNCTION: LEGOINDY 0x00519970
extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
    if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
        return 0;
    }
    if (nu_keyboard_no_key_state == 0) {
        FmvOverlayTimer = 0.5f;
        nu_keyboard_no_key_state = 1;
        return 1;
    }
    FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
    if (FmvOverlayTimer <= 0.0f) {
        FmvOverlayTimer += 0.125;
        if (FmvOverlayTimer <= 0.0f) {
            FmvOverlayTimer = 0.0f;
        }
        return 1;
    }
    return 0;
}

// GLOBAL: LEGOINDY 0x009cb352
static i8 g_nuKeyboardPageIndex = 0;

// GLOBAL: LEGOINDY 0x009caf48
static u8 g_nuKeyboardPages[0x200] = {0};

// FUNCTION: LEGOINDY 0x00519a20
extern "C" i32 NuKeyboard(i32 key) {
    return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

// FUNCTION: LEGOINDY 0x00519a40
i32 NuKeyboard_db(i32 key) {
    i32 page = g_nuKeyboardPageIndex;
    u8 current = g_nuKeyboardPages[(page << 8) + key];
    if (current != 0 && (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00519a80
i32 Unk_00519a80(void) {
    return g_unk009cb38c;
}

// GLOBAL: LEGOINDY 0x009cb35c
extern i32 g_unk009cb35c;

// FUNCTION: LEGOINDY 0x00519a90
i32 Unk_00519a90(void) {
    return g_unk009cb35c;
}

// GLOBAL: LEGOINDY 0x009cb6c4
static i32 PcKeyboardPressedKey = 0;

struct RsKeyboardVt {
    char p0[0x1c];
    i32(__stdcall *fn1c)(void *);
    char p1c[0x24 - 0x20];
    i32(__stdcall *fn24)(void *, i32, void *);
    char p28[0x64 - 0x28];
    i32(__stdcall *fn64)(void *);
};

struct RsKeyboard {
    RsKeyboardVt *methods;
};

struct Unk009cbc88Obj {
    char p0[0x24];
    RsKeyboard *device;
    i32 poll_status;
    i32 key_count;
    u8 *Fnlb1x_51e_b90();
};

extern Unk009cbc88Obj g_unk009cbc88;

// GLOBAL: LEGOINDY 0x009cb6cc
static i32 PcKeyboardHeldKey = 0;

// GLOBAL: LEGOINDY 0x009cb6c8
static i32 PcKeyboardPreviousKey = 0;

// FUNCTION: LEGOINDY 0x00519aa0
void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
    i8 page = g_nuKeyboardPageIndex;
    i32 i;
    PcKeyboardPreviousKey = PcKeyboardHeldKey;
    if (g_nuKeyboardPages[page * 0x100 + PcKeyboardHeldKey] == 0) {
        PcKeyboardHeldKey = 0;
    }
    for (i = 0; i < g_unk009cbc88.key_count; ++i) {
        if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[page * 0x100 + i] != 0 && i != PcKeyboardPreviousKey) {
            PcKeyboardHeldKey = i;
            break;
        }
    }
    PcKeyboardPressedKey = PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
    if (shift != NULL) {
        *shift = g_nuKeyboardPages[page * 0x100 + 0x2a] != 0 || g_nuKeyboardPages[page * 0x100 + 0x36] != 0;
    }
    if (key != NULL) {
        *key = PcKeyboardHeldKey;
    }
    if (pressed != NULL) {
        *pressed = PcKeyboardPressedKey;
    }
    *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// FUNCTION: LEGOINDY 0x00519b70
// name is a pairing hint (saga-pc-guess): verify
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
    if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
        PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
        PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
        PcKeyQueueTail = PcKeyQueueTail + 1;
        return 1;
    }
    return 0;
}

// FUNCTION: LEGOINDY 0x00519bd0
//  from saga-pc nu2api/PCInput.cpp
extern "C" void PcKeyUp(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 0;
}

// FUNCTION: LEGOINDY 0x00519be0
extern "C" void NuKeyboardEnableAllDevices(void) {
    nu_keyboard_device_flags = 7;
}

// FUNCTION: LEGOINDY 0x00519bf0
extern "C" void NuKeyboardEnableKeyboardMouse(void) {
    nu_keyboard_device_flags = 3;
}

// FUNCTION: LEGOINDY 0x00519c00
extern "C" void NuKeyboardDisableDevices(void) {
    nu_keyboard_device_flags = 0;
}

extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x009cb39a
    i8 TextInputLastDeviceIndex = 0;

    // FUNCTION: LEGOINDY 0x00519ea0
    void PcInput_SetCtrlStringPlayer(i32 device) {
        TextInputLastDeviceIndex = (i8)device;
    }

    // FUNCTION: LEGOINDY 0x00519eb0
    i32 PcInput_GetCtrlStringPlayer(void) {
        return TextInputLastDeviceIndex;
    }
}

// FUNCTION: LEGOINDY 0x00519c10
extern "C" void PcKeyDown(i32 scan_code) {
    PcPressedScanCodes[scan_code] = 1;
    i32 modifiers = 0;
    if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
        modifiers = 1;
    }
    if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
        modifiers |= 2;
    }
    if (PcPressedScanCodes[184]) {
        modifiers |= 4;
    }
    switch (scan_code) {
        case 0x1d:
        case 0x2a:
        case 0x36:
        case 0x38:
        case 0x9d:
        case 0xb8:
            return;
    }
    QueueKeyPress(scan_code, modifiers);
}

// FUNCTION: LEGOINDY 0x00519ec0
extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
    time /= period;
    return 1.0f - 1.0f / NuPow(2.0f, time);
}

// FUNCTION: LEGOINDY 0x00519f00
extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
    i32 current = *value;
    f32 step = (target - current) * rate;
    step += current;
    *value = step;
}

// FUNCTION: LEGOINDY 0x00519f40
extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
    target -= *value;
    target *= rate;
    *value += target;
}

extern "C" { // GLOBAL: LEGOINDY 0x009cb6a0
    f32 PcMouseInterpolation = 0;
}

// FUNCTION: LEGOINDY 0x00519f70
void PcMouseUpdateInterpolation(void) {
    f32 elapsed = NuTimeGetFrameTime();
    PcMouseInterpolation = 1.0f - 1.0f / NuPow(2.0f, (f32)(elapsed * 4.0));
}

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" { // GLOBAL: LEGOINDY 0x009cb398
    volatile u8 PcKeyQueueHead = 0;
    // GLOBAL: LEGOINDY 0x009cb399
    volatile u8 PcKeyQueueTail = 0;
    // GLOBAL: LEGOINDY 0x009cb3a0
    volatile u8 PcKeyQueueScanCodes[256] = {0};
    // GLOBAL: LEGOINDY 0x009cb4a0
    volatile u8 PcKeyQueueModifiers[256] = {0};
}

// FUNCTION: LEGOINDY 0x0051a220
void Unk_0051a220(void) {
}

// FUNCTION: LEGOINDY 0x0051a3c0
extern "C" i32 NuKeyGet(u32 *modifiers) {
    i32 scan_code;
    if (PcKeyQueueTail != PcKeyQueueHead) {
        scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
        if (modifiers != NULL) {
            *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
        }
        PcKeyQueueHead = PcKeyQueueHead + 1;
        return scan_code;
    }
    return -1;
}

// FUNCTION: LEGOINDY 0x0051a420
extern "C" void NuKeyFlush(void) {
    PcKeyQueueHead = PcKeyQueueTail;
}

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x0051a430
void PC_INPUT_RUNTIME::WriteConfigText(const char *directory, PC_INPUT_CONFIG *config) {
    char name[64];
    char path[1024];
    char text[2048];
    if (!config->name[0]) {
        return;
    }
    SanitizeConfigName(config->name, name);
    sprintf(path, "%s%s_v%d.txt", directory, name, config->key);
    FILE *file = PcOpenPlatformFile(path, "", 0, "w");
    if (file != NULL) {
        FormatConfigText(text, config);
        i32 length = NuStrLen(text);
        fwrite(text, length, 1, file);
        fclose(file);
    }
}

// FUNCTION: LEGOINDY 0x0051a500
void PC_INPUT_RUNTIME::ExportPortConfig(i32 port, PC_INPUT_CONFIG *config) {
    ExportConfig(port, config, 0, 0, 0);
}

// FUNCTION: LEGOINDY 0x0051a520
PC_INPUT_CONFIG *PC_INPUT_RUNTIME::FindPortConfig(u8 mask, i32 port) {
    return FindConfig(mask, port, 0);
}

// FUNCTION: LEGOINDY 0x0051a540
void PC_INPUT_RUNTIME::InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback) {
    PC_INPUT_CONFIG *config = FindConfig(mask, port, key);
    if (config == NULL) {
        if (!fallback) {
            return;
        }
        config = FindConfig(mask, port, -1);
        if (config == NULL) {
            return;
        }
    }
    InstallConfig(config, port, config->key, auxiliary, auxiliary_port);
}

// FUNCTION: LEGOINDY 0x0051a700
i32 PC_INPUT_RUNTIME::SelectConfigurationKey(i32 key, i32 port) {
    return SelectConfiguration(port, key, key);
}

extern "C" {}
extern "C" {}

extern char g_pcInputName[];

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

class InputRemapClass {
  public:
    u8 pad_0x0[0x1];
    i32 MakeCtrlStringEx(int pad, int ctrl, char *out, int a4, int a5, int a6, int a7, char *brackets);
    void FUN_0051b750();
    i32 FUN_0051c2b0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
    void DebugGenMappingText(char *out, KNOWNJOYPADMAPPINGS *m);
    void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

extern class InputRemapClass;

// GLOBAL: LEGOINDY 0x009caef0
// static in saga-pc too; also used by the PCSettingsManager code further down
static InputRemapClass *g_inputRemap = 0;

// FUNCTION: LEGOINDY 0x0051b1c0
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
    g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
    return g_pcInputName;
}

// FUNCTION: LEGOINDY 0x0051b230
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
    InputRemapClass *remap = g_inputRemap;
    if (pad < 0) {
        pad = 0;
    }
    pad = NuPadGetPort(pad);
    if (ctrl >= 0) {
        return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
    }
    *out = 0;
    return 0;
}

// FUNCTION: LEGOINDY 0x0051b280
extern "C" u8 PcInput_SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
    return nu_input_state->SelectConfiguration(port, key, auxiliary_index);
}

// FUNCTION: LEGOINDY 0x0051b5f0
i32 PC_INPUT_RUNTIME::HasConfig(i32 port, u8 mask) {
    return FindConfig(mask, port, 0) != NULL;
}

// FUNCTION: LEGOINDY 0x0051b750
void PC_INPUT_RUNTIME::SaveConfiguration() {
    char directory[1024];
    /* Retail passes only the folder; the two missing %s read the company and product arguments that
       PcGetUserFolder left on the stack (cdecl cleanup is deferred). */
    sprintf(directory, "%s\\%s\\%s\\", PcGetUserFolder(PcCompanyName, PcProductName));
    WriteConfiguration(primary, 64, directory);
}

// FUNCTION: LEGOINDY 0x0051bf20
extern "C" void PcInputSavePlayerConfig(i32 player) {
    PC_INPUT_RUNTIME *state = nu_input_state;
    PC_INPUT_CONFIG config;
    i32 port = NuPadGetPort(player);
    state->ExportConfig(port, &config, 0, 0, 0);
    state->PromoteConfig(state->primary, 64, &config);
    state->SaveConfiguration();
}

extern "C" {}

// FUNCTION: LEGOINDY 0x0051c790
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons, u8 *unknown,
                                i32 *flags) {
    if (nu_input_state != NULL) {
        return nu_input_state->ReadSample(port, lx, ly, rx, ry, l1, l2, r1, r2, buttons, unknown, flags);
    }
    return 0;
}
