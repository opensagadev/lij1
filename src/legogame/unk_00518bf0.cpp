// legogame/unk_00518bf0.cpp: ported from lb1.
#include "lb1/legogame/windowoptions_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <wchar.h>
#include <windows.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

// +0 and +8 are zeroed via fldz/fst (float), +4 and +0xc via eax (int).
struct Unk00518bf0 {
    float f0;
    int i4;
    float f8;
    int ic;

    void Reset();
    void Set(float a, int b);
};

struct PC_INPUT_HASHBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_HASHVIEW {
    u8 pad0[0x635c - 0x0];
    PC_INPUT_HASHBIND auxiliary_bindings[4][32];
    i32 HashAuxiliaryBindings();
};

struct ThresholdView {
    char pad0[0x6568];
    i32 axis_threshold;
    i32 motion_threshold;
    f32 ramp_seconds;
    void SetThresholds(f32 threshold, i32 motion, f32 ramp);
};

struct Unk_lb1x0051c7b0_s {
    u8 unk_00[0x408];
    u8 value; // 0x408
    u8 Get();
};

struct Unk_lb1x0051c7c0_s {
    u8 unk_00[0x30];
    i32 value; // 0x30
    i32 Get();
};

struct Unk_lb1x0051c7d0_s {
    u8 unk_00[0x4e12];
    u8 value; // 0x4e12
    void Set(u8 v);
};

struct Unk_lb1x0051c7e0_s {
    u8 unk_00[0x4e5c];

    struct {
        u8 action_keys_active;
        u8 pad[0x17c - 1];
    } devices[14]; // 0x4e5c

    void SetActionKeysActive(i32 port, u8 active);
};

struct Unk_lb1x0051c800_s {
    u8 unk_00[0x6608];
    i32 value; // 0x6608
    void Set(i32 v);
};

struct Unk_lb1x0051c810_s {
    u8 unk_00[0x6608];
    i32 value; // 0x6608
    i32 Get();
};

struct Unk_lb1x0051c820_s {
    u8 unk_00[0x67e4];
    i32 value; // 0x67e4
    void Set();
};

struct PC_INPUT_RUNTIME_MOUSEVIEW {
    void SetMouseAxisModes(u8 x_mode, u8 y_mode, u8 wheel_mode);
};

struct PC_INPUT_BINDING {
    u8 kind;
    u8 pad;
    i16 value;
};

struct PC_INPUT_DEVICE { // size 0x17c
    i32 kind;            // 0: no device
    u8 pad[0x14];
    i16 button_count;
    i8 axis_count;
    i8 pov_count;
    u8 deadzone;
    u8 alternate_deadzone;
    u8 pad2[0x6e - 0x1e];
    PC_INPUT_BINDING bindings[32];

    struct {
        i16 first;
        i16 second;
    } reset_pairs[32];

    u8 pad3[0x17c - 0x16e];
};

struct Rec9c {
    char pad0[0x40];
    i32 f40;
    char pad44[0x5e - 0x44];
    u16 f5e;
    char pad60[0x9c - 0x60];
};

struct PC_INPUT_RECORD { // size 0x6
    u8 state;
    i8 key_a;
    i8 key_b;
    u8 pad;
    u16 value;
};
struct PC_INPUT_CONFIG;

struct PC_INPUT_RUNTIME {
    u8 pad0[0x4e0b - 0x0];
    char blocked_keys[0x4e34 - 0x4e13];
    PC_INPUT_DEVICE devices[14];
    u8 pad62f4[0x6300 - 0x62f4];
    f32 mouse_accumulated[3]; // 0x6300
    u8 pad630c[0x635c - 0x630c];
    PC_INPUT_BINDING auxiliary_bindings[4][32];
    u8 pad655c[0x660c - 0x655c];
    i32 captured_port; // 0x660c
    u8 pad6610[0x67e4 - 0x6610];
    i8 keyboard_ui_override; // 0x67e4
    u8 pad67e5[0x67e8 - 0x67e5];
    i32 record_count;
    u8 pad67ec[0x67f0 - 0x67ec];
    i32 replay_length; // 0x67f0
    PC_INPUT_RECORD records[32];
    void SetBlockedKeys(const char *keys);
    void SetKeyboardUiOverride(i32 value);
    i32 KeyboardPortFor(i32 port, i32 index);
    i32 ConfigChecksumStep(i32 previous, i32 value);
    i32 GetReplayLength();
    void GetDeviceCounts(i32 port, i32 *buttons, i32 *axes, i32 *povs);
    i32 IsActionBound(i32 port, i32 action, i32 auxiliary, i32 bank);
    void ResetInputRecords();
    void AddInputRecord(i32 a, i32 b, i32 c, u16 d);
    void InitializeDefaultRecords();
    i32 HasBinding(i32 port, i32 kind, i32 value);
    void ClearResetPairs();
    i32 FindConfigRecord(Rec9c *records, i32 count, Rec9c *config);
    void PromotePrimaryConfig(Rec9c *config);
    i32 SelectConfigurationKey(i32 key, i32 port);
    PC_INPUT_CONFIG *FindPortConfig(u8 mask, i32 port);
    void ClearMouseAccumulation();
    void ExportPortConfig(i32 port, PC_INPUT_CONFIG *config);
    i32 HasConfig(i32 port, u8 mask);
};

struct PC_INPUT_CMD {
    i8 active;
    i8 axis;
    i8 button;
    i8 pad3;
    u16 value;
};

struct PC_INPUT_RUNTIME_CMDVIEW {
    char pad0[0x67e4];
    i32 record_count;
    char pad1[0x67f0 - 0x67e8];
    PC_INPUT_CMD commands[32];
    i32 FindButtonCommand(i32 button);
    i32 FindAxisCommand(i32 axis, i32 active);
    i32 GetCommand(i32 action, i32 *active, i32 *axis, i32 *button, i32 *value);
    i32 FindCommand(i32 active, i32 code);
    void InsertInputRecord(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02, u16 unknown_04);
};

struct XICapsView {
    char pad0[4];
    u16 buttons;
    char pad1[10];
    u16 motor_left;
    u16 motor_right;
};

struct XIRecordView {
    char pad0[8];
    u32 Data1;
    char pad1[0x18 - 0xc];
    i16 button_count;
    u8 axis_count;
    u8 pov_count;
    char pad2[4];
    u32 left_trigger;
    u32 right_trigger;
};

struct XIRuntimeView {
    void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
    void FUN_00516dc0(i16 *x, i16 *y);
};

struct PC_INPUT_RUNTIME_PRIMARYVIEW {
    Rec9c primary[64];
    i32 FindPrimaryConfig(Rec9c *config);
};

struct Unk005159e0View {
    void FUN_005159e0(Rec9c *arr, i32 count, Rec9c *entry);
};

