#!/bin/sh
# Builds the games in asciiverse/games.txt into out/, with upstream's
# configure and Makefile. The curses library and extra flags come from the
# environment, so one script serves every target
# (see .github/workflows/release.yml):
#
#   asciiverse/build.sh                                       # Debian, Ubuntu
#   LIBS=-lncursesw LDFLAGS=-static asciiverse/build.sh       # Alpine, static
#   LIBS=-lncurses CFLAGS="-arch arm64" LDFLAGS="-arch arm64" asciiverse/build.sh  # macOS
#
# configure reads the version with git, so git must be installed.
# Upstream links -lncurses, which on Debian and Ubuntu is the narrow
# library without the wide-character calls the shared UI code uses.
set -eu
cd "$(dirname "$0")/.."
if [ -n "${MSYSTEM:-}" ]; then
  # Windows (MSYS2): each game with the shared code, against PDCurses
  # (asciiverse/win-pdcurses.sh), with asciiverse/windows/compat.h and
  # compat.c for the POSIX calls MinGW lacks and fallback/ for the Unix
  # headers it has not got; linked statically. configure only writes
  # config.h here; upstream's Makefile is for Unix.
  ./configure --prefix=/usr >/dev/null
  sh asciiverse/win-pdcurses.sh
  pdc=$(cygpath -m "$PWD/build/pdcurses"); w=$(cygpath -m "$PWD/asciiverse/windows")
  rm -rf out && mkdir -p out
  grep -v '^#' asciiverse/games.txt | while read -r id prog; do
    [ -n "$id" ] || continue
    "${CC:-cc}" -std=gnu11 -Os -DNDEBUG=1 -Werror=implicit-function-declaration \
      -DPDC_WIDE -DPDC_FORCE_UTF8 -I"$pdc" -include "$w/compat.h" -idirafter "$w/fallback" \
      -o "out/$prog.exe" "$prog"/*.c common/*.c "$w/compat.c" "$pdc/pdcurses.a" -static -s
    echo "built $prog"
  done
  exit 0
fi
LIBS="${LIBS:--lncursesw -ltinfo}"
CFLAGS="${CFLAGS:-}"
./configure --prefix=/usr >/dev/null
# .o is upstream's link to the build folder; a stale one points elsewhere
rm -rf out .o && mkdir -p out
make -j"$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)" \
  builddir="$PWD/out/build" libs="$LIBS" CFLAGS="-Wall -Wextra $CFLAGS"
grep -v '^#' asciiverse/games.txt | while read -r id prog; do
  [ -n "$id" ] || continue
  cp "out/build/$prog/$prog" "out/$prog"
  echo "built $prog"
done
