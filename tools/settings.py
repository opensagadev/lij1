"""What the tools have to know about this game. `make init` of the template finds it in the exe, except for the sources
among LIBRARIES. After a correction, run `make refresh`; after another COMPILER or library, `make vc8` first.
"""

# the short name of the project; also what `// TODO NAME 0x...` comments start with
NAME = "LIJ1"

# the game's full name
TITLE = "LEGO Indiana Jones: The Original Adventures"

# the file name of the original in res/orig/
EXE = "LEGOIndy.exe"

# owner/name on GitHub, or empty
REPOSITORY = "opensagadev/lij1"

# what built the original: a name in tools/decomp-tools/vc8/compilers.py
COMPILER = "vc8-sp1"

# what it was built with: names in tools/decomp-tools/vc8/toolchain.json. The ones we compile go into src/lib/
LIBRARIES = ["libogg-1.1.3", "libvorbis-1.2.0", "dxsdk-aug2007", "d3dx9"]

# the address ranges of the game's own code. What lies outside is not counted
CODE = [(0x00401000, 0x007126aa), (0x007518f2, 0x0081d000)]

# addresses of library functions in CODE that have no name in config/functions.tsv
LIBRARY_FUNCTIONS = ()

# the exe's incremental-link jmp thunks: the first address, and the one behind the last. Both 0: it has none
THUNKS = (0x00401005, 0x00402707)

# where the data starts: past the end of .text
DATA = 0x0081d000

# the folder the original was built in, as its __FILE__ strings start
BUILT_AT = "c:\\projects\\indy_branch\\"

# /MT or /MD: how the original was linked with the C runtime
CRT = "/MT"

# its compiler flags. /Gy only changes packaging: one COMDAT section per function, so each function's size is exact.
# tools/decomp-tools/docs/setup.md#flags says how to tell which flags the original had. C files get no /EHsc
CFLAGS = ["/nologo", "/c", "/O2", "/Oy", "/GS", "/EHsc", CRT, "/Gd", "/Gy", "/Z7",
          "/D_WIN32_WINNT=0x0501"]  # Windows XP: the headers hide its newer functions otherwise

# files and folders of src/ that need other flags, proven by matching: {"lib/libvorbis/lib": {"/GS": "/GS-"}} replaces
# one, "" drops it, and {"/O2": "/O2 /Op"} adds one.
# The libvorbis core was built with /GS- (29 alloca and array functions match only that way); libvorbisfile (vorbisfile.c,
# its own library upstream) and libogg use the game's flags.
# job_occlusion.cpp was built without optimisation: its functions match only that way, and its strings are not pooled.
EXCEPTIONS = {"lib/libvorbis/lib": {"/GS": "/GS-"},
              "lib/libvorbis/lib/vorbisfile.c": {"/GS-": "/GS"},
              "legogame/job_occlusion.cpp": {"/O2": "/Od", "/Oy": ""}}

# whether it was linked with /opt:ref and /opt:icf: without what nothing uses, equal functions once
FOLDS = False

# windows, or console for a program that starts at main
SUBSYSTEM = "windows"

# functions of the C runtime that the compiler calls on its own
HELPERS = {
    0x00712750: "__ftol2_sse",
    0x00712739: "@__security_check_cookie@4",
    0x00712940: "_memset",
    0x007129c0: "__allshl",
}

# .def files for DLLs that the toolchain has no import library for
IMPORTS = ["tools/imports/binkw32.def"]

# the folder in src/ for a function that nothing places
GAME_FOLDER = "legogame"

# the game's own functions that were asm in its source: {address: the digest of its text}. Each entry pins one function, from
# its first line to the closing brace, so asm can neither grow nor sit in an inexact function. Adding one needs the
# maintainer; what it needs: tools/decomp-tools/docs/manifest.md, "Asm"
ASM = {
    0x00529970: "e0ed67ad969de29eb20b184373e4ed1f516a7e9b2a86ef4bbe63c3c02ad24b4f",  # CpuDetectFeatures: pushfd/popfd, a flag stored twice
    0x006C8DC0: "84042754e367feccb614a646cd1d77a3730cf475368fc790576ab4af560c31f2",  # PCVecMtxTransformClipBlocks: SSE, saves registers in its body
}

# headers whose macros are asm of the game's own source: {file: sha256}. Only the functions in ASM may use them
ASM_MACROS = {}

# third-party code the game really was built from, asm and all, and its license: {path: sha256 of the file}. An edit to one
# of these files is checked like any other file
ALLOWED = {}

# files whose matched functions are not one contiguous run of the exe, though the linker lays a translation unit out
# contiguously: {file: why}. Inlines and templates the linker folded away can land elsewhere, and are listed here with what
# they are. Any other entry is debt: split the file, delete the entry (one that no longer interleaves with a file outside
# this table is an error, so the table only shrinks)
LAYOUT_EXEMPT = {}