struct Unk00515ba0 {
    void FUN_00515a80(void *dest, const char *path);
    void FUN_00515ba0();
};

struct Unk_lb1x0051d7f0_s {
    u8 unk_00[0x6604];
    i32 value; // 0x6604
    void Set(i32 v);
};

struct PC_CAPTURE_REC {
    u8 kind[3];
    u8 rest[7];
};

struct PC_INPUT_RUNTIME_CAPVIEW {
    char pad0[0x4e0c];
    i32 completed_mask;
    char pad1[0x6345 - 0x4e10];
    u8 port_activity[14];
    char pad2[0x6576 - 0x6353];
    PC_CAPTURE_REC staged_capture[14];
    char pad3[10];
    PC_CAPTURE_REC captures[14];
    void AdvanceCaptureRecords();
};

struct Unk00517990View {
    void CopyCapture(i32 idx, i32 flag, i32 slot);
};

struct Unk0051dc90Binding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct Unk0051dc90Device {
    Unk0051dc90Binding bindings[4];
    char pad10[0x17c - 0x10];
};

struct Unklb1x0051dc90View {
    char pad0[0x4ea2];
    Unk0051dc90Device devices[14];
    u32 Fn(i32 port, u32 buttons);
};

struct Unk00517a00View {
    void GenerateAsciiKeyTable(i32 layout_id);
};

struct Unk_lb1x0051e020_s {
    u8 unk_00[0x6354];
    i32 value; // 0x6354
    void Set(i32 v);
};

struct Unk_lb1x0051e030_s {
    u8 unk_00[0x67e4];
    i32 value; // 0x67e4
    i32 Get();
};

struct Unk_lb1x0051e040_s {
    u8 unk_00[0x67e8];
    i32 value; // 0x67e8
    i32 Get();
};
struct CjrGuid;

struct CjrHeader {
    ULONG size;
    ULONG header_size;
    ULONG object;
    ULONG how;
};

struct CjrRange {
    CjrHeader header;
    LONG minimum;
    LONG maximum;
};

struct CjrDevice {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual LONG __stdcall SetProperty(const CjrGuid &guid, CjrHeader *header);
};

struct IWbemClassObject {
    virtual LONG __stdcall v0(const GUID &, void **);
    virtual ULONG __stdcall v1();
    virtual ULONG __stdcall Release();
    virtual LONG __stdcall v3();
    virtual LONG __stdcall Get(const WCHAR *name, LONG flags, VARIANT *value, LONG *type, LONG *flavor);
};

struct IEnumWbemClassObject {
    virtual LONG __stdcall v0(const GUID &, void **);
    virtual ULONG __stdcall v1();
    virtual ULONG __stdcall Release();
    virtual LONG __stdcall v3();
    virtual LONG __stdcall Next(LONG timeout, ULONG count, IWbemClassObject **objects, ULONG *returned);
};

struct IWbemServices {
    virtual LONG __stdcall v0(const GUID &, void **);
    virtual ULONG __stdcall v1();
    virtual ULONG __stdcall Release();
    virtual LONG __stdcall v3();
    virtual LONG __stdcall v4();
    virtual LONG __stdcall v5();
    virtual LONG __stdcall v6();
    virtual LONG __stdcall v7();
    virtual LONG __stdcall v8();
    virtual LONG __stdcall v9();
    virtual LONG __stdcall v10();
    virtual LONG __stdcall v11();
    virtual LONG __stdcall v12();
    virtual LONG __stdcall v13();
    virtual LONG __stdcall v14();
    virtual LONG __stdcall v15();
    virtual LONG __stdcall v16();
    virtual LONG __stdcall v17();
    virtual LONG __stdcall CreateInstanceEnum(BSTR cls, LONG flags, void *ctx, IEnumWbemClassObject **out);
};

struct IWbemLocator {
    virtual LONG __stdcall v0(const GUID &, void **);
    virtual ULONG __stdcall v1();
    virtual ULONG __stdcall Release();
    virtual LONG __stdcall ConnectServer(BSTR ns, BSTR user, BSTR pass, BSTR locale, LONG flags, BSTR authority, void *ctx,
                                         IWbemServices **out);
};

struct Unklb1x0051e8b0Obj {
    f32 f0;
    i32 i4;
    f32 f8;
    i32 ic;
    char p0[0x24 - 0x10];
    i32 i24;
    i32 i28;
    char p1[0x3c - 0x2c];
    i32 i3c;
    u8 b40;
    Unklb1x0051e8b0Obj();
};

// from saga-pc nu2api/PCInput.cpp; mouse.position[0] at 0x62fc+0x30 (PCInput.h)
struct Unk00519150MouseRuntime {
    u8 pad[0x632c];
    f32 position_x;
    f32 position_y;
};
struct MouseDevice;

struct MouseDeviceVtbl {
    char pad00[8];
    void(__stdcall *release)(MouseDevice *);
    char pad0[0x1c - 0xc];
    i32(__stdcall *acquire)(MouseDevice *);
    i32(__stdcall *unacquire)(MouseDevice *);
    i32(__stdcall *get_state)(MouseDevice *, u32, void *);
    char pad1[0x34 - 0x28];
    i32(__stdcall *set_cooperative_level)(MouseDevice *, void *, u32);
    char pad2[0x64 - 0x38];
    i32(__stdcall *poll)(MouseDevice *);
};

struct MouseDevice {
    MouseDeviceVtbl *methods;
};
struct ShutCom;

struct NuKeyboardOwner {
    char pad0[0x20];
    MouseDevice *mouse;
    ShutCom *keyboard;
    char padk[0x30 - 0x28];
    ShutCom *factory;
    i32 mouse_axes;
    i32 mouse_buttons;
    i32 mouse_cooperative;
    u8 mouse_enabled;
    i32 GetMouseCaps(i32 *axes, i32 *buttons);
    i32 SetMouseCooperative(i32 value);
    struct PC_DI_MOUSE_STATE *PollMouse();
    void Shutdown();
    i32 HasDevice();
};

struct PC_DI_MOUSE_STATE {
    i32 axes[3];
    u8 buttons[8];
};

struct Unk_00518ca0_s {
    u8 unk_00[0x40];
    u8 value; // 0x40
    void Set(u8 v);
};

struct Unklb1x0051eb10View {
    u8 pad[0x67e4];
    i32 shutdown_state;
    void *ScalarDelete(u32 flags);
};

struct MouseSmoothView {
    u8 pad0[0x6300 - 0x0];
    f32 accumulated[3];
    f32 delta[3];
    f32 smoothed[3];
};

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

struct Unk_00518e50_s {
    u8 unk_00[0x20];
    i32 value; // 0x20
    i32 Get();
};

