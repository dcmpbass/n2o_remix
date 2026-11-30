#!/usr/bin/env bash
# build_mac.sh v1.01 -- N2O recomp macOS build: emitters -> generate -> rebuild, low priority (nice 15).
# usage: N2O_DISC=/path/to/game.cue [N2O_JOBS=6] tools/build_mac.sh   (your own legal dump; the repo ships no disc data)
# v1.01: N2O_JOBS sets the parallel jobs (default 6; use 2 on a Mac that throttles under load).
set -uo pipefail
cd "$(dirname "$0")/.."
DISC=${N2O_DISC:?set N2O_DISC to your .cue}
JOBS=${N2O_JOBS:-6}
export PSXRECOMP_AOT_WORKERS=$JOBS CMAKE_BUILD_PARALLEL_LEVEL=$JOBS MAKEFLAGS=-j$JOBS
step() { echo "=== $(date +%T) $*"; }
step emitters
nice -n 15 ./psxrecomp/tools/ci/build_emitters.sh || { echo EMITTERS_FAIL; exit 1; }
step generate
nice -n 15 python3.11 psxrecomp/psxrecomp_cli.py generate --config game.toml --project-root . --disc "$DISC" || { echo GENERATE_FAIL; exit 1; }
step rebuild
nice -n 15 python3.11 psxrecomp/psxrecomp_cli.py rebuild --config game.toml --project-root . --build-dir build-release --no-pgo --no-toolchain-download --cmake-extra="-DPSX_DEBUG_TOOLS=ON" || { echo REBUILD_FAIL; exit 1; }
step DONE
