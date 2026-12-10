#!/usr/bin/env bash
# run_lab5.sh — вимірювання ЛР5 (методичка §9): ТРИ прошивки тими самими сценаріями в один день.
#
#   WOKWI_CLI_TOKEN=... tools/run_lab5.sh              # усе (≈ 30 хв симуляції)
#   WOKWI_CLI_TOKEN=... tools/run_lab5.sh lab5         # базова лінія лише для lab5
#   WOKWI_CLI_TOKEN=... tools/run_lab5.sh qp           # сценарії §8, §9.2–9.3
#   WOKWI_CLI_TOKEN=... tools/run_lab5.sh lab3 s3_worst
#
# Прошивки — docs/metrics/fw/ (tools/fw_snapshot.sh):
#   lab3.hex  super loop, тег lab3        lab4.hex  FreeRTOS, тег lab4     lab5.hex  QP/C (make)
#   lab5-qptest.hex  стенд `qp …` (QPTEST=1)      lab5-mutex.hex  I²C під м'ютексом (QPTEST=2)
#   lab5-stk.hex     стек Telem замалий (STKTEST=1)  lab5-tick200.hex  тік 200 Гц (TICK_HZ=200)
# Результат: docs/metrics/{lab3,lab4,lab5,qp}/*.log, docs/captures/lr5_*.vcd,
#            docs/metrics/*/results.md, docs/comparison-data.md (tools/lr5_compare.py).
set -uo pipefail
cd "$(dirname "$0")/.."
ROOT=$PWD

: "${WOKWI_CLI_TOKEN:?потрібен WOKWI_CLI_TOKEN (https://wokwi.com/dashboard/ci)}"
export WOKWI_CLI_TOKEN
export PATH="$HOME/bin:$HOME/.wokwi/bin:$PATH"
command -v wokwi-cli >/dev/null || { curl -sL https://wokwi.com/ci/install.sh | sh || exit 1; }
wokwi-cli --version 2>/dev/null | head -1

FW=docs/metrics/fw
for f in lab3 lab4 lab5 lab5-qptest lab5-mutex lab5-stk lab5-tick200; do
  [ -f "$FW/$f.hex" ] || { echo "!! немає $FW/$f.hex (tools/fw_snapshot.sh)"; exit 1; }
done
mkdir -p docs/metrics/lab3 docs/metrics/lab4 docs/metrics/lab5 docs/metrics/qp docs/captures
python3 tools/lr3_gen_scenarios.py >/dev/null
python3 tools/lr4_gen_scenarios.py >/dev/null
python3 tools/lr5_gen_scenarios.py >/dev/null

TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
declare -A RESULT
ORDER=()

# run <fw> <scenario-yaml> <log> [diagram] [vcd]
run() {
  local fw=$1 y=$2 log=$3 diag=${4:-diagram.json} vcd=${5:-}
  local p="$TMP/$fw"
  mkdir -p "$p"
  cp "$FW/$fw.hex" "$p/firmware.hex"
  printf "[wokwi]\nversion = 1\nfirmware = 'firmware.hex'\n" > "$p/wokwi.toml"
  cp "$diag" "$p/diagram.json"
  local t
  t=$(python3 -c "import re;print(sum(int(x) for x in re.findall(r'delay: (\d+)ms',open('$y').read()))*2+40000)")
  # breakpoint навмисно доводить до перевантаження: якщо CPU для Console скінчився, далі чекати марно
  case "$y" in *breakpoint*) t=$(python3 -c "import re;print(sum(int(x) for x in re.findall(r'delay: (\d+)ms',open('$y').read()))*6//5+20000)") ;; esac
  local extra=()
  [ -n "$vcd" ] && extra+=(--vcd-file "$ROOT/$vcd")
  echo "== $fw  $(basename "$y")  → $log  $(date +%H:%M:%S)"
  wokwi-cli --quiet --timeout "$t" --scenario "$ROOT/$y" --serial-log-file "$ROOT/$log" \
            "${extra[@]}" "$p" >/dev/null 2>"$ROOT/${log%.log}.err"
  local rc=$?
  RESULT["$fw:$(basename "$log")"]=$rc; ORDER+=("$fw:$(basename "$log")")
  echo "   exit=$rc  рядків: $(wc -l < "$log" 2>/dev/null || echo 0)"
}

BASE="s1_idle s2_nominal s3_worst longop event_longop uart_flood fault breakpoint fr02_static fr12_noimu boot_power vcd_btn long_run"
WHAT=${1:-all}; shift || true
ONLY="${*:-$BASE}"