struct Unk00519460MouseRuntime {
    u8 pad[0x6308];
    f32 motion_x;
    f32 motion_y;
    f32 motion_z;
};

struct PC_INPUT_CONFIG {
    char name[0x40];
    u32 product_id;
    char pad44[0x5e - 0x44];
    i16 key;
    char pad60[0x64 - 0x60];
    u8 axes[4][3];
    u8 axis_bindings[4][3];
    u8 buttons[16][2];
};

struct FindCfgRuntime {
    PC_INPUT_CONFIG primary[64];
    PC_INPUT_CONFIG secondary[64];
    char pad2[0x4e3c - 0x4e00];

    struct {
        u32 d;
        char p[0x17c - 4];
    } devices[14];

    PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
    PC_INPUT_CONFIG *FindConfigByName(u8 mask, const char *name);
};

struct PcBindView {
    u8 kind;
    u8 pad[3];
};

struct PcInputView {
    char pad0[0x4ea2];
    PcBindView dev[1];
};

struct InstallConfigView {
    void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
    void InstallConfigFor(u8 mask, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port, i32 fallback);
};

struct StageCfgRuntime {
    PC_INPUT_CONFIG primary[64];
    void ExportConfig(i32 port, PC_INPUT_CONFIG *out, i32 a, i32 bank, i32 key);
    void PromoteConfig(PC_INPUT_CONFIG *arr, i32 count, PC_INPUT_CONFIG *entry);

    __forceinline void Stage(i32 port, i32 bank, i32 key) {
        PC_INPUT_CONFIG config;
        ExportConfig(port, &config, 1, bank, key);
        PromoteConfig(primary, 64, &config);
    }
};

struct PC_INPUT_AVAILBIND {
    u8 kind;
    u8 pad1;
    i16 value;
};

struct PC_INPUT_RUNTIME_AVAILVIEW {
    u8 pad0[0x4e13 - 0x0];
    char blocked_keys[0x6358 - 0x4e13];
    u8 pad6358[0x635c - 0x6358];
    PC_INPUT_AVAILBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    i32 BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value);
};
struct KNOWNJOYPADMAPPINGS;

struct KNOWNJOYPADMAPPINGS {
    char name[0x5e];
    i16 version;
    u8 pad_0x60[0x9c - 0x60];
};

struct PC_INPUT_BANKBIND {
    u8 kind;
    u8 pad1;
    u16 value;
};

struct PC_INPUT_RUNTIME_BANKVIEW {
    u8 pad0[0x635c - 0x0];
    PC_INPUT_BANKBIND auxiliary_bindings[4][32];
    i32 auxiliary_ports[4];
    void ClearOtherBankConflicts(i32 bank, i32 bank_count);
};

struct SelectCfgView {
    PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
    void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
    i32 ResolveAuxiliaryConflicts(i32 bank, i32 bank_count);
    i32 SelectConfiguration(i32 port, i32 key, i32 auxiliary_index);
};

struct Unklb1x00520530View {
    u8 Fn(i32 port, i32 player_index);
};
struct ShutCom;

struct ShutComVt {
    char p0[8];
    void(__stdcall *release)(ShutCom *);
    char p1[0x20 - 0xc];
    void(__stdcall *unacquire)(ShutCom *);
};

struct ShutCom {
    ShutComVt *methods;
};

struct ShutDevice {
    i32 kind;
    ShutCom *device;
    u8 pad8[0x2c - 0x8];
    u8 capabilities_valid;
    char p2[0x17c - 0x2e];
    u8 pad17b[0x17c - 0x17b];
};

struct ShutRuntime {
    u8 pad0[0x4e2c - 0x0];
    ShutDevice devices[14];
    u8 pad62f4[0x66d0 - 0x62f4];
    i32 shutdown_state;
};

struct Unklb1x00521550Obj {
    char p0[0x4e12];
    u8 b4e12;
    char p1[0x631c - 0x4e13];
    f32 f631c;
    char p2[0x6334 - 0x6320];
    u8 b6334;
    u8 b6335;
    u8 b6336;
    u32 Fn(i32 a, u32 b);
};

struct Unklb1x00520b40Obj {
    char p0[0x4e10];
    u8 b4e10;
    char p1[0x68b0 - 0x4e11];
    i32 i68b0;
    i32 Poll();
};
struct PcDiDevice;

struct SvcCaptureView {
    char p0[0x4e04];
    u32 read_mask;
    u32 action_mask;
    char p1[0x4e10 - 0x4e0c];
    u8 keyboard_polled;
    char p2[0x671c - 0x4e11];
    char raw_sample[0x68b0 - 0x671c];
    i32 keyboard_state;
    void UpdateMouse();
    i32 SampleDevice(i32 port, void *sample);
    void CaptureBinding(i32 port);
    void ServicePendingCapture();
};

// saga-pc PC_INPUT_RUNTIME (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingBinding {
    u8 kind;
    u8 unknown_01;
    i16 value;
};

struct AssignBindingCommand {
    i8 active;
    i8 axis;
    i8 button;
    u8 unknown_03;
    u16 value;
};

struct AssignBindingDevice {
    char pad0[0x6e];
    AssignBindingBinding bindings[32];
    char pad0ee[0x17c - 0x6e - 0x80];
};

struct Fwd521f40View {
    u8 pad0[0x4e2c - 0x0];
    AssignBindingDevice devices[14];
    u8 pad62f4[0x635c - 0x62f4];
    AssignBindingBinding auxiliary_bindings[4][32];
    u8 pad655c[0x67f4 - 0x655c];
    AssignBindingCommand commands[32];
    void AssignBinding(i32 action, i32 port, i32 kind, i32 value, i32 unused, i32 auxiliary, i32 bank, u32 excluded);
};

struct TextLabelslb1x005219d0 {
    char *indexed_names[4];      // 0x00
    char *button_prefix;         // 0x10
    char *axis_negative;         // 0x14
    char *axis_positive;         // 0x18
    char *axis_format;           // 0x1c
    char *axis_names[29];        // 0x20
    char *direction_positive[3]; // 0x94
    char *direction_negative[3]; // 0xa0
    char *hat_names[3];          // 0xac
    char *hat_format;            // 0xb8
    char *unknown_name;          // 0xbc
};

struct Unk522300Entry {
    i8 kind[3];
    i8 pad3;
    i16 value[3];
};

struct Unk519200View {
    char pad0[0x4e08];
    i32 f4e08;
    char pad4e0c[0x6345 - 0x4e0c];
    u8 skip[14];
    char pad6353[0x6576 - 0x6353];
    Unk522300Entry e[14];
};

struct PadMotorView {
    char pad[0x20];
    i32 left_trigger;
    i16 right_trigger;
};

struct XVIB {
    u16 left;
    u16 right;
};

