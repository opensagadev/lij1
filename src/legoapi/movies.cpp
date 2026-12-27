// legoapi/movies.cpp: ported from saga-pc (tools/mapping/port.py).
#include <new>
#include "legoapi/menus/screens/movies.h"
#include "nu2api/nucore/nustring.h"
#include "legoapi/core/input/gamepads.h"
#include "nu2api/nucore/nuvuvec.h"

SAGA_DEFINE_VUVEC_CONSTANTS()

extern "C" {
    static i32 MovieCount = 0;
    static char (*MovieList)[32] = NULL;

    void Movies_ConfigureList(char *path, VARIPTR *buffer, VARIPTR *buffer_end) {
        NUFPAR *parser;
        char *destination;
        parser = NuFParCreate(path);
        if (parser == NULL) {
            MoviesListNoOp(path);
            return;
        }
        buffer->addr = (buffer->addr + 3U) & ~3U;
        destination = buffer->char_ptr;
        MovieList = (char(*)[32])destination;
        MovieCount = 0;
        while (NuFParGetLine(parser) != 0) {
            NuFParGetWord(parser);
            if (NuStrICmp(parser->word_buffer_ptr, "movie") != 0) {
                continue;
            }
            if (NuFParGetWord(parser) == 0) {
                continue;
            }
            if (NuStrLen(parser->word_buffer_ptr) >= 32) {
                continue;
            }
            NuStrCpy(destination, parser->word_buffer_ptr);
            destination += 32;
            MovieCount = (i32)((u32)MovieCount + 1U);
        }
        NuFParDestroy(parser);
        if (MovieCount > 0) {
            buffer->char_ptr = destination;
        } else {
            MovieList = NULL;
            MoviesListNoOp(path);
        }
    }
}
