// nu2api/nufile/unk_006b6890.cpp: ported from lb1 (tools/mapping/port.py).

#include "lb1/nu2api/nucore/nufile.h"
#include "lb1/nu2api/nucore/nustring.h"
#include "lb1/nu2api/nufile/nufpar.h"

typedef u16 NUWCHAR16;

typedef i32 NUFILE;

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

// GLOBAL: LEGOINDY 0x00afaff0
extern numemfile_s memfiles[20];

NUFPAR *NuFParOpen(NUFILE file_handle);

// Not paired with a LIJ1 address: the functions here need it.
static inline NUFILE NuMemFileOpen(void *buf, i32 buf_size, i32 mode) {
    i32 i;

    if (buf_size > 0 && (mode == 0 || mode == 1)) {
        for (i = 0; i < 20; i++) {
            if (!memfiles[i].used) {
                memfiles[i].buffer = (char *)buf;
                memfiles[i].end = (char *)buf + buf_size - 1;
                memfiles[i].ptr = memfiles[i].buffer;
                memfiles[i].mode = mode;
                memfiles[i].used = 1;

                return i + 0x400;
            }
        }
    }

    return 0;
}

typedef void nufpcomfn(NUFPAR *parser);

typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
    char *fn_name;
    nufpcomctxfn *fn;
} NUFPCOMJUMP;

// The same table as the context-less parser reads it.
typedef struct nufpcomjmp_noctx_s {
    char *fn_name;
    nufpcomfn *fn;
} NUFPCOMJMP;

// FUNCTION: LEGOINDY 0x006b6890
NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize) {
    if (bufferSize != 0 && buffer != 0) {
        NUFILE file_handle = NuMemFileOpen(buffer, bufferSize, 0);
        if (file_handle != 0) {
            NUFPAR *parser = NuFParOpen(file_handle);
            if (parser != 0) {
                NuStrCpy(parser->file_name, name);
                return parser;
            }

            NuFileClose(file_handle);
        }
    }

    return 0;
}
