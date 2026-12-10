#!/usr/bin/env bash
# lr5_demo.sh — показ даних ЛР5 для відеозахисту (логи прогону 10.12, без Wokwi).
# У логах час у мікросекундах (*_us); рядки «=>» переводять головні числа в мс.
#   bash tools/lr5_demo.sh 1   три прошивки: S3 і кнопка під час довгої операції
#   bash tools/lr5_demo.sh 2   м'ютекс ↔ AO-власник Bus (одна прошивка, S3)
#   bash tools/lr5_demo.sh 3   TASKS і QSTAT після S3
#   bash tools/lr5_demo.sh 4   відмова і відновлення сенсора
cd "$(dirname "$0")/.."
M=docs/metrics
case "${1:-}" in
1)
  for n in lab3 lab4 lab5; do
    echo "===== $n  ($(grep -aom1 'fw=[0-9a-f-]*' $M/$n/s3_worst.log))"
    grep -aE "JIT name=imu|LAT name=btn_edge|LAT name=cmd" $M/$n/s3_worst.log | tail -3
    grep -a "JIT name=imu" $M/$n/s3_worst.log | tail -1 | sed -E 's/.*max_us=([0-9]+).*missed=([0-9]+).*/\1 \2/' |
      awk '{printf "  => джитер IMU max = %.1f мс, пропущено періодів = %d\n", $1/1000, $2}'
    echo "  кнопка під час dump (аналізатор):"
    grep -a "| так |" $M/$n/vcd_btn.md
  done ;;
2)
  for f in s3_mutex s3_qptest; do
    [ $f = s3_mutex ] && echo "===== I²C під м'ютексом (QPTEST=2)" || echo "===== AO-власник Bus (QPTEST=1)"
    grep -aE "bus_wait|JIT name=imu" $M/qp/$f.log | tail -2
    w=$(grep -a "bus_wait" $M/qp/$f.log | tail -1 | sed -E 's/.*max_us=([0-9]+).*/\1/')
    m=$(grep -a "JIT name=imu" $M/qp/$f.log | tail -1 | sed -E 's/.*missed=([0-9]+).*/\1/')
    awk -v w=$w -v m=$m 'BEGIN{printf "  => очікування шини max = %.1f мс, пропущено періодів IMU = %d\n", w/1000, m}'
  done ;;
3)
  grep -aE "^TASK |OSTICK|CTXSW|^MSP" $M/qp/s3_qp.log | tail -12
  echo; grep -aoE "QUEUE .*|DEFER .*|POOL .*|LOST .*" $M/qp/s3_qp.log | tail -14 ;;
4)
  grep -aoE "QP imufail.*|EVT t_us=[0-9]+ name=(imu_err|imu_ok|bus_fault|bus_ok)|LOST .*" $M/qp/imufail.log ;;
*) sed -n 2,7p "$0" ;;
esac
