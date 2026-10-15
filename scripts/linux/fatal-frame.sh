#!/usr/bin/env bash
# Start the game and keep a log of each run.
#
#   ./scripts/linux/fatal-frame.sh
#
# - The log of the last run is saved as game-latest.log, and the one before
#   it as game-previous.log.
# - If the game closes by itself (a crash), a short report is written next to
#   the logs. It includes the last log lines and, if the "coredumpctl" and
#   "gdb" tools are installed, a backtrace (the list of steps that led to
#   the crash).
# - If you have two graphics cards and "prime-run" is installed, the stronger
#   one is used. Set USE_PRIME=0 to turn that off.
#
# Optional settings (environment variables):
#   FATAL_FRAME_EXE   path to the game program (default: the "eu" build)
#   FATAL_FRAME_LOGS  folder for the logs (default: ~/.local/state/rinku-pzero)
set -uo pipefail

root="$(dirname "$(dirname "$(dirname "$(readlink -f "$0")")")")"
exe="${FATAL_FRAME_EXE:-$root/cmake-build-relwithdebinfo-eu/MikuPan/MikuPan}"
logs="${FATAL_FRAME_LOGS:-${XDG_STATE_HOME:-$HOME/.local/state}/rinku-pzero}"
log="$logs/game-latest.log"

if [ ! -x "$exe" ]; then
    echo "Game program not found: $exe" >&2
    echo "Build it first (see README.md, step 3)." >&2
    exit 1
fi

# Logs can contain paths from this computer, so only this user may read them.
umask 077
mkdir -p "$logs"
[ -f "$log" ] && mv "$log" "$logs/game-previous.log"

runner=()
if [ "${USE_PRIME:-1}" != 0 ] && command -v prime-run > /dev/null; then
    runner=(prime-run)
fi

start="$(date +%s)"
"${runner[@]}" "$exe" "$@" > "$log" 2>&1
status=$?

# A status of 128 + N means the game was stopped by signal N
# (11 = crash in memory, 6 = abort). Ctrl+C (2) and a normal stop (15) are
# on purpose, so they are not crashes.
[ "$status" -le 128 ] && exit "$status"
sig=$((status - 128))
case "$sig" in 2|15) exit "$status" ;; esac

report="$logs/crash-$(date +%F-%H%M%S).txt"

{
    echo "Game crash: $(date '+%F %T'), signal $sig (SIG$(kill -l "$sig"))"
    echo
    echo "== Last lines of game-latest.log =="
    tail -n 40 "$log"
    echo
    echo "== Backtrace of the crashing thread =="
    if command -v coredumpctl > /dev/null && command -v gdb > /dev/null; then
        # The system saves the crash data a moment after the program dies.
        for _ in $(seq 20); do
            coredumpctl --no-pager -q --since="@$start" list "$exe" > /dev/null 2>&1 && break
            sleep 0.5
        done
        timeout 120 coredumpctl --no-pager -q --since="@$start" debug "$exe" \
            --debugger-arguments="-batch -iex 'set debuginfod enabled off' -ex bt" 2>&1 \
            || echo "(no crash data found)"
    else
        echo "(install coredumpctl and gdb to get a backtrace)"
    fi
} > "$report"

echo "The game closed unexpectedly. Report: $report" >&2
command -v notify-send > /dev/null &&
    notify-send -u critical "The game closed unexpectedly" "Report: $report"
exit "$status"
