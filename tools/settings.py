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
LIBRARIES = ["libogg-1.1.3", "libvorbis-1.2.0", "dxsdk-aug2007"]

# the address ranges of the game's own code. What lies outside is not counted
CODE = [(0x00401000, 0x007126aa), (0x007518f2, 0x0081d000)]

# the exe's incremental-link jmp thunks: the first address, and the one behind the last. Both 0: it has none
THUNKS = (0x00401005, 0x00402707)

# where the data starts: past the end of .text
DATA = 0x0081d000

# the folder the original was built in, as its __FILE__ strings start
BUILT_AT = "c:\\projects\\indy_branch\\"

# /MT or /MD: how the original was linked with the C runtime
CRT = "/MT"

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