struct NuKbRecView {
    u8 active;
    char pad[0x17b];
};

struct NuKeyboardActionState {
    u8 pad0[0x4e54 - 0x0];
    NuKbRecView records[14];
    u8 pad631c[0x657c - 0x631c];
    i32 fallback_action;
};
struct RsCom;

struct RsVt {
    char p0[8];
    void(__stdcall *release)(RsCom *);
    char p1[0x10 - 0xc];
    void(__stdcall *enum_devices)(RsCom *, u32, void *, void *, u32);
    char p2[0x20 - 0x14];
    void(__stdcall *unacquire)(RsCom *);
};

struct RsCom {
    RsVt *methods;
};

struct RsDevice {
    i32 kind;
    RsCom *device;
    u8 pad8[0x29 - 0x8];
    u8 config_dirty;
    char p3[2];
    u8 capabilities_valid;
    char p2[0x17c - 0x2e];
    u8 pad17b[0x17c - 0x17b];
};

struct RsRuntime {
    u8 pad0[0x4e2c - 0x0];
    RsDevice devices[14];
};

struct RsRuntimeFn {
    void InitXInputCaps(const XICapsView *caps, XIRecordView *record);
};

struct RsOwner {
    char p0[0xc];
    i32 device_count;
    char p1[0x30 - 0x10];
    RsCom *factory;
    void RescanDevices();
};
struct DiInstance;

struct Unk0051a590View {
    void SelectConfiguration(i32 a, i32 b, i32 c);
};

struct EndFrameView {
    char p0[0x4e04];
    i32 i4e04;
    char p1[0x4e10 - 0x4e08];
    u8 b4e10;
    u8 b4e11;
    char p2[0x6574 - 0x4e12];
    u8 b6574;

    void EndFrame() {
        ((SvcCaptureView *)this)->ServicePendingCapture();
        ((PC_INPUT_RUNTIME_CAPVIEW *)this)->AdvanceCaptureRecords();
        i4e04 = 0;
        b4e10 = 0;
        b4e11 = 0;
        b6574 = 0;
    }
};

struct Unklb1x00520220View {
    void Fn(i32 a, i32 b);
};

struct Fwd5219d0View {
    i32 Fn(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g, char *h);
};

struct BindCfgView {
    u8 pad0[0x6578 - 0x0];
    i32 preferred_key;
    PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
    void InstallConfig(void *config, i32 port, i32 key, i32 auxiliary, i32 bank);
    void BindPreferredConfig(i32 mask, i32 port);
};

struct Unk51b750View {
    void FUN_0051b610(KNOWNJOYPADMAPPINGS *records, i32 count, char *directory);
    void FUN_0051b750();
};

struct InitKbView {
    void InitKeyboardProfiles();
};

struct DiInstance {
    u32 size;
    GUID instance;
    GUID product;
    u32 device_type;
    char instance_name[260];
    char product_name[260];
};

struct DiCaps {
    u32 size;
    u32 flags;
    u32 device_type;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 rest[5];
};

// IDirectInputDevice8A and IDirectInput8A, in vtable order.
struct DiDevice {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall GetCapabilities(DiCaps *caps) = 0;
    virtual i32 __stdcall EnumObjects(void *callback, void *ref, u32 flags) = 0;
    virtual i32 __stdcall GetProperty(const GUID &property, void *header) = 0;
    virtual i32 __stdcall SetProperty(const GUID &property, const void *header) = 0;
    virtual i32 __stdcall Acquire() = 0;
    virtual i32 __stdcall Unacquire() = 0;
    virtual i32 __stdcall GetDeviceState(u32 size, void *data) = 0;
    virtual i32 __stdcall GetDeviceData(u32 size, void *data, u32 *count, u32 flags) = 0;
    virtual i32 __stdcall SetDataFormat(const void *format) = 0;
    virtual i32 __stdcall SetEventNotification(void *event) = 0;
    virtual i32 __stdcall SetCooperativeLevel(void *window, u32 flags) = 0;
};

struct DiFactory {
    virtual i32 __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual u32 __stdcall AddRef() = 0;
    virtual u32 __stdcall Release() = 0;
    virtual i32 __stdcall CreateDevice(const GUID &guid, DiDevice **device, void *outer) = 0;
};

struct PadAutoCfgDevice {
    char pad0[0x4e34];
};

struct PadAutoCfg {
    char pad0[0x5e];
    i16 key;
};

struct PadAutoCfgRuntime {
    u8 pad0[0x4e2c - 0x0];

    struct Dev {
        i32 kind;
        char pad4[0x28 - 4];
        u8 action_keys_active;
        char pad29[0x17c - 0x29];
    } devices[14];

    u8 pad62f4[0x6578 - 0x62f4];
    i32 preferred_key;
    PadAutoCfg *FindConfig(u8 mask, i32 port, i32 key);
    void InstallConfig(PadAutoCfg *c, i32 pad, i32 key, i32 a, i32 b);
    void AutoConfigurePads(i32 count);
};

typedef struct nufpar_s NUFPAR;

struct CD3DCore {
    i32 DetermineNominalAspectRatio(unsigned int width, unsigned int height) const;
};

extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);

struct PCSettingsManager {
    PCSettingsManager();
    void FUN_0051d420(const char *a, bool b);
    static void xReadFileVersion(NUFPAR *parser);
    static void xReadObsolete(NUFPAR *parser);
    static void xReadScreenWidth(NUFPAR *parser);
    static void xReadScreenHeight(NUFPAR *parser);
    static void xReadWindowWidth(NUFPAR *parser);
    static void xReadWindowHeight(NUFPAR *parser);
    static void xReadWindowLeft(NUFPAR *parser);
    static void xReadWindowTop(NUFPAR *parser);
    static void xReadScreenRefreshRate(NUFPAR *parser);
    static void xReadVerticalSync(NUFPAR *parser);
    static void xReadFSAA(NUFPAR *parser);
    static void xReadWidescreen(NUFPAR *parser);
    static void xReadTextureQuality(NUFPAR *parser);
    static void xReadForceMultithreadedD3D(NUFPAR *parser);
    static void xReadIgnoreVendorPresets(NUFPAR *parser);
    static void xReadSFXVolume(NUFPAR *parser);
    static void xReadMusicVolume(NUFPAR *parser);
    static void xReadMasterVolume(NUFPAR *parser);
    static void xReadMusicEnabled(NUFPAR *parser);
    static void xReadMouseSensitivity(NUFPAR *parser);
    static void xReadInvertY(NUFPAR *parser);
    static void xReadVibration(NUFPAR *parser);
    static void xReadBloomEnabled(NUFPAR *parser);
    static void xReadDofEnabled(NUFPAR *parser);
    static void xReadDesiredShadowMethod(NUFPAR *parser);
    static void xReadShadowsEnabled(NUFPAR *parser);
    static void xReadDesiredDynamicLightQuality(NUFPAR *parser);
    static void xReadSpeedBlurEnabled(NUFPAR *parser);
    static void xReadProcessColourEnabled(NUFPAR *parser);
    static void xReadEdgeAAEnabled(NUFPAR *parser);
    static void xReadAllowVendorExtensions(NUFPAR *parser);
    static void xReadUseHires(NUFPAR *parser);
    static void xReadUseHiresPending(NUFPAR *parser);
    static void xReadForceShaderModel(NUFPAR *parser);

