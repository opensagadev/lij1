// nu2api/nucore/unk_006b4380.cpp: ported from lb1 (tools/mapping/port.py).
#include "lb1/nu2api/nucore/nuapi_unk.h"
#include "lb1/nu2api/nucore/nustring.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

struct nucmdline_s {
    int argc;
    char **argv;
};

extern nucmdline_s nucmdline;

void NuFileError(...);

// Scans the command line for PADRECORD/PADPLAY <file> (name unknown). The
// original reloads *argv after NuStrICmp, so it did not see that function's
// body: it is not in nupad_gen.cpp's TU.
void NuPadUnk006b4380(void) {
    int argc = nucmdline.argc;
    char **argv;

    if (argc > 0) {
        argv = nucmdline.argv;
        do {
            if (*argv == 0) {
                break;
            }
            if (NuStrICmp(*argv, "PADRECORD") == 0) {
                argv++;
                if (--argc == 0) {
                    NuFileError();
                }
                nuapi.pad_record.filepath = *argv;
                nuapi.pad_record.mode = 1;
            } else if (NuStrICmp(*argv, "PADPLAY") == 0) {
                argv++;
                if (--argc == 0) {
                    NuFileError();
                }
                nuapi.pad_record.filepath = *argv;
                nuapi.pad_record.mode = 2;
            }
            argc--;
            argv++;
        } while (argc > 0);
        nucmdline.argv = argv;
        nucmdline.argc = argc;
    }
}
