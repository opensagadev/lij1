# LIJ1: docs/workflow.md has the everyday targets, docs/setup.md the tools.

# --- inputs ------------------------------------------------------------------
EXE         ?= res/orig/LEGOIndy.exe
SHA1SUM     ?= sha1sum

# --- compiler (make vc8) -----------------------------------------------------
TOOLCHAIN ?= build/tools
VC8       ?= $(TOOLCHAIN)/msvc8
WINSDK6   ?= $(TOOLCHAIN)/msvc8/PlatformSDK

# =============================================================================
all: build

build: link

# link src/ into build/LEGOIndy.exe. What src/ still lacks gets a stand-in, so it starts but does not play
link:
	tools/decomp.py link

# what `make link` made and compiled; the compiler and the downloads stay
clean:
	rm -f build/*.obj build/*.d build/LEGOIndy.exe build/LEGOIndy.map build/binkw32.lib

# before every commit: format, update config/symbols.csv, check against the hashes
# as CI does (matching.json), compare with the exe, and write the numbers into
# README.md and docs/badges/
proof:
	@$(MAKE) --no-print-directory fmt
	tools/decomp.py symbols
	tools/decomp.py retail
	tools/decomp.py results
	tools/match.py > build/match.log 2>&1 || { grep -E "^(DIFF|MISS|  wrong)" build/match.log || tail -20 build/match.log; exit 1; }
	@tail -1 build/match.log
	tools/progress.py --readme

# res/orig/LEGOIndy.exe is the build we match
verify:
	$(SHA1SUM) -c config/checksum.sha1

# compile every function in src/ and diff it against the original (FUNC=0x... for one)
match:
	tools/match.py $(FUNC)

# check src/ against config/retail-hashes.csv, as CI does (no exe needed): this is the
# judge (docs/manifest.md). BASE=FILE, an older one: its hashes must be unchanged
check:
	@[ -z "$(BASE)" ] || tools/decomp.py retail --base "$(BASE)"
	tools/manifest.py verify -s

# the whole listing of one function, side by side, also when it matches
diff:
	@test -n "$(FUNC)" || { echo 'Usage: make diff FUNC=0x0044bf40'; exit 2; }
	tools/match.py -v $(FUNC)

# clang-format every file under src/ (.clang-format pins the style)
fmt:
	find src -path src/lib -prune -o \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format -i {} +

# fail if anything under src/ is not formatted (CI runs this)
fmt-check:
	find src -path src/lib -prune -o \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format --dry-run -Werror {} +

# the checks of the source: format, clang-tidy (.clang-tidy), and no more of the forms
# docs/source-rules.md bans than config/oddscan-budget.json allows. CI runs this one too
check-source: lint check-scans

lint: fmt-check
	tools/decomp.py tidy

check-scans:
	tools/decomp.py oddscan --check
	tools/decomp.py floatlit --check

# start a function (FUNC=0x... or a random easy todo): pick its file, insert
# saga's body (or a TODO), try to match
new:
	tools/decomp.py new $(or $(FUNC),random) $(NAME)

# the todo functions most ready to match, and why (N=15)
next:
	tools/decomp.py brief --next $(N)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/decomp.py brief $(FUNC)

# fetch + verify the VC8 SP1 compiler, the August 2007 DirectX SDK and wibo, which runs
# the compiler, into $(TOOLCHAIN)/
vc8:
	python3 tools/decomp-tools/vc8/setup.py $(TOOLCHAIN) msvc8 dxsdk wibo
	python3 tools/decomp-tools/vc8/casefold.py $(TOOLCHAIN) src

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
	@[ "$$($(SHA1SUM) < "$(EXE)" | cut -d' ' -f1)" = "$$(cut -d' ' -f1 config/checksum.sha1)" ] \
	 || { echo "refresh: $(EXE) is not the exe config/checksum.sha1 names"; exit 1; }
	@mkdir -p build
	@if [ -f "$(STATS)" ]; then tools/progress.py --functions "$(STATS)"; \
	 else echo "refresh: no $(STATS) (make ghidra-import), config/functions.tsv left as it is"; fi
	tools/decomp.py retail
	tools/decomp.py sagapc_match --names
	tools/decomp.py linkmap > build/linkmap.md && mv build/linkmap.md docs/mapping/linkmap.md
	tools/progress.py --refresh
	tools/decomp.py linkstat
	tools/progress.py --readme
	@git status --short -- config docs README.md

# once per clone: pre-commit hook (format + match check) and a submodule that
# follows pull/checkout
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# saga-pc and saga, to port from: fetches their newest source, again on every run
reference:
	@for name in saga-pc saga; do \
	   dir=build/reference/$$name; \
	   [ -d $$dir/.git ] || git init -q $$dir || exit 1; \
	   git -C $$dir fetch -q --depth 1 https://github.com/opensagadev/$$name HEAD && \
	   git -C $$dir checkout -q --detach FETCH_HEAD && \
	   echo "$$dir: $$(git -C $$dir log -1 --format='%h %s')" || exit 1; \
	 done

# the Ogg and Vorbis sources, into src/lib/ (the tools fetch them by themselves too)
dependencies:
	tools/dependencies.py

# how clangd and other editors read src/, into build/compile_commands.json
editor:
	tools/decomp.py editor

# once per clone: the hooks, the compiler, the SDK and wibo, and the Python packages of
# tools/requirements.txt, into .venv/ unless a virtual environment is active
setup: hooks vc8 dependencies
	[ -n "$$VIRTUAL_ENV" ] || python3 -m venv .venv
	$${VIRTUAL_ENV:-.venv}/bin/python3 -m pip install -q -r tools/requirements.txt
	$${VIRTUAL_ENV:-.venv}/bin/python3 tools/decomp.py editor
	@[ -n "$$VIRTUAL_ENV" ] || echo "setup: now run: . .venv/bin/activate"

# --- ghidra: make ghidra-import, ghidra-sync, ghidra and fid -----------------
GAME_NAME   := LIJ1
GAME_MODULE := LEGOINDY
GAME_EXE    := LEGOIndy.exe
GAME_VERIFY := verify
-include tools/decomp-tools/annotated/ghidra/ghidra.mk

.PHONY: all verify proof check progress todo refresh hooks new next brief match diff fmt fmt-check check-source lint check-scans dependencies vc8 setup reference editor