    i32 file_version;
    char path[1024];
    char *p404;
    u8 f408;
    u8 pad409[0x40c - 0x409];
    i32 screen_width;
    i32 screen_height;
    i32 window_width;
    i32 window_height;
    i32 window_left;
    i32 window_top;
    i32 screen_refresh_rate;
    u8 vertical_sync;
    u8 pad429[0x42c - 0x429];
    i32 fsaa;
    i32 widescreen;
    i32 texture_quality;
    bool force_multithreaded_d3_d;
    bool ignore_vendor_presets;
    u8 pad43a[0x43c - 0x43a];
    i32 sfxvolume;
    i32 music_volume;
    i32 master_volume;
    bool music_enabled;
    u8 pad449[0x44c - 0x449];
    i32 mouse_sensitivity;
    bool invert_y;
    bool vibration;
    u8 f452;
    u8 bloom_enabled;
    u8 f454;
    u8 f455;
    bool dof_enabled;
    u8 pad457;
    i32 f458;
    i32 desired_shadow_method;
    bool shadows_enabled;
    u8 pad461[0x464 - 0x461];
    i32 f464;
    i32 desired_dynamic_light_quality;
    u8 f46c;
    u8 f46d;
    bool speed_blur_enabled;
    bool f46f;
    bool process_colour_enabled;
    u8 f471;
    bool edge_aaenabled;
    u8 f473;
    bool allow_vendor_extensions;
    u8 use_hires;
    u8 use_hires_pending;
    bool f477;
    u8 f478;
    u8 pad479[0x47c - 0x479];
    i32 force_shader_model;
    i32 timeout;
    void FUN_0051d490();
    void FUN_0051c830();
    void FUN_0051ca30();
    void Validate();
};

#define SET_TEXT_INPUT_TABLES(names, labels)                                                                                               \
    g_unklb1x009cfae8 = (TextLabelslb1x005219d0 *)names;                                                                                   \
    g_unklb1x009cfb1c = (TextLabelslb1x005219d0 *)names;                                                                                   \
    g_unklb1x0094aa98 = (char **)labels;                                                                                                   \
    break

#undef SET_TEXT_INPUT_TABLES

struct PcDiDeviceCaps {
    u32 size;
    u32 flags;
    u32 device_type;
    u32 axes;
    u32 buttons;
    u32 povs;
    u32 rest[5];
};

struct PcDiProperty {
    u32 size;
    u32 header_size;
    u32 object;
    u32 how;
    u32 data;
};
struct PcDiDevice;

struct PcDiDeviceVtbl {
    u8 pad00[0xc];
    i32(__stdcall *get_capabilities)(PcDiDevice *, PcDiDeviceCaps *);
    u8 pad10[0x18 - 0x10];
    i32(__stdcall *set_property)(PcDiDevice *, const void *, const PcDiProperty *);
    i32(__stdcall *acquire)(PcDiDevice *);
    u8 pad20[0x2c - 0x20];
    i32(__stdcall *set_format)(PcDiDevice *, const void *);
    u8 pad30[0x34 - 0x30];
    i32(__stdcall *set_cooperative_level)(PcDiDevice *, void *, u32);
};

struct PcDiDevice {
    PcDiDeviceVtbl *methods;
};
struct DiInstance;
struct PcDiFactory;

typedef i32(__stdcall *PcDiEnumCallback)(const DiInstance *, void *);

struct PcDiFactory {
    virtual i32 __stdcall QueryInterface(const void *iid, void **out);
    virtual u32 __stdcall AddRef();
    virtual u32 __stdcall Release();
    virtual i32 __stdcall CreateDevice(const void *guid, PcDiDevice **device, void *outer);
    virtual i32 __stdcall EnumDevices(u32 device_class, PcDiEnumCallback callback, void *context, u32 flags);
};

struct PcKeyboardOwner {
    f32 rescan_interval;
    i32 rescan_count;
    f32 rescan_timer;
    i32 device_count;
    u8 pad10[0x20 - 0x10];
    PcDiDevice *mouse;
    void *keyboard;
    u8 pad28[0x30 - 0x28];
    PcDiFactory *factory;
    i32 mouse_axes;
    i32 mouse_buttons;
};

struct Unk005213c0Obj {
    void FUN_0051c5c0(i32 a, i32 b);
};

struct PcLoadDevice {
    i32 kind;
    u8 unknown_004[0x178];
};

struct PcLoadRuntime {
    u8 primary[0x4e34];
    PcLoadDevice devices[14];
    PC_INPUT_CONFIG *FindConfig(u8 mask, i32 port, i32 key);
    void InstallConfig(PC_INPUT_CONFIG *config, i32 port, i32 key, i32 auxiliary, i32 auxiliary_port);
    void ExportConfig(i32 port, PC_INPUT_CONFIG *config, i32 auxiliary, i32 bank, i32 key);
    void FUN_005159e0(void *arr, i32 count, PC_INPUT_CONFIG *entry);
};

struct PCSettingsView {
    char pad0[0x452];
    bool flag452;
    char pad453;
    bool flag454;
    void SetFlag(bool v);
};

struct PCSettingsView2 {
    char pad0[0x430];
    i32 v430;
    void SetV(i32 v);
};

extern i32 g_unk009207e0;
extern i32 g_unk009cc2fc;
extern i32 g_unk00ae05a8;

struct Unk_lb1x00524100_s {
    u8 unk_00[0x47b];
    u8 value; // 0x47b
    u8 Get();
};

struct Unk_0051c800_s {
    u8 unk_00[0x608];
    i32 value; // 0x608
    i32 *Get();
};

i32 *Unk_0051c800_s::Get() {
    return &value;
}

struct Unk_0051c810_s {
    u8 unk_00[0x46c];
    u8 value; // 0x46c
    u8 Get(i32 mode);
};

// from lb1 legogame/unk_0051e910.cpp
u8 Unk_0051c810_s::Get(i32 mode) {
    u8 result = 1;
    if (mode == 2) {
        result = value;
    }
    return result;
}

struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;
extern i32 g_unk009cc2d8;
extern i32 g_unk009cc2dc;
extern i32 g_unk009cc2e0;

