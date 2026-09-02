#!/usr/bin/env sh

set -eu

out="${TMPDIR:-/tmp}/h4x-smoke.$$.log"
trap 'rm -f "$out"' EXIT INT TERM

make >/dev/null
set +e
(
  sleep 0.4
  printf 'help\nhello\nwelcome\nls\nmkdir smoke\ncd smoke\npwd\ncd ..\necho smoke-ok\nuptime\nsleep 1\nps\nhistory\nshell\nps\nhistory\nshell\nps\nhistory\nsleep 1\nexit\nhistory\nexit\nhistory\nexit\n'
) | timeout 10 qemu-system-riscv64 \
    -machine virt -bios none -kernel build/kernel.elf \
    -nographic -monitor none -serial stdio >"$out" 2>&1
rc=$?
set -e



if [ "$rc" -ne 0 ]; then
  cat "$out"
  exit "$rc"
fi

grep -q "H4X user space online." "$out"
grep -q "H4X shell help" "$out"
grep -q "cat /welcome" "$out"
grep -q "Welcome to H4X!" "$out"
grep -q "hello from a C program inside H4X" "$out"
grep -q "H4X\[1\]:/smoke\$ pwd" "$out"
grep -q "smoke-ok" "$out"
grep -q "PID  STATE" "$out"
grep -q "sleep: awake" "$out"
grep -q "Active shell levels: 2" "$out"
grep -q "Active shell levels: 3" "$out"
grep -q "3    SLEEPING" "$out"
grep -q "4    RUNNING" "$out"
grep -q "Returned to shell level 1." "$out"
printf '%s\n' "[H4X] QEMU smoke test passed"
