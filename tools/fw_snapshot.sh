#!/usr/bin/env bash
# fw_snapshot.sh — збирає прошивки, які вимірює tools/run_lab5.sh, і кладе .hex/.elf у docs/metrics/fw/.
# lab3 і lab4 — з git-тегів (git worktree), тож порівнюються саме здані версії ЛР3 і ЛР4 (§9.1);
# lab5 і варіанти стенда — з поточного дерева.
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=docs/metrics/fw; mkdir -p "$OUT"
v() {   # v <назва> <каталог збірки> [змінні make…]
  local name=$1 dir=$2; shift 2
  make -C firmware -s BUILD_DIR="$dir" "$@" >/dev/null
  cp "firmware/$dir/firmware.hex" "$OUT/$name.hex"
}
v lab5         build
cp firmware/build/firmware.elf "$OUT/lab5.elf"
v lab5-qptest  build-qptest  QPTEST=1
v lab5-mutex   build-mutex   QPTEST=2
v lab5-stk     build-stk     STKTEST=1
v lab5-tick200 build-tick200 TICK_HZ=200
for t in lab3 lab4; do
  W=$(mktemp -d); git worktree add -q --detach "$W" "refs/tags/$t"
  make -C "$W/firmware" -s >/dev/null
  cp "$W/firmware/build/firmware.hex" "$OUT/$t.hex"; cp "$W/firmware/build/firmware.elf" "$OUT/$t.elf"
  git worktree remove --force "$W"
done
arm-none-eabi-size "$OUT"/lab3.elf "$OUT"/lab4.elf "$OUT"/lab5.elf