// from lb1 batman/pcsettings_unk.cpp
void PCSettingsManager::FUN_0051c830() {
    char buf[0x100];
    HKEY key;
    DWORD size;
    i32 value;
    screen_width = (u32)g_unk009cc2d8 > 1024 ? 1024 : g_unk009cc2d8;
    screen_height = (u32)g_unk009cc2d8 > 1024 ? 768 : g_unk009cc2dc;
    window_width = 1024;
    window_height = 768;
    window_left = 0;
    window_top = 0;
    screen_refresh_rate = g_unk009cc2e0;
    vertical_sync = 0;
    fsaa = 0;
    widescreen = ((CD3DCore *)&g_d3dCoreGrab)->DetermineNominalAspectRatio(g_unk009cc2d8, g_unk009cc2dc);
    sfxvolume = 10;
    master_volume = 10;
    mouse_sensitivity = 10;
    texture_quality = 1;
    force_multithreaded_d3_d = 0;
    ignore_vendor_presets = 0;
    music_volume = 8;
    music_enabled = 1;
    invert_y = 0;
    vibration = 0;
    bloom_enabled = 1;
    dof_enabled = 1;
    f458 = 2;
    desired_shadow_method = 2;
    shadows_enabled = 1;
    f464 = 2;
    desired_dynamic_light_quality = 2;
    speed_blur_enabled = 1;
    process_colour_enabled = 1;
    edge_aaenabled = 0;
    allow_vendor_extensions = 1;
    use_hires = 1;
    use_hires_pending = 1;
    if (p404 != 0 && f478 != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
            size = 4;
            if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value, &size) == 0) {
                use_hires = value == 1;
                use_hires_pending = value == 1;
            }
            RegCloseKey(key);
        }
    }
    force_shader_model = 0;
}

static i32 g_unk00920308 = 2;

void PCSettingsManager::FUN_0051ca30() {
    char buf[0x100];
    HKEY key;
    i32 value;
    FILE *fp;
    if (f408 != 0) {
        return;
    }
    fp = fopen(path, "w");
    if (fp == 0) {
        return;
    }
    fprintf(fp, "FileVersion                 %d\n", g_unk00920308);
    fprintf(fp, "ScreenWidth                 %d\n", screen_width);
    fprintf(fp, "ScreenHeight                %d\n", screen_height);
    fprintf(fp, "WindowWidth                 %d\n", window_width);
    fprintf(fp, "WindowHeight                %d\n", window_height);
    fprintf(fp, "WindowLeft                  %d\n", window_left);
    fprintf(fp, "WindowTop                   %d\n", window_top);
    fprintf(fp, "ScreenRefreshRate           %d\n", screen_refresh_rate);
    fprintf(fp, "VerticalSync                %d\n", vertical_sync);
    fprintf(fp, "FSAA                        %d\n", fsaa);
    fprintf(fp, "Widescreen                  %d\n", widescreen);
    fprintf(fp, "TextureQuality              %d\n", texture_quality);
    fprintf(fp, "ForceMultithreadedD3D       %d\n", force_multithreaded_d3_d);
    fprintf(fp, "IgnoreVendorPresets         %d\n", ignore_vendor_presets);
    fprintf(fp, "SFXVolume                   %d\n", sfxvolume);
    fprintf(fp, "MusicVolume                 %d\n", music_volume);
    fprintf(fp, "MasterVolume                %d\n", master_volume);
    fprintf(fp, "MusicEnabled                %d\n", music_enabled != 0);
    fprintf(fp, "MouseSensitivity            %d\n", mouse_sensitivity);
    fprintf(fp, "InvertY                     %d\n", invert_y);
    fprintf(fp, "Vibration                   %d\n", vibration);
    fprintf(fp, "BloomEnabled                %d\n", bloom_enabled != 0);
    fprintf(fp, "DofEnabled                  %d\n", dof_enabled != 0);
    fprintf(fp, "DesiredShadowMethod         %d\n", desired_shadow_method);
    fprintf(fp, "ShadowsEnabled              %d\n", shadows_enabled != 0);
    fprintf(fp, "DesiredDynamicLightQuality  %d\n", desired_dynamic_light_quality);
    fprintf(fp, "SpeedBlurEnabled            %d\n", speed_blur_enabled != 0);
    fprintf(fp, "ProcessColourEnabled        %d\n", process_colour_enabled != 0);
    fprintf(fp, "EdgeAAEnabled               %d\n", edge_aaenabled != 0);
    fprintf(fp, "AllowVendorExtensions       %d\n", allow_vendor_extensions != 0);
    fprintf(fp, "UseHires                    %d\n", use_hires != 0);
    fprintf(fp, "UseHiresPending             %d\n", use_hires_pending != 0);
    fprintf(fp, "ForceShaderModel            %d\n", force_shader_model);
    if (p404 != 0 && f478 != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 2, &key) == 0) {
            value = use_hires_pending != 0;
            RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
            RegCloseKey(key);
        }
    }
    fclose(fp);
}

struct Unk_lb1x00524120_s {
    u8 unk_00[0x470];
    u8 value; // 0x470
    u8 Get(i32 mode);
};

void PCSettingsView2::SetV(i32 v) {
    v430 = v;
    i32 t = g_unk009207e0;
    if (t == 3) {
        t = g_unk009cc2fc;
    }
    g_unk00ae05a8 = t;
}

void PCSettingsView::SetFlag(bool v) {
    flag452 = v;
    if (!v) {
        flag454 = v;
    }
}

extern "C" PCSettingsManager PcWindowOptions;
i32 NuFParGetIntRDP(NUFPAR *parser);

// from lb1 batman/unk_0051e910.cpp
void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
    PcWindowOptions.file_version = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
    PcWindowOptions.screen_width = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
    PcWindowOptions.screen_height = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
    PcWindowOptions.window_width = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
    PcWindowOptions.window_height = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
    PcWindowOptions.window_left = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
    PcWindowOptions.window_top = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
    PcWindowOptions.screen_refresh_rate = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
    PcWindowOptions.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
    PcWindowOptions.fsaa = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
    PcWindowOptions.widescreen = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
    PcWindowOptions.texture_quality = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
    PcWindowOptions.force_multithreaded_d3_d = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
    PcWindowOptions.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
    PcWindowOptions.sfxvolume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
    PcWindowOptions.music_volume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
    PcWindowOptions.master_volume = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
    PcWindowOptions.music_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
    PcWindowOptions.mouse_sensitivity = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
    PcWindowOptions.invert_y = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadVibration(NUFPAR *parser) {
    PcWindowOptions.vibration = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
    PcWindowOptions.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
    PcWindowOptions.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
    PcWindowOptions.desired_shadow_method = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
    PcWindowOptions.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
    PcWindowOptions.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
    PcWindowOptions.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
    PcWindowOptions.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
    PcWindowOptions.edge_aaenabled = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
    PcWindowOptions.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
    PcWindowOptions.use_hires = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
    PcWindowOptions.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
    PcWindowOptions.force_shader_model = NuFParGetIntRDP(parser);
}

