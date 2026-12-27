// gameapi/edtoolsall.cpp: from saga-pc's file of that name (tools/mapping/port.py).
#include "gameapi/edtools/edfile.h"
#include "nu2api/nufile/nufilepak.h"
#include "nu2api/nucore/nupad.h"
#include <string.h>
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {}

typedef struct EDUI_EXPANDER {                                        // size 0x6c
    eduiitem_s base;                                                  // 0x00
    i32 (*interact)(edui_interact_s *interact);                       // 0x48
    eduiitem_s *first_child;                                          // 0x4c
    eduiitem_s *last_child;                                           // 0x50
    u32 open : 1;                                                     // 0x54:0
    u32 hover : 1;                                                    // 0x54:1
    u32 unknown_flags : 30;                                           // 0x54:2
    f32 button_size;                                                  // 0x58
    f32 button_x;                                                     // 0x5c
    f32 button_y;                                                     // 0x60
    i32 depth;                                                        // 0x64
    void (*changed)(eduimenu_s *menu, eduiitem_s *item, u32 buttons); // 0x68
} EDUI_EXPANDER;

extern "C" {}

/* A filter item: typing into its value hides every menu item whose text
 * does not contain it; hidden items wait on the filter's own child list. */
typedef struct edui_filter_s { // size 0x8c
    edui_prop_s prop;          // 0x00
    eduiitem_s *first_child;   // 0x80
    i32 reserved_84;           // 0x84
    u32 sorted;                // 0x88
} edui_filter_s;

extern "C" {}

typedef struct FS_PACKED_ENTRY_HEADER { // size 0x7
    u8 kind;                            // 0x0
    u8 encoded_second;                  // 0x1
    u8 encoded_minute;                  // 0x2
    u8 encoded_hour;                    // 0x3
    u8 encoded_day;                     // 0x4
    u8 encoded_month;                   // 0x5
    u8 encoded_year;                    // 0x6
} FS_PACKED_ENTRY_HEADER;

/* An editor item hosting the file selector; the layout copies the colour
 * picker's, whose cursor and colour defaults the create call still sets. */
typedef struct EDUI_FILE_SELECT {                                     // size 0x64
    eduiitem_s base;                                                  // 0x00
    i32 (*interact)(edui_interact_s *interact);                       // 0x48
    f32 cursor_x;                                                     // 0x4c
    f32 cursor_y;                                                     // 0x50
    f32 hue;                                                          // 0x54
    f32 saturation;                                                   // 0x58
    f32 value;                                                        // 0x5c
    void (*changed)(eduimenu_s *menu, eduiitem_s *item, u32 buttons); // 0x60
} EDUI_FILE_SELECT;

struct edui_text_selector_s { // size 0x70
    edui_slider_s slider;     // 0x00
    char **options;           // 0x6c
};

struct edui_separator_s {               // size 0x4c
    eduiitem_s base;                    // 0x00
    i32 (*interact)(edui_interact_s *); // 0x48
};

typedef union edui_gradient_colour_u { // size 0x4
    u32 word;
    u8 channel[4];
} EDUI_GRADIENT_COLOUR;

typedef struct edui_colour_pick_flags_s { // size 0x74
    eduiitem_s base;                      // 0x00
    i32 (*interact)(edui_interact_s *);   // 0x48
    f32 cursor_x;                         // 0x4c
    f32 cursor_y;                         // 0x50
    f32 hue;                              // 0x54
    f32 saturation;                       // 0x58
    f32 value;                            // 0x5c
    f32 red;                              // 0x60
    f32 green;                            // 0x64
    f32 blue;                             // 0x68

    union { // size 0x4
        u32 flags;

        struct {                         // size 0x4
            i32 dragging_colour : 1;     // 0x6c:0
            i32 dragging_saturation : 1; // 0x6c:1
            i32 confirm : 1;             // 0x6c:2
            u32 unknown_flags : 29;      // 0x6c:3
        };
    }; // 0x6c

    void (*changed)(eduimenu_s *, eduiitem_s *, u32); // 0x70
} EDUI_COLOUR_PICK_FLAGS;

extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {
    // FUNCTION: LEGOINDY 0x00592860
    void EdFileSwapEndianess16(void *value) {
        u8 *bytes = (u8 *)value;
        u8 temp = bytes[0];
        bytes[0] = bytes[1];
        bytes[1] = temp;
    }

    // FUNCTION: LEGOINDY 0x00592870
    void EdFileSwapEndianess32(void *value) {
        u8 *bytes = (u8 *)value;
        u8 temp = bytes[0];
        bytes[0] = bytes[3];
        bytes[3] = temp;
        temp = bytes[1];
        bytes[1] = bytes[2];
        bytes[2] = temp;
    }

    // FUNCTION: LEGOINDY 0x00592890
    void EdFileSetReadWrongEndianess(i32 value) {
    }

    // GLOBAL: LEGOINDY 0x00a9020c
    static i32 edfile_media = 0;

    // FUNCTION: LEGOINDY 0x005928a0
    void EdFileSetMedia(i32 media) {
        edfile_media = media;
    }

    // GLOBAL: LEGOINDY 0x00a90210
    static void *edfile_pakfile = 0;

    // FUNCTION: LEGOINDY 0x005928b0
    void EdFileSetPakFile(void *pak) {
        edfile_pakfile = pak;
    }

    // GLOBAL: LEGOINDY 0x00a8f208
    char edfile_buffer[0x1000] = {0};
    // GLOBAL: LEGOINDY 0x00a8f1f8
    i32 edfile_buffer_pointer = 0;
    // GLOBAL: LEGOINDY 0x00a8f200
    i32 edfile_lock[2] = {0};

    // FUNCTION: LEGOINDY 0x005928c0
    void EdFileResetBuffers(void) {
        memset(edfile_buffer, 0, sizeof(edfile_buffer));
        edfile_buffer_pointer = 0;
        edfile_lock[1] = 0;
        edfile_lock[0] = 0;
    }

    // GLOBAL: LEGOINDY 0x00932bd0
    i32 edfile_handle = -1;

    // FUNCTION: LEGOINDY 0x00592900
    void EdFileFillBuffer(void) {
        if (edfile_handle != -1) {
            memset(edfile_buffer, 0, sizeof(edfile_buffer));
            switch (edfile_media) {
                case 0:
                    return;
                case 1:
                    NuFileRead(edfile_handle, edfile_buffer, sizeof(edfile_buffer));
                    edfile_buffer_pointer = 0;
                    break;
            }
        }
    }

    // GLOBAL: LEGOINDY 0x00a90214
    i32 edfile_write_flag = 0;

    // FUNCTION: LEGOINDY 0x00592950
    i32 EdFileOpen(char *filepath, i32 mode) {
        i32 item_handle;
        void *item;
        i32 item_size;

        if (edfile_handle != -1) {
            return 0;
        }
        EdFileResetBuffers();
        edfile_handle = -1;
        edfile_write_flag = 0;
        switch (edfile_media) {
            case 0:
                return 0;
            case 1:
                switch (mode) {
                    case 0:
                        if (edfile_pakfile != NULL) {
                            item_handle = NuFilePakGetItem(edfile_pakfile, filepath);
                            if (item_handle != 0) {
                                NuFilePakGetItemInfo(edfile_pakfile, item_handle, &item, &item_size);
                                edfile_handle = NuMemFileOpen(item, item_size, 0);
                                if (edfile_handle > 0) {
                                    EdFileFillBuffer();
                                    return 1;
                                }
                                edfile_handle = -1;
                            }
                        }
                        edfile_handle = NuFileOpen(filepath, 0);
                        if (edfile_handle > 0) {
                            EdFileFillBuffer();
                            return 1;
                        }
                        edfile_handle = -1;
                        return 0;
                    case 1:
                        edfile_write_flag = 1;
                        edfile_handle = NuFileOpen(filepath, 1);
                        if (edfile_handle > 0) {
                            return 1;
                        }
                        edfile_handle = -1;
                        break;
                }
                break;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00592a80
    void EdFileFlushBuffer(void) {
        if (edfile_handle != -1 && edfile_buffer_pointer != 0) {
            switch (edfile_media) {
                case 0:
                    return;
                case 1:
                    NuFileWrite(edfile_handle, edfile_buffer, edfile_buffer_pointer);
                    edfile_buffer_pointer = 0;
                    break;
            }
        }
    }

    // FUNCTION: LEGOINDY 0x00592ac0
    i32 EdFileClose(void) {
        edfile_pakfile = NULL;
        if (edfile_handle == -1) {
            return 0;
        }
        if (edfile_write_flag != 0) {
            EdFileFlushBuffer();
        }
        switch (edfile_media) {
            case 0:
                return 0;
            case 1:
                NuFileClose(edfile_handle);
                edfile_handle = -1;
                edfile_media = 0;
                return 1;
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00592b20
    void EdFileWrite(void *data, i32 len) {
        i32 to_write;

        while (len > 0) {
            to_write = MIN(len, 0x1000 - edfile_buffer_pointer);

            memcpy(edfile_buffer + edfile_buffer_pointer, data, to_write);

            edfile_buffer_pointer += to_write;
            len -= to_write;
            data = (u8 *)data + to_write;

            if (edfile_buffer_pointer == 0x1000) {
                EdFileFlushBuffer();
            }
        }
    }

    // GLOBAL: LEGOINDY 0x00a90218
    i32 edfile_readwrongendianess = 0;

    // FUNCTION: LEGOINDY 0x00592bb0
    void EdFileWriteFloat(f32 value) {
        f32 data = value;
        if (edfile_readwrongendianess) {
            EdFileSwapEndianess32(&data);
        }
        EdFileWrite(&data, 4);
    }

    // FUNCTION: LEGOINDY 0x00592c00
    void EdFileWriteInt(i32 value) {
        i32 data = value;
        if (edfile_readwrongendianess) {
            EdFileSwapEndianess32(&data);
        }
        EdFileWrite(&data, 4);
    }

    // FUNCTION: LEGOINDY 0x00592c40
    void EdFileWriteUnsignedInt(u32 value) {
        u32 data = value;
        if (edfile_readwrongendianess) {
            EdFileSwapEndianess32(&data);
        }
        EdFileWrite(&data, 4);
    }

    // FUNCTION: LEGOINDY 0x00592c80
    void EdFileWriteShort(i16 value) {
        i16 data = value;
        if (edfile_readwrongendianess) {
            EdFileSwapEndianess16(&data);
        }
        EdFileWrite(&data, 2);
    }

    // FUNCTION: LEGOINDY 0x00592cb0
    void EdFileWriteUnsignedShort(u16 value) {
        u16 data = value;
        if (edfile_readwrongendianess) {
            EdFileSwapEndianess16(&data);
        }
        EdFileWrite(&data, 2);
    }

    // FUNCTION: LEGOINDY 0x00592ce0
    void EdFileWriteChar(char value) {
        EdFileWrite(&value, 1);
    }

    // FUNCTION: LEGOINDY 0x00592cf0
    void EdFileWriteUnsignedChar(u8 value) {
        EdFileWrite(&value, 1);
    }

    // FUNCTION: LEGOINDY 0x00592d00
    void EdFileWriteNuVec(NUVEC *value) {
        EdFileWriteFloat(value->x);
        EdFileWriteFloat(value->y);
        EdFileWriteFloat(value->z);
    }

    // FUNCTION: LEGOINDY 0x00592f00
    f32 EdFileReadFloat(void) {
        union {
            f32 value;

            struct {
                u8 first;
                u8 second;
                u8 third;
                u8 fourth;
            } bytes;
        } data;

        u8 temporary;
        EdFileRead(&data.value, sizeof(data.value));
        if (edfile_readwrongendianess != 0) {
            temporary = data.bytes.first;
            data.bytes.first = data.bytes.fourth;
            data.bytes.fourth = temporary;
            temporary = data.bytes.second;
            data.bytes.second = data.bytes.third;
            data.bytes.third = temporary;
        }
        return data.value;
    }

    // FUNCTION: LEGOINDY 0x00592f40
    i32 EdFileReadInt(void) {
        union {
            i32 value;

            struct {
                u8 first;
                u8 second;
                u8 third;
                u8 fourth;
            } bytes;
        } data;

        u8 temporary;
        EdFileRead(&data.value, sizeof(data.value));
        if (edfile_readwrongendianess != 0) {
            temporary = data.bytes.first;
            data.bytes.first = data.bytes.fourth;
            data.bytes.fourth = temporary;
            temporary = data.bytes.second;
            data.bytes.second = data.bytes.third;
            data.bytes.third = temporary;
        }
        return data.value;
    }

    // FUNCTION: LEGOINDY 0x00592f80
    u32 EdFileReadUnsignedInt(void) {
        union {
            u32 value;

            struct {
                u8 first;
                u8 second;
                u8 third;
                u8 fourth;
            } bytes;
        } data;

        u8 temporary;
        EdFileRead(&data.value, sizeof(data.value));
        if (edfile_readwrongendianess != 0) {
            temporary = data.bytes.first;
            data.bytes.first = data.bytes.fourth;
            data.bytes.fourth = temporary;
            temporary = data.bytes.second;
            data.bytes.second = data.bytes.third;
            data.bytes.third = temporary;
        }
        return data.value;
    }

    // FUNCTION: LEGOINDY 0x00592fc0
    i16 EdFileReadShort(void) {
        union {
            i16 value;

            struct {
                u8 first;
                u8 second;
            } bytes;
        } data;

        u8 temporary;
        EdFileRead(&data.value, sizeof(data.value));
        if (edfile_readwrongendianess != 0) {
            temporary = data.bytes.first;
            data.bytes.first = data.bytes.second;
            data.bytes.second = temporary;
        }
        return data.value;
    }

    // FUNCTION: LEGOINDY 0x00592ff0
    u16 EdFileReadUnsignedShort(void) {
        union {
            u16 value;

            struct {
                u8 first;
                u8 second;
            } bytes;
        } data;

        u8 temporary;
        EdFileRead(&data.value, sizeof(data.value));
        if (edfile_readwrongendianess != 0) {
            temporary = data.bytes.first;
            data.bytes.first = data.bytes.second;
            data.bytes.second = temporary;
        }
        return data.value;
    }

    // FUNCTION: LEGOINDY 0x00593020
    char EdFileReadChar(void) {
        char character;
        EdFileRead(&character, sizeof(character));
        return character;
    }

    // FUNCTION: LEGOINDY 0x00593040
    u8 EdFileReadUnsignedChar(void) {
        u8 character;
        EdFileRead(&character, sizeof(character));
        return character;
    }

    // FUNCTION: LEGOINDY 0x00593060
    void EdFileReadNuVec(NUVEC *out) {
        out->x = EdFileReadFloat();
        out->y = EdFileReadFloat();
        out->z = EdFileReadFloat();
    }

    // FUNCTION: LEGOINDY 0x00593130
    i32 EdFileWriteMemCard(char *filename, i32 size, void *data) {
        EdFileSetMedia(2);
        if (EdFileOpen(filename, 1)) {
            EdFileWrite(data, size);
            return EdFileClose();
        }
        return 0;
    }

    // FUNCTION: LEGOINDY 0x00593180
    i32 EdFileReadMemCard(char *filename, i32 size, void *data) {
        EdFileSetMedia(2);
        if (!EdFileOpen(filename, 0)) {
            return 0;
        }
        EdFileRead(data, size);
        return EdFileClose();
    }

    // FUNCTION: LEGOINDY 0x005931c0
    i32 EdFileBackup(char *source, char *destination) {
        i64 remaining = NuFileSize(source);
        if (remaining <= 0) {
            return 0;
        }
        {
            NUFILE output = NuFileOpen(destination, NUFILE_WRITE);
            NUFILE input = NuFileOpen(source, NUFILE_READ);
            if (input > 0 && output > 0) {
                while (remaining > 0) {
                    NuFileRead(input, edfile_buffer, MIN((i32)remaining, 0x1000));
                    NuFileWrite(output, edfile_buffer, MIN((i32)remaining, 0x1000));
                    remaining -= 0x1000;
                }
                NuFileClose(input);
                NuFileClose(output);
                return 1;
            }
            if (input > 0) {
                NuFileClose(input);
            }
            if (output > 0) {
                NuFileClose(output);
            }
        }
        return 0;
    }
}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}
extern "C" {}

// FUNCTION: LEGOINDY 0x00592dd0
extern "C" void EdFileRead(void *buf, i32 len) {
    i32 to_read;

    while (len > 0) {
        to_read = 0x1000 - edfile_buffer_pointer;
        if (len < to_read) {
            to_read = len;
        }
        if (to_read <= 0) {
            return;
        }
        memcpy(buf, edfile_buffer + edfile_buffer_pointer, to_read);
        edfile_buffer_pointer += to_read;
        len -= to_read;
        buf = (char *)buf + to_read;
        if (edfile_buffer_pointer == 0x1000) {
            EdFileFillBuffer();
        }
    }
}

// FUNCTION: LEGOINDY 0x00592e80
extern "C" void EdFileMovePointer(i32 len) {
    i32 to_move;

    while (len > 0) {
        to_move = 0x1000 - edfile_buffer_pointer;
        if (len < to_move) {
            to_move = len;
        }
        edfile_buffer_pointer += to_move;
        len -= to_move;
        if (edfile_buffer_pointer == 0x1000) {
            EdFileFillBuffer();
        }
    }
}