baseline() {                       # $1 = lab3 | lab4 | lab5
  for sc in $ONLY; do
    local diag=diagram.json vcd=
    [ "$sc" = fr12_noimu ] && diag=tests/sim/diagram_noimu.json
    [ "$sc" = vcd_btn ] && { diag=tests/sim/diagram_vcd.json; vcd=docs/captures/lr5_btn_$1.vcd; }
    run "$1" "tests/sim/lr3_$sc.yaml" "docs/metrics/$1/$sc.log" "$diag" "$vcd"
  done
}

qp_suite() {
  local Q=docs/metrics/qp
  run lab5         tests/sim/lr5_s3_qp.yaml      $Q/s3_qp.log
  run lab5         tests/sim/lr4_vcd_trace.yaml  $Q/vcd_trace.log tests/sim/diagram_vcd.json docs/captures/lr5_aos.vcd
  for sc in inversion starve busblock logblock onestep work flood hog calibto imufail; do
    run lab5-qptest tests/sim/lr5_$sc.yaml $Q/$sc.log
  done
  run lab5-mutex   tests/sim/lr5_inversion.yaml  $Q/inversion_mutex.log
  # м'ютекс проти AO-власника — на однаковій основі (обидва стенди без dump, Flash)
  run lab5-qptest  tests/sim/lr3_s3_worst.yaml   $Q/s3_qptest.log
  run lab5-mutex   tests/sim/lr3_s3_worst.yaml   $Q/s3_mutex.log
  run lab5-stk     tests/sim/lr5_stack.yaml      $Q/stack.log
  run lab5-tick200 tests/sim/lr3_s3_worst.yaml   $Q/s3_tick200.log
}

case "$WHAT" in
  all)  baseline lab5; qp_suite; baseline lab4; baseline lab3 ;;
  lab3|lab4|lab5) baseline "$WHAT" ;;
  qp)   qp_suite ;;
  qps3) run lab5 tests/sim/lr5_s3_qp.yaml docs/metrics/qp/s3_qp.log ;;
  qprest) Q=docs/metrics/qp                       # набір QP без s3_qp (його вже виміряно qps3)
        run lab5         tests/sim/lr4_vcd_trace.yaml $Q/vcd_trace.log tests/sim/diagram_vcd.json docs/captures/lr5_aos.vcd
        for sc in inversion starve busblock logblock onestep work flood hog calibto imufail; do
          run lab5-qptest tests/sim/lr5_$sc.yaml $Q/$sc.log
        done
        run lab5-mutex   tests/sim/lr5_inversion.yaml $Q/inversion_mutex.log
        run lab5-qptest  tests/sim/lr3_s3_worst.yaml  $Q/s3_qptest.log
        run lab5-mutex   tests/sim/lr3_s3_worst.yaml  $Q/s3_mutex.log
        run lab5-stk     tests/sim/lr5_stack.yaml     $Q/stack.log
        run lab5-tick200 tests/sim/lr3_s3_worst.yaml  $Q/s3_tick200.log ;;
  qpre) Q=docs/metrics/qp                         # повтор після виправлень П-40…П-42
        run lab5-qptest tests/sim/lr5_hog.yaml      $Q/hog.log
        run lab5-mutex  tests/sim/lr5_inversion.yaml $Q/inversion_mutex.log
        run lab5-qptest tests/sim/lr3_s3_worst.yaml $Q/s3_qptest.log
        run lab5-mutex  tests/sim/lr3_s3_worst.yaml $Q/s3_mutex.log ;;
  *)    echo "використання: $0 [all|lab3|lab4|lab5|qp|qpre] [сценарії…]"; exit 2 ;;
esac

for d in lab3 lab4 lab5; do
  ls docs/metrics/$d/*.log >/dev/null 2>&1 && python3 tools/lr3_metrics.py docs/metrics/$d/*.log > docs/metrics/$d/results.md
  [ -f docs/captures/lr5_btn_$d.vcd ] && python3 tools/lr3_vcd.py docs/captures/lr5_btn_$d.vcd > docs/metrics/$d/vcd_btn.md
done
[ -f tools/lr5_compare.py ] && python3 tools/lr5_compare.py > docs/comparison-data.md

echo; echo "== підсумок (0 — пройшов; 42 — таймаут wait-serial)"
for k in "${ORDER[@]}"; do printf '   %-32s %s\n' "$k" "${RESULT[$k]}"; done