// Keywords the game does not use any more.
void PCSettingsManager::xReadObsolete(NUFPAR *parser) {
    NuFParGetIntRDP(parser);
}

extern u8 g_unk00920825;

extern i32 g_unk009cc2d8;
extern i32 g_unk009cc2dc;
extern i32 g_unk009cc2e0;

void PC_WINDOW_OPTIONS::Validate() {
    if (device_width <= 0) {
        device_width = g_unk009cc2d8;
    }
    if (device_height <= 0) {
        device_height = g_unk009cc2dc;
    }
    if (client_width <= 0) {
        client_width = device_width;
    }
    if (client_height <= 0) {
        client_height = device_height;
    }
    if (refresh_rate < 0) {
        refresh_rate = g_unk009cc2e0;
    }
    if (multisample < 0 || multisample >= 5) {
        multisample = 0;
    }
    if (aspect_mode < 0 || aspect_mode > 3) {
        aspect_mode = 3;
    }
    if (texturequality < 0 || texturequality >= 2) {
        texturequality = 1;
    }
    if (sfxvolume < 0 || sfxvolume > 10) {
        sfxvolume = 10;
    }
    if (musicvolume < 0 || musicvolume > 10) {
        musicvolume = 10;
    }
    if (mastervolume < 0 || mastervolume > 10) {
        mastervolume = 10;
    }
    if (shadowmethod < 0 || shadowmethod >= 3) {
        shadowmethod = 2;
    }
    if (desiredshadowmethod < 0 || desiredshadowmethod >= 3) {
        desiredshadowmethod = 2;
    }
    if (dynamiclightquality < 0 || dynamiclightquality >= 3) {
        dynamiclightquality = 2;
    }
    if (desireddynamiclightquality < 0 || desireddynamiclightquality >= 3) {
        desireddynamiclightquality = 2;
    }
    if (forceshadermodel < 0 || forceshadermodel > 3) {
        forceshadermodel = 0;
    }
}

// from lb1 batman/pcsettings_unk.cpp
void FUN_lb1x00524cc0(void) {
    PcWindowOptions.FUN_0051ca30();
}

struct PcCfgLoadView {
    char pad0[4];
    char path[0x400];
    const char *p404;
    u8 f408;
    char pad409[3];
    i32 f40c;
    i32 f410;
    i32 f414;
    i32 f418;
    i32 f41c;
    i32 f420;
    i32 f424;
    u8 f428;
    char pad429[3];
    i32 f42c;
    i32 f430;
    i32 f434;
    u8 f438;
    u8 f439;
    char pad43a[2];
    i32 f43c;
    i32 f440;
    i32 f444;
    i32 f448;
    u8 f44c;
    char pad44d[3];
    i32 f450;
    u8 f454;
    u8 f455;
    char pad456;
    u8 f457;
    char pad458[2];
    u8 f45a;
    char pad45b;
    i32 f45c;
    i32 f460;
    u8 f464;
    char pad465[3];
    i32 f468;
    i32 f46c;
    char pad470[2];
    u8 f472;
    char pad473;
    u8 f474;
    char pad475;
    u8 f476;
    char pad477;
    u8 f478;
    char pad479;
    u8 f47a;
    u8 f47b;
    u8 f47c;
    char pad47d;
    u8 f47e;
    char pad47f;
    i32 f480;
    void FUN_0051c830();
    void FUN_0051ca30();
    void FUN_lb1x00524b70();
    void FUN_lb1x00524df0();
};

bool IsUnk00920825Set(void) {
    return g_unk00920825 != 0;
}

// from lb1 batman/pcsettings_unk.cpp
PCSettingsManager::PCSettingsManager() {
    file_version = -1;
    f452 = 1;
    f408 = 0;
    f454 = 1;
    f455 = 1;
    f46c = 1;
    f46d = 1;
    f46f = 1;
    f471 = 0;
    f473 = 0;
    f477 = 1;
    timeout = 90;
    FUN_0051c830();
}

PCSettingsManager PcWindowOptions;

void PcCreateUserFolder(char *path);

// from lb1 batman/pcsettings_unk.cpp
void PCSettingsManager::FUN_0051d420(const char *a, bool b) {
    PcCreateUserFolder(path);
    strcat(path, "pcconfig.txt");
    p404 = (char *)a;
    f478 = b;
    FUN_0051c830();
}

NUFPAR *NuFParCreate(char *filename);
extern "C" void NuFileGetAppDirectory(char *dest);
i32 NuFParPushCom(NUFPAR *parser, void *commands);

struct nufpcomjmp_s {
    char *name;                 // 0x00
    void (*fn)(NUFPAR *parser); // 0x04
};
typedef struct nufpcomjmp_s NUFPCOMJMP;
NUFPCOMJMP g_pcConfigKeywords[37] = {
    {"FileVersion", PCSettingsManager::xReadFileVersion},
    {"ScreenWidth", PCSettingsManager::xReadScreenWidth},
    {"ScreenHeight", PCSettingsManager::xReadScreenHeight},
    {"WindowWidth", PCSettingsManager::xReadWindowWidth},
    {"WindowHeight", PCSettingsManager::xReadWindowHeight},
    {"WindowLeft", PCSettingsManager::xReadWindowLeft},
    {"WindowTop", PCSettingsManager::xReadWindowTop},
    {"ScreenRefreshRate", PCSettingsManager::xReadScreenRefreshRate},
    {"VerticalSync", PCSettingsManager::xReadVerticalSync},
    {"FSAA", PCSettingsManager::xReadFSAA},
    {"Widescreen", PCSettingsManager::xReadWidescreen},
    {"TextureQuality", PCSettingsManager::xReadTextureQuality},
    {"ForceMultithreadedD3D", PCSettingsManager::xReadForceMultithreadedD3D},
    {"IgnoreVendorPresets", PCSettingsManager::xReadIgnoreVendorPresets},
    {"SFXVolume", PCSettingsManager::xReadSFXVolume},
    {"MusicVolume", PCSettingsManager::xReadMusicVolume},
    {"MasterVolume", PCSettingsManager::xReadMasterVolume},
    {"MusicEnabled", PCSettingsManager::xReadMusicEnabled},
    {"MouseSensitivity", PCSettingsManager::xReadMouseSensitivity},
    {"InvertY", PCSettingsManager::xReadInvertY},
    {"Vibration", PCSettingsManager::xReadVibration},
    {"BloomEnabled", PCSettingsManager::xReadBloomEnabled},
    {"DofEnabled", PCSettingsManager::xReadDofEnabled},
    {"DesiredShadowMethod", PCSettingsManager::xReadDesiredShadowMethod},
    {"ShadowsEnabled", PCSettingsManager::xReadShadowsEnabled},
    {"DesiredDynamicLightQuality", PCSettingsManager::xReadDesiredDynamicLightQuality},
    {"SpeedBlurEnabled", PCSettingsManager::xReadSpeedBlurEnabled},
    {"ProcessColourEnabled", PCSettingsManager::xReadProcessColourEnabled},
    {"EdgeAAEnabled", PCSettingsManager::xReadEdgeAAEnabled},
    {"AllowVendorExtensions", PCSettingsManager::xReadAllowVendorExtensions},
    {"UseHires", PCSettingsManager::xReadUseHires},
    {"UseHiresPending", PCSettingsManager::xReadUseHiresPending},
    {"ForceShaderModel", PCSettingsManager::xReadForceShaderModel},
    {"BloomMethod", PCSettingsManager::xReadObsolete},
    {"ShadowMethod", PCSettingsManager::xReadObsolete},
    {"SpeedBlurSupported", PCSettingsManager::xReadObsolete},
    {0},
};
i32 NuFParGetLine(NUFPAR *parser);
struct nufpcomjump_s;

