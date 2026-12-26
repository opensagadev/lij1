# LIJ1: docs/workflow.md has the everyday targets, docs/setup.md the tools.

# --- inputs ------------------------------------------------------------------
ORIG        ?= orig
EXE         ?= $(ORIG)/LEGOIndy.exe
SHA1SUM     ?= sha1sum

# --- ghidra ------------------------------------------------------------------
# Manual installs: set GHIDRA_INSTALL_DIR to the dir containing ghidraRun and
# support/. nix develop exports ANALYZE_HEADLESS and GHIDRA_RUN directly.
GHIDRA_PROJ      ?= ghidra
GHIDRA_NAME      ?= lij1
ANALYZE_HEADLESS ?= $(GHIDRA_INSTALL_DIR)/support/analyzeHeadless
GHIDRA_RUN       ?= $(GHIDRA_INSTALL_DIR)/ghidraRun
SCRIPTS          := tools/ghidra
STATS             = $(GHIDRA_PROJ)/$(notdir $(EXE)).stats.tsv
# what the repo knows, for the scripts (tools/ghidra/prepare.py), and the
# pseudo-C ghidra-sync writes of every unmatched function
KNOWN_DIR        := $(abspath build/ghidra)
KNOWN            := $(KNOWN_DIR)/known.tsv
GHIDRA_C         := $(abspath build/ghidra-c)
# the plugin make ghidra loads. Ghidra only searches <module>/lib/<module>*.jar
JAVAC            ?= javac
PLUGIN           := $(abspath build/ghidra-plugin/Lij1Match)
PLUGIN_SRC       := $(wildcard tools/ghidra-plugin/*.java)
PLUGIN_THEME     := tools/ghidra-plugin/lij1.theme.properties
# rewritten only when the Ghidra, the javac or the list of sources changes
PLUGIN_STAMP     := build/ghidra-plugin/inputs
PLUGIN_INPUTS     = $(GHIDRA_INSTALL_DIR) $(JAVAC) $(PLUGIN_SRC)

# --- compiler (make vc8) -----------------------------------------------------
TOOLCHAIN ?= toolchain
VC8       ?= $(TOOLCHAIN)/msvc8
WINSDK6   ?= $(TOOLCHAIN)/msvc8/PlatformSDK
VC8_VER   := 8.0.50727.762

# --- Function ID -------------------------------------------------------------
FID_DIR := /fid/vc8/$(VC8_VER)/mt
FIDB    := $(GHIDRA_PROJ)/vc8.fidb
LANG_ID := x86:LE:32:default

# =============================================================================
all: verify

# before every commit: format, compare with the exe, check against the manifest
# as CI does, and write the numbers into README.md and docs/badges/
proof:
	@$(MAKE) --no-print-directory fmt
	tools/match.py > build/match.log 2>&1 || { grep -E "^(DIFF|MISS|  wrong)" build/match.log || tail -20 build/match.log; exit 1; }
	@tail -1 build/match.log
	tools/manifest.py verify -s
	tools/progress.py --readme

# orig/LEGOIndy.exe is the build we match
verify:
	$(SHA1SUM) -c $(ORIG)/checksum.sha1

# compile every annotated function in src/ and diff it against orig/ (FUNC=0x... for one)
match:
	tools/match.py $(FUNC)

# check src/ against config/manifest.tsv, as CI does (no exe needed):
# this is the judge (docs/manifest.md)
check:
	tools/manifest.py verify -s

# same, verbose: side-by-side disassembly even for matches
match-v:
	tools/match.py -v $(FUNC)

# clang-format every file under src/ (.clang-format pins the style)
fmt:
	find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format -i {} +

# fail if anything under src/ is not formatted (CI runs this)
fmt-check:
	find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format --dry-run -Werror {} +

# start a function (FUNC=0x... or a random easy todo): pick its file, insert
# saga's body (or a TODO), try to match
new:
	tools/new.py $(or $(FUNC),random) $(NAME)

# the todo functions most ready to match, and why (N=15)
next:
	tools/brief.py --next $(N)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/brief.py $(FUNC)

# fetch + verify the VC8 SP1 compiler and the August 2007 DirectX SDK into $(TOOLCHAIN)/
vc8:
	python3 tools/decomp-tools/vc8/setup.py $(TOOLCHAIN) msvc8 dxsdk
	LIJ1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/casefold.py

# --- ghidra ------------------------------------------------------------------
# build the project from scratch (read-only on the exe; GUI closed): import and
# auto-analyze $(EXE) with every start src/ knows, FID, then ghidra-sync.
# EXE=<path> imports that program instead (e.g. a donor binary).
ghidra-import: verify ghidra-check
ifeq ($(notdir $(EXE)),LEGOIndy.exe)
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java $(KNOWN) \
		-postScript FixBounds.java $(KNOWN)
	[ -f "$(FIDB)" ] || $(MAKE) fid-import fid-build
	$(MAKE) fid-apply
	$(MAKE) ghidra-sync
else
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java \
		-postScript DumpStats.java $(STATS)
endif

# bring the imported project up to date with src/ and the name tables (after a
# pull; GUI closed), and write $(GHIDRA_C)
ghidra-sync: verify ghidra-check
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)/types \
		-import $(KNOWN_DIR)/types.dll -overwrite -noanalysis \
		-scriptPath $(SCRIPTS) -postScript ApplyPdb.java $(abspath $(KNOWN_DIR))/types.pdb
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process LEGOIndy.exe -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript FixBounds.java $(KNOWN) \
		-preScript ApplyKnown.java $(KNOWN) /types/types.dll \
		-postScript ExportC.java $(KNOWN) $(GHIDRA_C) \
		-postScript DumpStats.java $(STATS)

# open the project in the GUI, with the plugin that colours what src/ matches
# and shows its code (docs/setup.md)
ghidra: ghidra-check $(PLUGIN)/lib/Lij1Match.jar
	tools/ghidra-plugin/status.py $(PLUGIN)/status.tsv
	GHIDRA_GUI_JAVA_OPTIONS="$$GHIDRA_GUI_JAVA_OPTIONS -Dghidra.external.modules=$(PLUGIN) -Dlij1.root=$(CURDIR) -Dlij1.status=$(PLUGIN)/status.tsv" \
		$(GHIDRA_RUN) $(abspath $(GHIDRA_PROJ)/$(GHIDRA_NAME).gpr)

$(PLUGIN_STAMP): ghidra-inputs
	@mkdir -p $(@D)
	@echo '$(PLUGIN_INPUTS)' | cmp -s - $@ || echo '$(PLUGIN_INPUTS)' > $@

$(PLUGIN)/lib/Lij1Match.jar: $(PLUGIN_SRC) $(PLUGIN_THEME) $(PLUGIN_STAMP)
	@case "$(CURDIR)" in *" "*) echo "ghidra: the repo's path must not contain spaces" >&2; exit 1;; esac
	@[ -d "$(GHIDRA_INSTALL_DIR)/Ghidra" ] && command -v "$(JAVAC)" >/dev/null \
		|| { echo "ghidra: GHIDRA_INSTALL_DIR or javac is missing: enter nix develop again, or see docs/setup.md" >&2; exit 1; }
	rm -rf $(PLUGIN)
	mkdir -p $(PLUGIN)/lib $(PLUGIN)/data $(PLUGIN)/classes
	touch $(PLUGIN)/Module.manifest
	cp $(PLUGIN_THEME) $(PLUGIN)/data/
	$(JAVAC) -d $(PLUGIN)/classes \
		-cp "$$(find "$(GHIDRA_INSTALL_DIR)/Ghidra" -name '*.jar' | paste -sd:)" $(PLUGIN_SRC)
	$(patsubst %javac,%jar,$(JAVAC)) --create --file $@ -C $(PLUGIN)/classes .

ghidra-check:
	@command -v "$(ANALYZE_HEADLESS)" >/dev/null && command -v "$(GHIDRA_RUN)" >/dev/null \
		|| { echo "ghidra not found: set GHIDRA_INSTALL_DIR (see docs/setup.md)" >&2; exit 1; }

# print progress. Reads tracked files only: the same numbers with or without
# an exe
progress:
	tools/progress.py

# build/todo.md: every named function that is not matched yet, by subsystem
todo:
	tools/progress.py --todo

# with the exe: regenerate every tracked file that is derived from it, from
# ghidra's dump or from src/ (docs/manifest.md has the list). No change
# afterwards = nothing was stale; otherwise commit what changed
refresh:
	@[ "$$($(SHA1SUM) < "$(EXE)" | cut -d' ' -f1)" = "$$(awk '$$2 == "orig/LEGOIndy.exe" { print $$1 }' orig/checksum.sha1)" ] \
	 || { echo "refresh: $(EXE) is not the exe orig/checksum.sha1 names"; exit 1; }
	@mkdir -p build
	@if [ -f "$(STATS)" ]; then tools/progress.py --functions "$(STATS)"; \
	 else echo "refresh: no $(STATS) (make ghidra-import), config/functions.tsv left as it is"; fi
	tools/manifest.py generate
	tools/mapping/sagapc_match.py --names
	tools/mapping/linkmap.py > build/linkmap.md && mv build/linkmap.md docs/mapping/linkmap.md
	tools/progress.py --refresh
	tools/linkstat.py
	tools/progress.py --readme
	@git status --short -- config docs README.md

# once per clone: pre-commit hook (format + match check) and submodules that
# follow pull/checkout (ref/saga and ref/saga-pc stay on their pinned commits)
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# --- Function ID: name the statically linked CRT in the game so it is skipped
fid: fid-import fid-build fid-apply

# 1. every .obj of the static CRT libs becomes a program under $(FID_DIR)
fid-import: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)$(FID_DIR) \
		-import $(VC8)/lib/libcmt.lib $(VC8)/lib/libcpmt.lib -recursive \
		-preScript FunctionIDHeadlessPrescript.java \
		-postScript FunctionIDHeadlessPostscript.java

# 2. hash them into $(FIDB) and attach it for the analyzer
fid-build: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis -readOnly \
		-scriptPath $(SCRIPTS) \
		-preScript BuildFid.java $(FIDB) $(FID_DIR) vc8 $(VC8_VER) mt $(LANG_ID)

# 3. run only the Function ID analyzer on $(EXE), dump stats again
fid-apply: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript ApplyFid.java $(FIDB) \
		-postScript DumpStats.java $(STATS)

.PHONY: all verify proof check progress todo refresh hooks new next brief match match-v fmt fmt-check vc8 ghidra-import ghidra-sync ghidra ghidra-check ghidra-inputs fid fid-import fid-build fid-apply