struct nufpar_s {
    char *file_buf;             // 0x00
    int file_handle;            // 0x04
    char file_name[0x100];      // 0x08
    char line_buf_store[0x402]; // 0x108
    char word_buf_store[0x402]; // 0x50a
    char *line_buf;             // 0x90c
    char *word_buf;             // 0x910
    int line_buf_size;          // 0x914
    int word_buf_size;          // 0x918
    int line_num;               // 0x91c
    int line_pos;               // 0x920
    int char_pos;               // 0x924
    int buf_start;              // 0x928
    int buf_end;                // 0x92c

    union {
        void *jump[8];
        struct nufpcomjump_s *jump_ctx[8];
    }; // 0x930

    union {
        void *jump2[8];
        struct nufpcomjump_s *jump_ctx2[8];
    }; // 0x950

    int command_pos; // 0x970
    int size;        // 0x974
    char is_utf16;   // 0x978
    char is_utf8;    // 0x979
    u8 pad97a[0x97c - 0x97a];
    void *separator_list;   // 0x97c
    void *separator_tokens; // 0x980
};

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" void NuStrCat(char *str, const char *ext);

// from lb1 batman/pcsettings_unk.cpp
void PCSettingsManager::FUN_0051d490() {
    char buf[0x104];
    HKEY key;
    DWORD size;
    u32 value;
    NUFPAR *fp;
    if (f408 != 0) {
        return;
    }
    fp = NuFParCreate(path);
    if (fp == 0) {
        NuFileGetAppDirectory(buf);
        strcat(buf, "pcconfig.txt");
        fp = NuFParCreate(buf);
        if (fp == 0) {
            FUN_0051c830();
            FUN_0051ca30();
            return;
        }
    }
    NuFParPushCom(fp, g_pcConfigKeywords);
    NuFParGetLine(fp);
    while (*fp->line_buf != 0) {
        NuFParGetWord(fp);
        NuFParInterpretWord(fp);
        NuFParGetLine(fp);
    }
    NuFParDestroy(fp);
    if (use_hires_pending != use_hires) {
        use_hires = use_hires_pending;
    }
    if (p404 != 0 && f478 != 0) {
        NuStrCpy(buf, "SOFTWARE\\");
        NuStrCat(buf, p404);
        if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
            size = 4;
            if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value, &size) == 0) {
                use_hires = value == 1;
                use_hires_pending = value == 1;
            }
            RegCloseKey(key);
        }
    }
    Validate();
}

// from lb1 batman/pcsettings_unk.cpp
static void FUN_0051d660(f32 *out, f32 x, f32 y, f32 z, f32 w) {
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

// Keeps the static copy above, whose real caller is not known.
void Unk_InlineUser_0051d660(f32 *out, f32 a) {
    FUN_0051d660(out, a, a, a, a);
}

// from lb1 legogame/unk_0051e910.cpp
void Unk_0051d680(void) {
}

struct Unk_0051d6b0_s {
    u8 unk_00[0x439];
    u8 value; // 0x439
    u8 Get();
};

struct Unk_0051d6c0_s {
    u8 unk_00[0x408];
    u8 value; // 0x408
    void Set(u8 v);
};

struct Unk_0051d6d0_s {
    u8 unk_00[0x453];
    u8 value; // 0x453
    void Set(u8 v);
};

#include <string.h>

struct PcCfgView {
    i32 f0;
    char path[0x400];
    void *p404;
    u8 f408;
    char pad409[0x43c - 0x409];
    i32 f43c;
    char pad440[0x456 - 0x440];
    u8 f456;
    char pad457;
    u8 f458;
    u8 f459;
    char pad45a[0x470 - 0x45a];
    u8 f470;
    u8 f471;
    char pad472;
    u8 f473;
    char pad474;
    u8 f475;
    char pad476;
    u8 f477;
    char pad478;
    u8 f479;
    char pad47a[0x47d - 0x47a];
    u8 f47d;
    u8 f47e;
    char pad47f[0x484 - 0x47f];
    i32 f484;
    u8 f488;
    char pad489[0x48c - 0x489];
    i32 f48c;
    u8 f490;
    PcCfgView();
    void FUN_0051c830();
    void FUN_lb1x00524d80(void *a, bool b, u8 c);
};

struct PcCfgDefaultsView {
    char pad0[0x404];
    const char *p404;
    char pad408[0x40c - 0x408];
    i32 f40c;
    i32 f410;
    i32 f414;
    i32 f418;
    i32 f41c;
    i32 f420;
    i32 f424;
    u8 f428;
    char pad429[3];
    i32 f42c;
    i32 f430;
    i32 f434;
    u8 f438;
    u8 f439;
    char pad43a[2];
    i32 f43c;
    i32 f440;
    i32 f444;
    i32 f448;
    u8 f44c;
    char pad44d[3];
    i32 f450;
    u8 f454;
    u8 f455;
    char pad456;
    u8 f457;
    char pad458[2];
    u8 f45a;
    char pad45b;
    i32 f45c;
    i32 f460;
    u8 f464;
    char pad465[3];
    i32 f468;
    i32 f46c;
    char pad470[2];
    u8 f472;
    char pad473;
    u8 f474;
    char pad475;
    u8 f476;
    char pad477;
    u8 f478;
    char pad479;
    u8 f47a;
    u8 f47b;
    u8 f47c;
    char pad47d;
    u8 f47e;
    char pad47f;
    i32 f480;
    void FUN_0051c830();
};
