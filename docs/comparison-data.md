# Дані порівняння super loop ↔ FreeRTOS ↔ QP/C (згенеровано tools/lr5_compare.py)

> Сценарії `tests/sim/lr3_*.yaml` (SEED=3), Wokwi, усі три прошивки — 10.12.2026 одним прогоном `tools/run_lab5.sh all` (§9.1 методички): ЛР3 — тег `lab3`, ЛР4 — тег `lab4`, ЛР5 — коміт `cb622fe`. Вердикт ЛР5 — відносно ЛР4.

| Сценарій | Метрика | ЛР3 | ЛР4 | ЛР5 | Вердикт ЛР5 vs ЛР4 |
|---|---|---:|---:|---:|---|
| boot_power | BOOT: джитер IMU max | 63.8 мс | 1.03 мс | 36 мкс | **краще** |
| boot_power | BOOT: джитер IMU p99 | 100.0 мс | 2.00 мс | 50 мкс | **краще** |
| boot_power | BOOT: пропущені періоди IMU | 1 | 0 | 0 | без змін |
| boot_power | BOOT: LAT cmd avg | 23.7 мс | 2.77 мс | 798 мкс | **краще** |
| boot_power | BOOT: LAT cmd max | 68.3 мс | 4.09 мс | 1.17 мс | **краще** |
| boot_power | BOOT: cmd max | 1.29 мс | 1.29 мс | 4.51 мс | довідково |
| boot_power | BOOT: imu max | 2.09 мс | 2.14 мс | 2.95 мс | довідково |
| boot_power | BOOT: pot max | 23 мкс | 22 мкс | 24 мкс | довідково |
| boot_power | BOOT: i2c_burst max | 1.61 мс | 1.71 мс | 1.71 мс | довідково |
| boot_power | BOOT: ctrl max | 24 мкс | 25 мкс | 27 мкс | довідково |
| boot_power | BOOT: bus_wait max | — | 37 мкс | 2.31 мс | довідково |
| boot_power | BOOT: CPU max | 0 % | 0 % | 0 % | без змін |
| boot_power | BOOT: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| boot_power | BOOT: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| boot_power | BOOT: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| breakpoint | RATE_200: джитер IMU max | 65.1 мс | 1.03 мс | 1.04 мс | без змін |
| breakpoint | RATE_200: джитер IMU p99 | 100.0 мс | 1.00 мс | 1.00 мс | без змін |
| breakpoint | RATE_200: пропущені періоди IMU | 14 | 0 | 0 | без змін |
| breakpoint | RATE_200: LAT cmd avg | 32.7 мс | 1.92 мс | 229 мкс | **краще** |
| breakpoint | RATE_200: LAT cmd max | 64.7 мс | 3.60 мс | 236 мкс | **краще** |
| breakpoint | RATE_200: cmd max | 1.67 мс | 6.43 мс | 7.57 мс | довідково |
| breakpoint | RATE_200: imu max | 2.17 мс | 5.68 мс | 2.96 мс | довідково |
| breakpoint | RATE_200: pot max | 23 мкс | 61 мкс | 24 мкс | довідково |
| breakpoint | RATE_200: oled max | 62.8 мс | 145.3 мс | 94.5 мс | довідково |
| breakpoint | RATE_200: telem max | 2.62 мс | 35.0 мс | 10.1 мс | довідково |
| breakpoint | RATE_200: i2c_burst max | 1.73 мс | 5.29 мс | 1.82 мс | довідково |
| breakpoint | RATE_200: ctrl max | 37 мкс | 82 мкс | 180 мкс | довідково |
| breakpoint | RATE_200: oled_txn max | 3.53 мс | 10.5 мс | 1.47 мс | довідково |
| breakpoint | RATE_200: uart_line max | 2.58 мс | 34.9 мс | 8.99 мс | довідково |
| breakpoint | RATE_200: bus_wait max | — | 89478.4 мс | 2.48 мс | довідково |
| breakpoint | RATE_200: CPU max | 61 % | 85 % | 72 % | **краще** |
| breakpoint | RATE_200: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| breakpoint | RATE_200: OLED кадр/с | 4.9 | 4.9 | 4.9 | без змін |
| breakpoint | RATE_200: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| breakpoint | RATE_200: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| event_longop | EVENT_LONGOP: джитер IMU max | 1042.2 мс | 113.0 мс | 3.00 мс | **краще** |
| event_longop | EVENT_LONGOP: джитер IMU p99 | 100.0 мс | 5.00 мс | 2.00 мс | **краще** |
| event_longop | EVENT_LONGOP: пропущені періоди IMU | 433 | 76 | 0 | **краще** |
| event_longop | EVENT_LONGOP: LAT btn_db avg | 39.7 мс | 112 мкс | 363 мкс | **гірше** |
| event_longop | EVENT_LONGOP: LAT btn_db max | 879.8 мс | 243 мкс | 2.04 мс | **гірше** |
| event_longop | EVENT_LONGOP: LAT btn_edge avg | 91.7 мс | 51.6 мс | 52.0 мс | без змін |
| event_longop | EVENT_LONGOP: LAT btn_edge max | 932.9 мс | 53.2 мс | 56.2 мс | **гірше** |
| event_longop | EVENT_LONGOP: LAT cmd avg | 8.31 мс | 2.34 мс | 4.63 мс | **гірше** |
| event_longop | EVENT_LONGOP: LAT cmd max | 63.3 мс | 7.42 мс | 42.4 мс | **гірше** |
| event_longop | EVENT_LONGOP: LAT imu2pwm avg | 2.17 мс | 6.27 мс | 3.02 мс | **краще** |
| event_longop | EVENT_LONGOP: LAT imu2pwm max | 2.22 мс | 18.2 мс | 5.68 мс | **краще** |
| event_longop | EVENT_LONGOP: cmd max | 1033.9 мс | 89477.6 мс | 5.44 мс | довідково |
| event_longop | EVENT_LONGOP: btn max | 54.0 мс | 60.9 мс | 2.24 мс | довідково |
| event_longop | EVENT_LONGOP: imu max | 38.2 мс | 63.5 мс | 5.76 мс | довідково |
| event_longop | EVENT_LONGOP: pot max | 38 мкс | 80 мкс | 446 мкс | довідково |
| event_longop | EVENT_LONGOP: rec max | 84 мкс | 2.58 мс | 3.58 мс | довідково |
| event_longop | EVENT_LONGOP: play max | 8.29 мс | 35.7 мс | 4.50 мс | довідково |
| event_longop | EVENT_LONGOP: oled max | 64.6 мс | 246.4 мс | 390.5 мс | довідково |
| event_longop | EVENT_LONGOP: i2c_burst max | 34.8 мс | 60.0 мс | 2.77 мс | довідково |
| event_longop | EVENT_LONGOP: ctrl max | 168 мкс | 183 мкс | 2.96 мс | довідково |
| event_longop | EVENT_LONGOP: sd_write max | 4.00 мс | 4.13 мс | 14.1 мс | довідково |
| event_longop | EVENT_LONGOP: sd_read max | 4.94 мс | 9.27 мс | 14.5 мс | довідково |
| event_longop | EVENT_LONGOP: oled_txn max | 4.58 мс | 115.3 мс | 1.64 мс | довідково |
| event_longop | EVENT_LONGOP: uart_line max | — | 96.3 мс | 138.9 мс | довідково |
| event_longop | EVENT_LONGOP: long_op max | 1028.6 мс | 6593.6 мс | 6810.3 мс | довідково |
| event_longop | EVENT_LONGOP: bus_wait max | — | 89478.4 мс | 4.96 мс | довідково |
| event_longop | EVENT_LONGOP: CPU max | 99 % | 100 % | 100 % | без змін |
| event_longop | EVENT_LONGOP: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| event_longop | EVENT_LONGOP: журнал пропусків >25 мс | 7 | 0 | 0 | без змін |
| event_longop | EVENT_LONGOP: журнал макс. інтервал | 84 мс | 24 мс | 23 мс | без змін |
| event_longop | EVENT_LONGOP: OLED кадр/с | 4.9 | 5.0 | 4.2 | **гірше** |
| event_longop | EVENT_LONGOP: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 214.4 мс | без змін |
| event_longop | EVENT_LONGOP: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| event_longop | кнопка debounce→реакція median | 1.77 мс | 109 мкс | 283 мкс | **гірше** |
| event_longop | кнопка debounce→реакція max | 879.8 мс | 243 мкс | 2.04 мс | **гірше** |
| event_longop | довга операція dump max | 1028.7 мс | 6593.7 мс | 6813.8 мс | без змін |
| fault | FAULT: джитер IMU max | 990.4 мс | 125.0 мс | 21.1 мс | **краще** |
| fault | FAULT: джитер IMU p99 | 100.0 мс | — | 50.0 мс | довідково |
| fault | FAULT: пропущені періоди IMU | 27 | 23 | 22 | без змін |
| fault | FAULT: LAT cmd avg | 41.6 мс | 5.32 мс | 1.73 мс | **краще** |
| fault | FAULT: LAT cmd max | 100.9 мс | 20.6 мс | 3.18 мс | **краще** |
| fault | FAULT: cmd max | 2.33 мс | 28.3 мс | 26.2 мс | довідково |
| fault | FAULT: imu max | 25.1 мс | 75.1 мс | 3.14 мс | довідково |
| fault | FAULT: pot max | 36 мкс | 61 мкс | 24 мкс | довідково |
| fault | FAULT: oled max | 967.9 мс | 1215.1 мс | 365.4 мс | довідково |
| fault | FAULT: telem max | 2.62 мс | 54.8 мс | 97.6 мс | довідково |
| fault | FAULT: i2c_burst max | 22.1 мс | 74.9 мс | 21.9 мс | довідково |
| fault | FAULT: ctrl max | 24 мкс | 82 мкс | 165 мкс | довідково |
| fault | FAULT: oled_txn max | 54.0 мс | 79.0 мс | 1.49 мс | довідково |
| fault | FAULT: uart_line max | 2.59 мс | 54.7 мс | 25.9 мс | довідково |
| fault | FAULT: bus_wait max | — | 89478.4 мс | 22.9 мс | довідково |
| fault | FAULT: CPU max | 99 % | 100 % | 87 % | **краще** |
| fault | FAULT: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| fault | FAULT: OLED кадр/с | 3.6 | 4.3 | 4.9 | **краще** |
| fault | FAULT: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| fault | FAULT: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| fr12_noimu | NOIMU: джитер IMU max | 75.1 мс | 62 мкс | 1.42 мс | **гірше** |
| fr12_noimu | NOIMU: джитер IMU p99 | 100.0 мс | 100 мкс | 2.00 мс | **гірше** |
| fr12_noimu | NOIMU: пропущені періоди IMU | 11 | 0 | 0 | без змін |
| fr12_noimu | NOIMU: LAT cmd avg | 23.9 мс | 2.99 мс | 2.96 мс | без змін |
| fr12_noimu | NOIMU: LAT cmd max | 64.2 мс | 8.29 мс | 8.38 мс | без змін |
| fr12_noimu | NOIMU: cmd max | 9.82 мс | 10.8 мс | 1.38 мс | довідково |
| fr12_noimu | NOIMU: imu max | 104 мкс | 69 мкс | 235 мкс | довідково |
| fr12_noimu | NOIMU: pot max | 23 мкс | 22 мкс | 24 мкс | довідково |
| fr12_noimu | NOIMU: oled max | 62.9 мс | 72.3 мс | 147.7 мс | довідково |
| fr12_noimu | NOIMU: telem max | 2.60 мс | 6.07 мс | 152.5 мс | довідково |
| fr12_noimu | NOIMU: oled_txn max | 3.52 мс | 4.91 мс | 1.41 мс | довідково |
| fr12_noimu | NOIMU: uart_line max | 2.57 мс | 6.03 мс | 2.88 мс | довідково |
| fr12_noimu | NOIMU: CPU max | 39 % | 41 % | 29 % | **краще** |
| fr12_noimu | NOIMU: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| fr12_noimu | NOIMU: OLED кадр/с | 5.2 | 4.4 | 4.9 | **краще** |
| fr12_noimu | NOIMU: перший відлік IMU після скиду | 0 мкс | 0 мкс | 0 мкс | без змін |
| fr12_noimu | NOIMU: стек MSP виміряно | 724 Б | 592 Б | 584 Б | довідково |
| long_run | LONG_35s: джитер IMU max | 78.0 мс | 89.0 мс | 2.37 мс | **краще** |
| long_run | LONG_35s: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| long_run | LONG_35s: пропущені періоди IMU | 181 | 1 | 0 | **краще** |
| long_run | LONG_35s: LAT cmd avg | 24.4 мс | 2.70 мс | 4.14 мс | **гірше** |
| long_run | LONG_35s: LAT cmd max | 71.2 мс | 4.92 мс | 5.31 мс | **гірше** |
| long_run | LONG_35s: LAT imu2pwm avg | 2.17 мс | 3.42 мс | 3.00 мс | **краще** |
| long_run | LONG_35s: LAT imu2pwm max | 2.28 мс | 6.09 мс | 3.16 мс | **краще** |
| long_run | LONG_35s: cmd max | 5.09 мс | 10.1 мс | 9.74 мс | довідково |
| long_run | LONG_35s: imu max | 2.35 мс | 39.4 мс | 3.43 мс | довідково |
| long_run | LONG_35s: pot max | 36 мкс | 61 мкс | 24 мкс | довідково |
| long_run | LONG_35s: rec max | 14.0 мс | 30.1 мс | 45.6 мс | довідково |
| long_run | LONG_35s: oled max | 63.0 мс | 195.1 мс | 399.6 мс | довідково |
| long_run | LONG_35s: telem max | 3.05 мс | 67.1 мс | 414.1 мс | довідково |
| long_run | LONG_35s: i2c_burst max | 1.73 мс | 36.0 мс | 1.93 мс | довідково |
| long_run | LONG_35s: ctrl max | 170 мкс | 202 мкс | 378 мкс | довідково |
| long_run | LONG_35s: sd_write max | 3.99 мс | 9.36 мс | 14.7 мс | довідково |
| long_run | LONG_35s: oled_txn max | 3.54 мс | 41.2 мс | 1.65 мс | довідково |
| long_run | LONG_35s: uart_line max | 3.00 мс | 67.0 мс | 13.7 мс | довідково |
| long_run | LONG_35s: bus_wait max | — | 89478.4 мс | 2.70 мс | довідково |
| long_run | LONG_35s: CPU max | 65 % | 92 % | 95 % | без змін |
| long_run | LONG_35s: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| long_run | LONG_35s: журнал пропусків >25 мс | 175 | 2 | 6 | **гірше** |
| long_run | LONG_35s: журнал макс. інтервал | 82 мс | 72 мс | 28 мс | **краще** |
| long_run | LONG_35s: OLED кадр/с | 4.9 | 4.9 | 2.5 | **гірше** |
| long_run | LONG_35s: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| long_run | LONG_35s: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| long_run | LONG_70s: джитер IMU max | 124.9 мс | 89.0 мс | 2.52 мс | **краще** |
| long_run | LONG_70s: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| long_run | LONG_70s: пропущені періоди IMU | 364 | 5 | 0 | **краще** |
| long_run | LONG_70s: LAT cmd avg | 25.0 мс | 2.44 мс | 5.07 мс | **гірше** |
| long_run | LONG_70s: LAT cmd max | 71.2 мс | 4.92 мс | 7.64 мс | **гірше** |
| long_run | LONG_70s: LAT imu2pwm avg | 2.17 мс | 3.40 мс | 3.00 мс | **краще** |
| long_run | LONG_70s: LAT imu2pwm max | 2.30 мс | 6.09 мс | 3.16 мс | **краще** |
| long_run | LONG_70s: cmd max | 127.5 мс | 279.5 мс | 440.0 мс | довідково |
| long_run | LONG_70s: imu max | 2.37 мс | 39.4 мс | 3.43 мс | довідково |
| long_run | LONG_70s: pot max | 36 мкс | 62 мкс | 24 мкс | довідково |
| long_run | LONG_70s: rec max | 14.0 мс | 30.4 мс | 50.0 мс | довідково |
| long_run | LONG_70s: oled max | 63.0 мс | 466.8 мс | 715.3 мс | довідково |
| long_run | LONG_70s: telem max | 3.05 мс | 67.1 мс | 414.1 мс | довідково |
| long_run | LONG_70s: i2c_burst max | 1.73 мс | 36.0 мс | 1.93 мс | довідково |
| long_run | LONG_70s: ctrl max | 170 мкс | 202 мкс | 380 мкс | довідково |
| long_run | LONG_70s: sd_write max | 3.99 мс | 9.36 мс | 14.9 мс | довідково |
| long_run | LONG_70s: oled_txn max | 3.54 мс | 295.8 мс | 1.65 мс | довідково |
| long_run | LONG_70s: uart_line max | 3.01 мс | 67.0 мс | 16.9 мс | довідково |
| long_run | LONG_70s: bus_wait max | — | 89478.4 мс | 2.71 мс | довідково |
| long_run | LONG_70s: CPU max | 71 % | 100 % | 95 % | без змін |
| long_run | LONG_70s: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| long_run | LONG_70s: журнал пропусків >25 мс | 352 | 9 | 12 | **гірше** |
| long_run | LONG_70s: журнал макс. інтервал | 140 мс | 108 мс | 28 мс | **краще** |
| long_run | LONG_70s: OLED кадр/с | 5.0 | 4.9 | 2.5 | **гірше** |
| long_run | LONG_70s: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| long_run | LONG_70s: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| long_run | LONG_105s: джитер IMU max | 126.0 мс | 89.0 мс | 2.53 мс | **краще** |
| long_run | LONG_105s: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| long_run | LONG_105s: пропущені періоди IMU | 547 | 13 | 0 | **краще** |
| long_run | LONG_105s: LAT cmd avg | 27.7 мс | 1.80 мс | 3.98 мс | **гірше** |
| long_run | LONG_105s: LAT cmd max | 71.2 мс | 4.92 мс | 7.64 мс | **гірше** |
| long_run | LONG_105s: LAT imu2pwm avg | 2.17 мс | 3.41 мс | 3.00 мс | **краще** |
| long_run | LONG_105s: LAT imu2pwm max | 2.30 мс | 8.19 мс | 3.18 мс | **краще** |
| long_run | LONG_105s: cmd max | 128.5 мс | 289.6 мс | 444.7 мс | довідково |
| long_run | LONG_105s: imu max | 2.37 мс | 39.5 мс | 3.43 мс | довідково |
| long_run | LONG_105s: pot max | 38 мкс | 64 мкс | 24 мкс | довідково |
| long_run | LONG_105s: rec max | 14.0 мс | 30.4 мс | 50.0 мс | довідково |
| long_run | LONG_105s: oled max | 63.0 мс | 466.8 мс | 785.4 мс | довідково |
| long_run | LONG_105s: telem max | 3.06 мс | 67.1 мс | 414.1 мс | довідково |
| long_run | LONG_105s: i2c_burst max | 1.73 мс | 36.0 мс | 1.93 мс | довідково |
| long_run | LONG_105s: ctrl max | 171 мкс | 218 мкс | 389 мкс | довідково |
| long_run | LONG_105s: sd_write max | 3.99 мс | 9.36 мс | 14.9 мс | довідково |
| long_run | LONG_105s: oled_txn max | 3.54 мс | 295.8 мс | 1.65 мс | довідково |
| long_run | LONG_105s: uart_line max | 3.03 мс | 67.0 мс | 16.9 мс | довідково |
| long_run | LONG_105s: bus_wait max | — | 89478.4 мс | 2.79 мс | довідково |
| long_run | LONG_105s: CPU max | 71 % | 100 % | 96 % | без змін |
| long_run | LONG_105s: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| long_run | LONG_105s: журнал пропусків >25 мс | 528 | 22 | 20 | **краще** |
| long_run | LONG_105s: журнал макс. інтервал | 140 мс | 114 мс | 28 мс | **краще** |
| long_run | LONG_105s: OLED кадр/с | 5.0 | 4.9 | 2.5 | **гірше** |
| long_run | LONG_105s: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| long_run | LONG_105s: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| longop | LONGOP: джитер IMU max | 1410.6 мс | 89.0 мс | 2.16 мс | **краще** |
| longop | LONGOP: джитер IMU p99 | — | 50.0 мс | 5.00 мс | **краще** |
| longop | LONGOP: пропущені періоди IMU | 14 | 125 | 0 | **краще** |
| longop | LONGOP: LAT cmd avg | 13.7 мс | 3.14 мс | 8.84 мс | **гірше** |
| longop | LONGOP: LAT cmd max | 70.1 мс | 6.78 мс | 38.2 мс | **гірше** |
| longop | LONGOP: LAT imu2pwm avg | 2.17 мс | 2.15 мс | 3.00 мс | **гірше** |
| longop | LONGOP: LAT imu2pwm max | 2.21 мс | 2.32 мс | 3.02 мс | **гірше** |
| longop | LONGOP: cmd max | 1413.3 мс | 89477.6 мс | 4.88 мс | довідково |
| longop | LONGOP: imu max | 2.28 мс | 39.5 мс | 3.16 мс | довідково |
| longop | LONGOP: pot max | 36 мкс | 61 мкс | 24 мкс | довідково |
| longop | LONGOP: oled max | 62.9 мс | 232.6 мс | 389.8 мс | довідково |
| longop | LONGOP: telem max | 3.04 мс | 101.2 мс | 17.1 мс | довідково |
| longop | LONGOP: i2c_burst max | 1.63 мс | 36.0 мс | 1.93 мс | довідково |
| longop | LONGOP: ctrl max | 169 мкс | 140 мкс | 284 мкс | довідково |
| longop | LONGOP: sd_read max | 3.78 мс | 159.3 мс | 14.2 мс | довідково |
| longop | LONGOP: oled_txn max | 3.53 мс | 89.8 мс | 1.48 мс | довідково |
| longop | LONGOP: uart_line max | 3.01 мс | 101.1 мс | 24.2 мс | довідково |
| longop | LONGOP: long_op max | 1404.3 мс | 33809.0 мс | 5598.7 мс | довідково |
| longop | LONGOP: bus_wait max | — | 89478.4 мс | 2.56 мс | довідково |
| longop | LONGOP: CPU max | 99 % | 100 % | 100 % | без змін |
| longop | LONGOP: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| longop | LONGOP: журнал пропусків >25 мс | 0 | 0 | 0 | без змін |
| longop | LONGOP: журнал макс. інтервал | 0 мс | 0 мс | 0 мс | без змін |
| longop | LONGOP: OLED кадр/с | 1.6 | 5.0 | 4.9 | без змін |
| longop | LONGOP: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 214.4 мс | без змін |
| longop | LONGOP: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| longop | довга операція dump max | 1028.2 мс | 7612.4 мс | 5598.8 мс | **краще** |
| longop | довга операція calib max | 1404.4 мс | 33809.1 мс | 3414.6 мс | **краще** |
| s1_idle | S1: джитер IMU max | 66.2 мс | 90.0 мс | 2.06 мс | **краще** |
| s1_idle | S1: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| s1_idle | S1: пропущені періоди IMU | 50 | 2 | 0 | **краще** |
| s1_idle | S1: LAT cmd avg | 32.9 мс | 209 мкс | 2.33 мс | **гірше** |
| s1_idle | S1: LAT cmd max | 63.9 мс | 273 мкс | 3.44 мс | **гірше** |
| s1_idle | S1: cmd max | 1.48 мс | 1.57 мс | 4.63 мс | довідково |
| s1_idle | S1: imu max | 2.17 мс | 40.2 мс | 3.09 мс | довідково |
| s1_idle | S1: pot max | 23 мкс | 22 мкс | 24 мкс | довідково |
| s1_idle | S1: oled max | 62.9 мс | 162.1 мс | 94.5 мс | довідково |
| s1_idle | S1: telem max | 2.71 мс | 43.0 мс | 10.2 мс | довідково |
| s1_idle | S1: i2c_burst max | 1.73 мс | 35.0 мс | 1.85 мс | довідково |
| s1_idle | S1: ctrl max | 24 мкс | 63 мкс | 180 мкс | довідково |
| s1_idle | S1: oled_txn max | 3.53 мс | 41.5 мс | 1.34 мс | довідково |
| s1_idle | S1: uart_line max | 2.68 мс | 43.0 мс | 8.98 мс | довідково |
| s1_idle | S1: bus_wait max | — | 89478.4 мс | 2.48 мс | довідково |
| s1_idle | S1: CPU max | 61 % | 85 % | 73 % | **краще** |
| s1_idle | S1: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| s1_idle | S1: OLED кадр/с | 4.9 | 4.9 | 4.9 | без змін |
| s1_idle | S1: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| s1_idle | S1: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| s2_nominal | S2_rec: джитер IMU max | 77.3 мс | 91.0 мс | 2.52 мс | **краще** |
| s2_nominal | S2_rec: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| s2_nominal | S2_rec: пропущені періоди IMU | 108 | 5 | 0 | **краще** |
| s2_nominal | S2_rec: LAT btn_db avg | 14.4 мс | 109 мкс | 197 мкс | **гірше** |
| s2_nominal | S2_rec: LAT btn_db max | 14.4 мс | 109 мкс | 197 мкс | **гірше** |
| s2_nominal | S2_rec: LAT btn_edge avg | 66.4 мс | 53.2 мс | 52.9 мс | без змін |
| s2_nominal | S2_rec: LAT btn_edge max | 66.4 мс | 53.2 мс | 52.9 мс | без змін |
| s2_nominal | S2_rec: LAT cmd avg | 1.09 мс | 3.42 мс | 2.41 мс | **краще** |
| s2_nominal | S2_rec: LAT cmd max | 1.86 мс | 6.44 мс | 6.58 мс | без змін |
| s2_nominal | S2_rec: LAT imu2pwm avg | 2.18 мс | 3.38 мс | 3.01 мс | **краще** |
| s2_nominal | S2_rec: LAT imu2pwm max | 2.23 мс | 6.08 мс | 3.21 мс | **краще** |
| s2_nominal | S2_rec: cmd max | 10.0 мс | 23.6 мс | 8.75 мс | довідково |
| s2_nominal | S2_rec: btn max | 10.3 мс | 10.5 мс | 2.09 мс | довідково |
| s2_nominal | S2_rec: imu max | 2.30 мс | 41.3 мс | 3.90 мс | довідково |
| s2_nominal | S2_rec: pot max | 25 мкс | 61 мкс | 77 мкс | довідково |
| s2_nominal | S2_rec: rec max | 14.0 мс | 29.8 мс | 49.8 мс | довідково |
| s2_nominal | S2_rec: oled max | 63.0 мс | 194.8 мс | 385.1 мс | довідково |
| s2_nominal | S2_rec: telem max | 3.04 мс | 65.0 мс | 359.8 мс | довідково |
| s2_nominal | S2_rec: i2c_burst max | 1.64 мс | 38.0 мс | 1.90 мс | довідково |
| s2_nominal | S2_rec: ctrl max | 171 мкс | 203 мкс | 403 мкс | довідково |
| s2_nominal | S2_rec: sd_write max | 3.99 мс | 9.30 мс | 14.8 мс | довідково |
| s2_nominal | S2_rec: oled_txn max | 3.54 мс | 45.1 мс | 1.56 мс | довідково |
| s2_nominal | S2_rec: uart_line max | 3.00 мс | 54.9 мс | 20.2 мс | довідково |
| s2_nominal | S2_rec: bus_wait max | — | 89478.4 мс | 3.40 мс | довідково |
| s2_nominal | S2_rec: CPU max | 66 % | 93 % | 96 % | без змін |
| s2_nominal | S2_rec: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| s2_nominal | S2_rec: журнал пропусків >25 мс | 104 | 7 | 0 | **краще** |
| s2_nominal | S2_rec: журнал макс. інтервал | 82 мс | 109 мс | 25 мс | **краще** |
| s2_nominal | S2_rec: OLED кадр/с | 4.9 | 4.9 | 2.6 | **гірше** |
| s2_nominal | S2_rec: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| s2_nominal | S2_rec: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| s2_nominal | S2_play: джитер IMU max | 60.3 мс | 110.0 мс | 2.85 мс | **краще** |
| s2_nominal | S2_play: джитер IMU p99 | 100.0 мс | 1.00 мс | 2.00 мс | **гірше** |
| s2_nominal | S2_play: пропущені періоди IMU | 106 | 1 | 0 | **краще** |
| s2_nominal | S2_play: LAT btn_db avg | 18.7 мс | 109 мкс | 188 мкс | **гірше** |
| s2_nominal | S2_play: LAT btn_db max | 18.7 мс | 109 мкс | 188 мкс | **гірше** |
| s2_nominal | S2_play: LAT btn_edge avg | 70.4 мс | 52.1 мс | 51.3 мс | без змін |
| s2_nominal | S2_play: LAT btn_edge max | 70.4 мс | 52.1 мс | 51.3 мс | без змін |
| s2_nominal | S2_play: LAT cmd avg | 4.07 мс | 8.71 мс | 12.1 мс | **гірше** |
| s2_nominal | S2_play: LAT cmd max | 6.31 мс | 14.0 мс | 20.6 мс | **гірше** |
| s2_nominal | S2_play: cmd max | 1.58 мс | 4.45 мс | 4.80 мс | довідково |
| s2_nominal | S2_play: btn max | 54.4 мс | 55.5 мс | 2.10 мс | довідково |
| s2_nominal | S2_play: imu max | 2.10 мс | 60.2 мс | 3.41 мс | довідково |
| s2_nominal | S2_play: pot max | 36 мкс | 22 мкс | 24 мкс | довідково |
| s2_nominal | S2_play: rec max | — | 27 мкс | 29 мкс | довідково |
| s2_nominal | S2_play: play max | 13.8 мс | 28.5 мс | 44.9 мс | довідково |
| s2_nominal | S2_play: oled max | 63.0 мс | 566.5 мс | 1025.5 мс | довідково |
| s2_nominal | S2_play: telem max | 3.07 мс | 72.9 мс | 274.9 мс | довідково |
| s2_nominal | S2_play: i2c_burst max | 1.63 мс | 56.8 мс | 1.94 мс | довідково |
| s2_nominal | S2_play: ctrl max | — | 25 мкс | 27 мкс | довідково |
| s2_nominal | S2_play: sd_write max | 4.15 мс | 4.09 мс | 10.8 мс | довідково |
| s2_nominal | S2_play: sd_read max | 3.78 мс | 8.73 мс | 10.7 мс | довідково |
| s2_nominal | S2_play: oled_txn max | 3.54 мс | 364.9 мс | 1.70 мс | довідково |
| s2_nominal | S2_play: uart_line max | 3.04 мс | 72.8 мс | 28.5 мс | довідково |
| s2_nominal | S2_play: bus_wait max | — | 89478.4 мс | 2.79 мс | довідково |
| s2_nominal | S2_play: CPU max | 66 % | 100 % | 95 % | без змін |
| s2_nominal | S2_play: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| s2_nominal | S2_play: журнал пропусків >25 мс | 0 | 0 | 0 | без змін |
| s2_nominal | S2_play: журнал макс. інтервал | 0 мс | 21 мс | 21 мс | без змін |
| s2_nominal | S2_play: OLED кадр/с | 4.9 | 5.1 | 4.6 | **гірше** |
| s2_nominal | S2_play: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| s2_nominal | S2_play: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| s2_nominal | кнопка debounce→реакція median | 17.1 мс | 109 мкс | 197 мкс | **гірше** |
| s2_nominal | кнопка debounce→реакція max | 18.7 мс | 109 мкс | 251 мкс | **гірше** |
| s3_worst | S3: джитер IMU max | 593.8 мс | 114.0 мс | 3.48 мс | **краще** |
| s3_worst | S3: джитер IMU p99 | 100.0 мс | 5.00 мс | 2.00 мс | **краще** |
| s3_worst | S3: пропущені періоди IMU | 233 | 33 | 0 | **краще** |
| s3_worst | S3: LAT btn_db avg | 20.0 мс | 108 мкс | 587 мкс | **гірше** |
| s3_worst | S3: LAT btn_db max | 82.2 мс | 109 мкс | 1.98 мс | **гірше** |
| s3_worst | S3: LAT btn_edge avg | 72.2 мс | 51.9 мс | 52.9 мс | без змін |
| s3_worst | S3: LAT btn_edge max | 133.0 мс | 54.1 мс | 55.5 мс | без змін |
| s3_worst | S3: LAT cmd avg | 37.5 мс | 26.8 мс | 9.81 мс | **краще** |
| s3_worst | S3: LAT cmd max | 106.1 мс | 73.1 мс | 70.5 мс | без змін |
| s3_worst | S3: LAT imu2pwm avg | 2.18 мс | 3.49 мс | 3.03 мс | **краще** |
| s3_worst | S3: LAT imu2pwm max | 5.29 мс | 18.6 мс | 5.77 мс | **краще** |
| s3_worst | S3: cmd max | 596.4 мс | 33.6 мс | 7.18 мс | довідково |
| s3_worst | S3: btn max | 54.3 мс | 57.5 мс | 2.29 мс | довідково |
| s3_worst | S3: imu max | 38.8 мс | 64.6 мс | 5.85 мс | довідково |
| s3_worst | S3: pot max | 39 мкс | 61 мкс | 82 мкс | довідково |
| s3_worst | S3: rec max | 111 мкс | 2.70 мс | 3.59 мс | довідково |
| s3_worst | S3: play max | 8.27 мс | 25.4 мс | 14.0 мс | довідково |
| s3_worst | S3: oled max | 64.3 мс | 334.3 мс | 750.2 мс | довідково |
| s3_worst | S3: telem max | 4.28 мс | 165.6 мс | 984.1 мс | довідково |
| s3_worst | S3: i2c_burst max | 35.3 мс | 61.5 мс | 2.31 мс | довідково |
| s3_worst | S3: ctrl max | 606 мкс | 525 мкс | 2.94 мс | довідково |
| s3_worst | S3: sd_write max | 4.00 мс | 5.15 мс | 19.4 мс | довідково |
| s3_worst | S3: sd_read max | 3.78 мс | 5.65 мс | 19.5 мс | довідково |
| s3_worst | S3: oled_txn max | 4.30 мс | 160.3 мс | 1.68 мс | довідково |
| s3_worst | S3: uart_line max | 4.24 мс | 165.5 мс | 32.4 мс | довідково |
| s3_worst | S3: long_op max | 591.2 мс | — | 16825.6 мс | довідково |
| s3_worst | S3: bus_wait max | — | 89478.4 мс | 5.04 мс | довідково |
| s3_worst | S3: CPU max | 91 % | 100 % | 100 % | без змін |
| s3_worst | S3: UART RX відкинуто | 0 Б | 0 Б | 129 Б | **гірше** |
| s3_worst | S3: журнал пропусків >25 мс | 4 | 0 | 0 | без змін |
| s3_worst | S3: журнал макс. інтервал | 90 мс | 23 мс | 22 мс | без змін |
| s3_worst | S3: OLED кадр/с | 4.9 | 4.7 | 2.0 | **гірше** |
| s3_worst | S3: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 214.4 мс | без змін |
| s3_worst | S3: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| s3_worst | кнопка debounce→реакція median | 11.4 мс | 109 мкс | 322 мкс | **гірше** |
| s3_worst | кнопка debounce→реакція max | 82.2 мс | 109 мкс | 1.98 мс | **гірше** |
| s3_worst | довга операція dump max | 591.3 мс | — | 16829.2 мс | довідково |
| uart_flood | FLOOD_idle: джитер IMU max | 70.2 мс | 1.03 мс | 2.16 мс | **гірше** |
| uart_flood | FLOOD_idle: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| uart_flood | FLOOD_idle: пропущені періоди IMU | 20 | 0 | 0 | без змін |
| uart_flood | FLOOD_idle: LAT cmd avg | 25.2 мс | 21.7 мс | 16.1 мс | **краще** |
| uart_flood | FLOOD_idle: LAT cmd max | 53.8 мс | 60.8 мс | 45.6 мс | **краще** |
| uart_flood | FLOOD_idle: cmd max | 9.95 мс | 22.8 мс | 8.30 мс | довідково |
| uart_flood | FLOOD_idle: imu max | 2.27 мс | 5.63 мс | 3.14 мс | довідково |
| uart_flood | FLOOD_idle: pot max | 32 мкс | 22 мкс | 24 мкс | довідково |
| uart_flood | FLOOD_idle: oled max | 62.9 мс | — | 395.0 мс | довідково |
| uart_flood | FLOOD_idle: i2c_burst max | 1.63 мс | 5.15 мс | 1.87 мс | довідково |
| uart_flood | FLOOD_idle: ctrl max | 170 мкс | 46 мкс | 208 мкс | довідково |
| uart_flood | FLOOD_idle: oled_txn max | 3.53 мс | 480.0 мс | 1.57 мс | довідково |
| uart_flood | FLOOD_idle: bus_wait max | — | 89477.5 мс | 2.48 мс | довідково |
| uart_flood | FLOOD_idle: CPU max | 0 % | 0 % | 0 % | без змін |
| uart_flood | FLOOD_idle: UART RX відкинуто | 11 Б | 6 Б | 126 Б | **гірше** |
| uart_flood | FLOOD_idle: журнал пропусків >25 мс | 0 | 0 | 0 | без змін |
| uart_flood | FLOOD_idle: журнал макс. інтервал | 0 мс | 0 мс | 0 мс | без змін |
| uart_flood | FLOOD_idle: OLED кадр/с | 5.4 | — | 6.4 | довідково |
| uart_flood | FLOOD_idle: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 214.4 мс | без змін |
| uart_flood | FLOOD_idle: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| uart_flood | FLOOD_longop: джитер IMU max | 302.0 мс | 95.0 мс | 2.03 мс | **краще** |
| uart_flood | FLOOD_longop: джитер IMU p99 | 100.0 мс | 2.00 мс | 2.00 мс | без змін |
| uart_flood | FLOOD_longop: пропущені періоди IMU | 62 | 5 | 0 | **краще** |
| uart_flood | FLOOD_longop: LAT cmd avg | 193.2 мс | 25.2 мс | 84.2 мс | **гірше** |
| uart_flood | FLOOD_longop: LAT cmd max | 376.2 мс | 68.5 мс | 194.5 мс | **гірше** |
| uart_flood | FLOOD_longop: cmd max | 302.9 мс | 29.2 мс | 5.41 мс | довідково |
| uart_flood | FLOOD_longop: imu max | 2.15 мс | 45.5 мс | 3.55 мс | довідково |
| uart_flood | FLOOD_longop: pot max | 36 мкс | 61 мкс | 24 мкс | довідково |
| uart_flood | FLOOD_longop: oled max | 62.9 мс | 1235.6 мс | 463.6 мс | довідково |
| uart_flood | FLOOD_longop: i2c_burst max | 1.63 мс | 36.0 мс | 1.96 мс | довідково |
| uart_flood | FLOOD_longop: ctrl max | 37 мкс | 46 мкс | 208 мкс | довідково |
| uart_flood | FLOOD_longop: sd_read max | 3.78 мс | 1395.7 мс | 14.1 мс | довідково |
| uart_flood | FLOOD_longop: oled_txn max | 3.54 мс | 409.5 мс | 1.37 мс | довідково |
| uart_flood | FLOOD_longop: uart_line max | — | — | 24.1 мс | довідково |
| uart_flood | FLOOD_longop: long_op max | 297.9 мс | 3373.6 мс | 1664.3 мс | довідково |
| uart_flood | FLOOD_longop: bus_wait max | — | 89478.4 мс | 2.96 мс | довідково |
| uart_flood | FLOOD_longop: CPU max | 86 % | 100 % | 100 % | без змін |
| uart_flood | FLOOD_longop: UART RX відкинуто | 470 Б | 438 Б | 735 Б | **гірше** |
| uart_flood | FLOOD_longop: журнал пропусків >25 мс | 0 | 0 | 0 | без змін |
| uart_flood | FLOOD_longop: журнал макс. інтервал | 0 мс | 0 мс | 0 мс | без змін |
| uart_flood | FLOOD_longop: OLED кадр/с | 3.6 | 5.3 | 4.3 | **гірше** |
| uart_flood | FLOOD_longop: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 214.4 мс | без змін |
| uart_flood | FLOOD_longop: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| uart_flood | довга операція dump max | 298.0 мс | 3373.7 мс | 1664.4 мс | **краще** |
| vcd_btn | VCD: джитер IMU max | 1462.6 мс | 89.0 мс | 4.60 мс | **краще** |
| vcd_btn | VCD: джитер IMU p99 | 100.0 мс | 50.0 мс | 5.00 мс | **краще** |
| vcd_btn | VCD: пропущені періоди IMU | 50 | 29 | 0 | **краще** |
| vcd_btn | VCD: LAT btn_db avg | 551.2 мс | 108 мкс | 239 мкс | **гірше** |
| vcd_btn | VCD: LAT btn_db max | 1335.9 мс | 109 мкс | 285 мкс | **гірше** |
| vcd_btn | VCD: LAT btn_edge avg | 603.3 мс | 52.3 мс | 51.9 мс | без змін |
| vcd_btn | VCD: LAT btn_edge max | 1386.5 мс | 54.1 мс | 53.3 мс | без змін |
| vcd_btn | VCD: LAT cmd avg | 15.9 мс | 7.21 мс | 3.15 мс | **краще** |
| vcd_btn | VCD: LAT cmd max | 71.2 мс | 44.6 мс | 8.69 мс | **краще** |
| vcd_btn | VCD: LAT imu2pwm avg | 2.17 мс | 3.39 мс | 3.02 мс | **краще** |
| vcd_btn | VCD: LAT imu2pwm max | 2.27 мс | 36.3 мс | 4.08 мс | **краще** |
| vcd_btn | VCD: cmd max | 1446.9 мс | 69.8 мс | 74.2 мс | довідково |
| vcd_btn | VCD: btn max | 52.4 мс | 54.5 мс | 2.13 мс | довідково |
| vcd_btn | VCD: imu max | 37.5 мс | 56.7 мс | 5.49 мс | довідково |
| vcd_btn | VCD: pot max | 36 мкс | 61 мкс | 77 мкс | довідково |
| vcd_btn | VCD: rec max | 170 мкс | 69 мкс | 3.56 мс | довідково |
| vcd_btn | VCD: play max | 7.93 мс | 15.5 мс | 4.44 мс | довідково |
| vcd_btn | VCD: oled max | 63.0 мс | 242.8 мс | 395.5 мс | довідково |
| vcd_btn | VCD: i2c_burst max | 34.4 мс | 36.0 мс | 2.71 мс | довідково |
| vcd_btn | VCD: ctrl max | 168 мкс | 211 мкс | 2.68 мс | довідково |
| vcd_btn | VCD: sd_write max | 3.99 мс | 9.19 мс | 14.4 мс | довідково |
| vcd_btn | VCD: sd_read max | 3.83 мс | 5.38 мс | 10.5 мс | довідково |
| vcd_btn | VCD: oled_txn max | 3.54 мс | 109.4 мс | 1.61 мс | довідково |
| vcd_btn | VCD: uart_line max | 2.46 мс | — | 28.7 мс | довідково |
| vcd_btn | VCD: long_op max | 1437.9 мс | — | 3794.3 мс | довідково |
| vcd_btn | VCD: bus_wait max | — | 89478.4 мс | 4.20 мс | довідково |
| vcd_btn | VCD: CPU max | 96 % | 99 % | 97 % | без змін |
| vcd_btn | VCD: UART RX відкинуто | 0 Б | 0 Б | 0 Б | без змін |
| vcd_btn | VCD: журнал пропусків >25 мс | 3 | 6 | 1 | **краще** |
| vcd_btn | VCD: журнал макс. інтервал | 79 мс | 51 мс | 29 мс | **краще** |
| vcd_btn | VCD: OLED кадр/с | 3.3 | 4.8 | 3.6 | **гірше** |
| vcd_btn | VCD: перший відлік IMU після скиду | 209.0 мс | 218.1 мс | 213.8 мс | без змін |
| vcd_btn | VCD: стек MSP виміряно | 724 Б | 576 Б | 584 Б | довідково |
| vcd_btn | кнопка debounce→реакція median | 966.7 мс | 109 мкс | 241 мкс | **гірше** |
| vcd_btn | кнопка debounce→реакція max | 1335.9 мс | 109 мкс | 285 мкс | **гірше** |
| vcd_btn | довга операція calib max | 1438.0 мс | — | 3794.3 мс | довідково |

## Сценарії QP/C (§8, §9.2–9.3)

### busblock.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    NOTE BB_0;
    STAT name=cmd n=2 min_us=1276 avg_us=3026 max_us=4776
    STAT name=imu n=609 min_us=2671 avg_us=2779 max_us=3079
    STAT name=pot n=61 min_us=24 avg_us=24 max_us=24
    STAT name=oled n=13 min_us=4531 avg_us=53302 max_us=360444
    STAT name=telem n=27 min_us=6484 avg_us=23238 max_us=374571
    STAT name=i2c_burst n=623 min_us=1713 avg_us=1716 max_us=1866
    STAT name=ctrl n=626 min_us=27 avg_us=29 max_us=179
    STAT name=oled_txn n=119 min_us=1003 avg_us=1241 max_us=1438
    STAT name=uart_line n=27 min_us=5548 avg_us=6009 max_us=9081
    STAT name=bus_wait n=637 min_us=2311 avg_us=2321 max_us=2467
    LAT name=cmd n=2 min_us=1235 avg_us=2281 max_us=3327
    JIT name=imu period_us=5000 n=642 min_us=-1919 max_us=2133 p99_us=2000 missed=0
    LOAD last_pct=71 min_pct=71 max_pct=83 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=652 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=1/20
    QUEUE Logger max_used=0/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=0/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=15/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=5/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP busblock 5 t_us=3645213
    NOTE BB_5;
    STAT name=cmd n=2 min_us=2396 avg_us=2548 max_us=2700
    STAT name=imu n=287 min_us=460 avg_us=990 max_us=5846
    STAT name=pot n=61 min_us=24 avg_us=24 max_us=24
    STAT name=oled n=13 min_us=1141 avg_us=87433 max_us=448850
    STAT name=telem n=30 min_us=3344 avg_us=4680 max_us=7015
    STAT name=i2c_burst n=291 min_us=1714 avg_us=1735 max_us=1869
    STAT name=ctrl n=292 min_us=27 avg_us=27 max_us=27
    STAT name=oled_txn n=51 min_us=1001 avg_us=1189 max_us=1254
    STAT name=uart_line n=30 min_us=2385 avg_us=3637 max_us=5176
    STAT name=bus_wait n=295 min_us=5182 avg_us=6295 max_us=12352
    LAT name=cmd n=2 min_us=220 avg_us=223 max_us=227
    JIT name=imu period_us=5000 n=623 min_us=-2165 max_us=1457 p99_us=5000 missed=0
    LOAD last_pct=42 min_pct=42 max_pct=42 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=987 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0
    OSTICK n=3191 min_ns=29645 avg_ns=53895 max_ns=141500
    CTXSW n=2590 per_s=863
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=1/20
    QUEUE Logger max_used=0/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=0/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=15/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=5/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP busblock 0 t_us=7074720

### calibto.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    QP calibto 100 t_us=210246
    EVT t_us=220663 name=calib_start
    CALIB timeout n=8 late_us=92
    EVT t_us=344600 name=calib_done dur_us=123976

### calibto_f9db5de.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=7c8eab6c-f9db5de | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    QP calibto 100 t_us=211242
    EVT t_us=225079 name=calib_start
    CALIB timeout n=8 late_us=1238
    EVT t_us=350765 name=calib_done dur_us=125726
    EVT t_us=369633 name=late_bus_done ignored
    EVT t_us=881621 name=calib_start
    CALIB timeout n=9 late_us=860
    EVT t_us=1434638 name=calib_done dur_us=553057
    QP calibto 0 t_us=1516234
    EVT t_us=1526718 name=calib_start
    CALIB n=200 bias_mdps=0,0,0
    EVT t_us=9260712 name=calib_done dur_us=7734033
    CALIBTO;
    STAT name=cmd n=7 min_us=207 avg_us=4177 max_us=9724
    STAT name=imu n=1825 min_us=2669 avg_us=2842 max_us=3090
    STAT name=pot n=182 min_us=24 avg_us=24 max_us=24
    STAT name=oled n=15 min_us=406139 avg_us=411673 max_us=420793
    STAT name=telem n=90 min_us=6418 avg_us=10209 max_us=20169
    STAT name=i2c_burst n=2057 min_us=1713 avg_us=1724 max_us=1917
    STAT name=ctrl n=1843 min_us=27 avg_us=32 max_us=312
    STAT name=oled_txn n=1020 min_us=998 avg_us=1240 max_us=1508
    STAT name=uart_line n=101 min_us=1078 avg_us=7519 max_us=14411
    STAT name=long_op n=3 min_us=125649 avg_us=2804194 max_us=7733953
    STAT name=bus_wait n=1857 min_us=2311 avg_us=2333 max_us=2545
    LAT name=cmd n=8 min_us=232 avg_us=3592 max_us=11020
    JIT name=imu period_us=5000 n=1863 min_us=-1988 max_us=3160 p99_us=5000 missed=0
    LOAD last_pct=98 min_pct=95 max_pct=98 windows=9
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=1873 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0

### flood.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    NOTE FLOOD_margin;
    STAT name=cmd n=13 min_us=114 avg_us=1890 max_us=9333
    STAT name=imu n=409 min_us=2735 avg_us=2783 max_us=3326
    STAT name=pot n=41 min_us=24 avg_us=24 max_us=24
    STAT name=oled n=7 min_us=4450 avg_us=79770 max_us=355319
    STAT name=i2c_burst n=419 min_us=1713 avg_us=1716 max_us=1846
    STAT name=ctrl n=422 min_us=26 avg_us=27 max_us=164
    STAT name=oled_txn n=102 min_us=1015 avg_us=1237 max_us=1474
    STAT name=bus_wait n=429 min_us=2311 avg_us=2324 max_us=2758
    LAT name=cmd n=13 min_us=223 avg_us=75315 max_us=153520
    JIT name=imu period_us=5000 n=435 min_us=-1940 max_us=2148 p99_us=2000 missed=0
    LOAD last_pct=67 min_pct=67 max_pct=91 windows=2
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=446 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=2/3
    QUEUE Console max_used=6/20
    QUEUE Logger max_used=0/8
    QUEUE Sensor max_used=1/8
    QUEUE Controller max_used=0/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=15/16
    POOL 2 min_free=3/4
    POOL 3 min_free=6/10
    POOL 4 min_free=1/7
    LOST lines=0 lines_isr=39 rx_bytes=273 bus_fail_fast=0
    FATAL Q_onError module=qf_port id=720 task=Sensor
    EVT t_us=2102 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====

### hog.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=1/20
    QUEUE Logger max_used=0/8
    QUEUE Sensor max_used=1/8
    QUEUE Controller max_used=0/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=15/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=6/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    FATAL Q_onError module=qf_dyn id=630 task=Console
    EVT t_us=2093 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====

### imufail.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=210711 name=rec_start
    QP imufail 1 t_us=1734851
    EVT t_us=1737143 name=imu_err1729,1017,0,1500,1613,REC
    EVT t_us=1746758 name=bus_fault
    QP imufail 0 t_us=2745230
    EVT t_us=2747912 name=bus_ok
    EVT t_us=2751842 name=imu_ok3231,1017,0,1500,1613,REC
    NOTE IMUFAIL;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=4 min_us=4682 avg_us=7800 max_us=16445
    STAT name=imu n=819 min_us=756 avg_us=2491 max_us=3375
    STAT name=pot n=82 min_us=24 avg_us=24 max_us=78
    STAT name=rec n=156 min_us=30 avg_us=30 max_us=31
    STAT name=oled n=14 min_us=4548 avg_us=133695 max_us=454571
    STAT name=telem n=28 min_us=4675 avg_us=26914 max_us=470355
    STAT name=i2c_burst n=651 min_us=12 avg_us=1702 max_us=1867
    STAT name=ctrl n=642 min_us=27 avg_us=137 max_us=349
    STAT name=oled_txn n=238 min_us=1003 avg_us=1266 max_us=1529
    STAT name=uart_line n=32 min_us=3720 avg_us=7128 max_us=10055
    STAT name=bus_wait n=853 min_us=540 avg_us=1929 max_us=2516
    LAT name=cmd n=4 min_us=231 avg_us=1591 max_us=3082
    LAT name=imu2pwm n=196 min_us=2861 avg_us=3000 max_us=3088
    JIT name=imu period_us=5000 n=863 min_us=-3122 max_us=6460 p99_us=5000 missed=1
    LOAD last_pct=76 min_pct=72 max_pct=92 windows=4
    I2C recov=0 timeouts=0 imu_err=200 imu_samples=679 last_to=0x0
    REC records=170 blocks=0 gaps=1 max_int_ms=1031
    REC drops=0
    OSTICK n=4471 min_ns=25750 avg_ns=50645 max_ns=170229
    CTXSW n=5067 per_s=1266
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=3/20
    QUEUE Logger max_used=1/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=2/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=12/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=4/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=537

### inversion.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=214965 name=rec_start
    NOTE INV_base;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=4846 avg_us=4926 max_us=5006
    STAT name=imu n=611 min_us=2715 avg_us=2855 max_us=3092
    STAT name=pot n=62 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=154 min_us=30 avg_us=30 max_us=30
    STAT name=oled n=13 min_us=4420 avg_us=50228 max_us=400154
    STAT name=telem n=26 min_us=6431 avg_us=10260 max_us=13750
    STAT name=i2c_burst n=628 min_us=1713 avg_us=1716 max_us=1851
    STAT name=ctrl n=632 min_us=27 avg_us=28 max_us=274
    STAT name=oled_txn n=102 min_us=1000 avg_us=1251 max_us=1631
    STAT name=uart_line n=26 min_us=5542 avg_us=8701 max_us=9287
    STAT name=bus_wait n=643 min_us=2311 avg_us=2319 max_us=2481
    LAT name=cmd n=2 min_us=1267 avg_us=2079 max_us=2891
    JIT name=imu period_us=5000 n=649 min_us=-1993 max_us=2143 p99_us=2000 missed=0
    LOAD last_pct=74 min_pct=74 max_pct=83 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=666 last_to=0x0
    REC records=167 blocks=0 gaps=0 max_int_ms=23
    REC drops=0
    QP mid 800 t_us=3615692
    NOTE INV_mid800;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=14995 avg_us=24979 max_us=34963
    STAT name=imu n=850 min_us=2715 avg_us=3050 max_us=3301
    STAT name=pot n=87 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=220 min_us=24 avg_us=272 max_us=46297
    STAT name=oled n=9 min_us=8656 avg_us=332221 max_us=655254
    STAT name=telem n=12 min_us=26204 avg_us=216127 max_us=720371
    STAT name=i2c_burst n=928 min_us=1713 avg_us=1737 max_us=1874
    STAT name=ctrl n=945 min_us=27 avg_us=122 max_us=357
    STAT name=sd_write n=1 min_us=11148 avg_us=11148 max_us=11148
    STAT name=oled_txn n=233 min_us=1000 avg_us=1296 max_us=1562
    STAT name=uart_line n=12 min_us=15707 avg_us=33153 max_us=59941
    STAT name=bus_wait n=1009 min_us=2311 avg_us=2344 max_us=2561
    LAT name=cmd n=2 min_us=2481 avg_us=3413 max_us=4345
    LAT name=imu2pwm n=517 min_us=2854 avg_us=3001 max_us=3117
    JIT name=imu period_us=5000 n=1055 min_us=-1947 max_us=2089 p99_us=2000 missed=0
    LOAD last_pct=100 min_pct=96 max_pct=100 windows=5
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=1785 last_to=0x0
    REC records=450 blocks=1 gaps=0 max_int_ms=23
    REC drops=0
    OSTICK n=5834 min_ns=23500 avg_ns=55770 max_ns=155750
    CTXSW n=7649 per_s=1529
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=2/3
    QUEUE Console max_used=3/20
    QUEUE Logger max_used=3/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=12/16
    POOL 2 min_free=3/4
    POOL 3 min_free=5/10
    POOL 4 min_free=4/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP mid 0 t_us=11216380

### inversion_mutex.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=5f56dfe2-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=214720 name=rec_start
    NOTE INV_base;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=1609 avg_us=3059 max_us=4509
    STAT name=imu n=579 min_us=481 avg_us=2451 max_us=2629
    STAT name=pot n=59 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=146 min_us=30 avg_us=30 max_us=171
    STAT name=oled n=14 min_us=1139 avg_us=15956 max_us=120354
    STAT name=telem n=30 min_us=5997 avg_us=7808 max_us=9572
    STAT name=i2c_burst n=593 min_us=1713 avg_us=1713 max_us=1799
    STAT name=ctrl n=596 min_us=26 avg_us=26 max_us=181
    STAT name=oled_txn n=102 min_us=999 avg_us=1242 max_us=1860
    STAT name=uart_line n=30 min_us=5053 avg_us=5392 max_us=8502
    STAT name=bus_wait n=605 min_us=1998 avg_us=2246 max_us=27876
    LAT name=cmd n=2 min_us=218 avg_us=1557 max_us=2896
    JIT name=imu period_us=5000 n=616 min_us=-2627 max_us=22834 p99_us=5000 missed=6
    LOAD last_pct=64 min_pct=64 max_pct=67 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=624 last_to=0x0
    REC records=156 blocks=0 gaps=4 max_int_ms=96
    REC drops=0
    QP mid 800 t_us=3545504
    NOTE INV_mid800;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=14959 avg_us=17594 max_us=20229
    STAT name=imu n=659 min_us=575 avg_us=2517 max_us=2957
    STAT name=pot n=70 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=169 min_us=24 avg_us=273 max_us=40124
    STAT name=oled n=20 min_us=14650 avg_us=66516 max_us=116337
    STAT name=telem n=37 min_us=20110 avg_us=29168 max_us=74394
    STAT name=i2c_burst n=702 min_us=1713 avg_us=1727 max_us=1770
    STAT name=ctrl n=710 min_us=26 avg_us=106 max_us=298
    STAT name=sd_write n=1 min_us=13766 avg_us=13766 max_us=13766
    STAT name=oled_txn n=561 min_us=1012 avg_us=1248 max_us=2631
    STAT name=uart_line n=37 min_us=15018 avg_us=23254 max_us=73438
    STAT name=bus_wait n=748 min_us=1997 avg_us=3135 max_us=28020
    LAT name=cmd n=2 min_us=4127 avg_us=12893 max_us=21659
    LAT name=imu2pwm n=475 min_us=577 avg_us=2431 max_us=2709
    JIT name=imu period_us=5000 n=808 min_us=-2404 max_us=22974 p99_us=50000 missed=33
    LOAD last_pct=96 min_pct=92 max_pct=96 windows=4
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=1445 last_to=0x0
    REC records=363 blocks=1 gaps=29 max_int_ms=74
    REC drops=0
    OSTICK n=5054 min_ns=29250 avg_ns=57979 max_ns=213750
    CTXSW n=3484 per_s=696
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=3/20
    QUEUE Logger max_used=3/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=0/4
    DEFER Capture min_free=5/5
    POOL 1 min_free=12/16
    POOL 2 min_free=3/4
    POOL 3 min_free=5/10
    POOL 4 min_free=4/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP mid 0 t_us=9807256

### logblock.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=210711 name=rec_start
    NOTE LB_0;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=1225 avg_us=3035 max_us=4845
    STAT name=imu n=610 min_us=2718 avg_us=2854 max_us=3154
    STAT name=pot n=61 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=154 min_us=30 avg_us=30 max_us=30
    STAT name=oled n=14 min_us=4476 avg_us=46504 max_us=394955
    STAT name=telem n=26 min_us=9757 avg_us=28338 max_us=414979
    STAT name=i2c_burst n=628 min_us=1713 avg_us=1715 max_us=1836
    STAT name=ctrl n=632 min_us=27 avg_us=27 max_us=240
    STAT name=oled_txn n=102 min_us=999 avg_us=1247 max_us=1603
    STAT name=uart_line n=27 min_us=5440 avg_us=6419 max_us=9355
    STAT name=bus_wait n=643 min_us=2312 avg_us=2319 max_us=2563
    LAT name=cmd n=2 min_us=2956 avg_us=3120 max_us=3284
    JIT name=imu period_us=5000 n=649 min_us=-1985 max_us=2273 p99_us=5000 missed=0
    LOAD last_pct=75 min_pct=74 max_pct=83 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=665 last_to=0x0
    REC records=167 blocks=0 gaps=0 max_int_ms=23
    REC drops=0
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=3/20
    QUEUE Logger max_used=1/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=12/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=4/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP logblock 20 t_us=3724915
    NOTE LB_20;
    REC oled_mode=0 telem_ms=100 imu_hz=200 load_us=0
    STAT name=cmd n=2 min_us=4738 avg_us=4858 max_us=4978
    STAT name=imu n=611 min_us=2715 avg_us=3018 max_us=3348
    STAT name=pot n=62 min_us=24 avg_us=24 max_us=81
    STAT name=rec n=153 min_us=24 avg_us=967 max_us=139855
    STAT name=oled n=10 min_us=4439 avg_us=162793 max_us=344052
    STAT name=telem n=18 min_us=9937 avg_us=65635 max_us=624000
    STAT name=i2c_burst n=630 min_us=1713 avg_us=1735 max_us=1874
    STAT name=ctrl n=634 min_us=27 avg_us=127 max_us=358
    STAT name=sd_write n=1 min_us=14812 avg_us=14812 max_us=14812
    STAT name=oled_txn n=238 min_us=1002 avg_us=1262 max_us=1511
    STAT name=uart_line n=17 min_us=5488 avg_us=8912 max_us=16658
    STAT name=bus_wait n=650 min_us=2311 avg_us=2349 max_us=2572
    LAT name=cmd n=2 min_us=3245 avg_us=3284 max_us=3323
    LAT name=imu2pwm n=300 min_us=2869 avg_us=3012 max_us=3126
    JIT name=imu period_us=5000 n=661 min_us=-1933 max_us=3159 p99_us=2000 missed=0
    LOAD last_pct=93 min_pct=77 max_pct=93 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=1377 last_to=0x0
    REC records=344 blocks=1 gaps=1 max_int_ms=41
    REC drops=1
    OSTICK n=3449 min_ns=25750 avg_ns=48479 max_ns=151500
    CTXSW n=3512 per_s=1170
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=2/3
    QUEUE Console max_used=3/20
    QUEUE Logger max_used=6/8
    QUEUE Sensor max_used=2/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=8/16
    POOL 2 min_free=4/4
    POOL 3 min_free=5/10
    POOL 4 min_free=4/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP logblock 0 t_us=7659646

### onestep.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    QP calibto 300 t_us=210246
    QP onestep 1 t_us=220109
    EVT t_us=230429 name=calib_start
    CALIB timeout n=0 late_us=706039
    EVT t_us=1264513 name=calib_done dur_us=1034121
    EVT t_us=1280426 name=late_bus_done ignored
    QP onestep 0 t_us=1759800
    QP calibto 0 t_us=1769485
    EVT t_us=1779653 name=calib_start
    CALIB n=200 bias_mdps=0,0,0
    EVT t_us=4470944 name=calib_done dur_us=2691330
    NOTE ONESTEP;
    STAT name=cmd n=8 min_us=199 avg_us=5197 max_us=9746
    STAT name=imu n=869 min_us=2670 avg_us=2835 max_us=3089
    STAT name=pot n=87 min_us=23 avg_us=23 max_us=24
    STAT name=oled n=20 min_us=1140 avg_us=40273 max_us=365395
    STAT name=telem n=40 min_us=6466 avg_us=19621 max_us=379623
    STAT name=i2c_burst n=1083 min_us=1713 avg_us=1725 max_us=1966
    STAT name=ctrl n=886 min_us=27 avg_us=28 max_us=262
    STAT name=oled_txn n=136 min_us=1000 avg_us=1243 max_us=1512
    STAT name=uart_line n=48 min_us=903 avg_us=8362 max_us=14264
    STAT name=long_op n=2 min_us=1034044 avg_us=1862647 max_us=2691250
    STAT name=bus_wait n=900 min_us=2310 avg_us=2326 max_us=2655
    LAT name=cmd n=9 min_us=752 avg_us=2936 max_us=4263
    JIT name=imu period_us=5000 n=906 min_us=-1947 max_us=3197 p99_us=5000 missed=0
    LOAD last_pct=93 min_pct=83 max_pct=100 windows=4
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=915 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0

### s3_mutex.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=5f56dfe2-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=210662 name=rec_start
    EVT t_us=15239196 name=live
    REC stop records=559 blocks=3 duration_ms=11180 gaps=92 max_int_ms=97
    EVT t_us=15293704 name=rec_stop
    EVT t_us=15958761 name=rec_start
    EVT t_us=15959547 name=btn lat_db_us=254 lat_edge_us=53084
    REC pitch_cd=-1872 roll_cd=0 pan_us=1500 tilt_us=1292 dz_cd=0 imu=
    REC pitch_cd=-1243 roll_cd=0 pan_us=1500 tilt_us=1362 dz_cd=0 imu=
    REC pitch_cd=-1243 roll_cd=0 pan_us=1500 tilt_us=1362 dz_cd=0 imu=
    EVT t_us=16941710 name=play_start
    EVT t_us=16942514 name=btn lat_db_us=299 lat_edge_us=53283
    REC stop records=34 blocks=1 duration_ms=680 gaps=8 max_int_ms=96
    EVT t_us=17001268 name=rec_stop
    EVT t_us=17591715 name=live
    EVT t_us=17592490 name=btn lat_db_us=258 lat_edge_us=53586
    EVT t_us=18615699 name=rec_start
    EVT t_us=18616483 name=btn lat_db_us=244 lat_edge_us=53072
    REC pitch_cd=-374 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-374 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-374 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=19781675 name=play_start
    EVT t_us=19782474 name=btn lat_db_us=250 lat_edge_us=52629
    REC stop records=45 blocks=1 duration_ms=900 gaps=6 max_int_ms=72
    EVT t_us=19840281 name=rec_stop
    EVT t_us=20670773 name=live
    EVT t_us=20671550 name=btn lat_db_us=261 lat_edge_us=52670
    EVT t_us=21622643 name=rec_start
    EVT t_us=21623430 name=btn lat_db_us=187 lat_edge_us=53213
    REC pitch_cd=2433 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2433 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=22390773 name=play_start
    EVT t_us=22391578 name=btn lat_db_us=347 lat_edge_us=52384
    REC stop records=28 blocks=1 duration_ms=560 gaps=3 max_int_ms=123
    EVT t_us=22442677 name=rec_stop
    EVT t_us=23131827 name=live
    EVT t_us=23132603 name=btn lat_db_us=368 lat_edge_us=52651
    EVT t_us=23137651 name=play_done
    EVT t_us=24125838 name=rec_start
    EVT t_us=24126638 name=btn lat_db_us=380 lat_edge_us=54427
    REC pitch_cd=-2759 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-2759 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-2759 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=25152619 name=play_start
    EVT t_us=25153464 name=btn lat_db_us=196 lat_edge_us=50412
    REC stop records=40 blocks=1 duration_ms=800 gaps=5 max_int_ms=123
    EVT t_us=25207283 name=rec_stop
    EVT t_us=26136955 name=play_done
    EVT t_us=26305832 name=live
    EVT t_us=26306602 name=btn lat_db_us=358 lat_edge_us=51408
    EVT t_us=27199645 name=rec_start
    EVT t_us=27200479 name=btn lat_db_us=190 lat_edge_us=52412
    REC pitch_cd=927 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=927 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=184 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=27883718 name=play_start
    EVT t_us=27884526 name=btn lat_db_us=307 lat_edge_us=54426
    REC stop records=24 blocks=1 duration_ms=480 gaps=3 max_int_ms=124
    EVT t_us=27941285 name=rec_stop
    EVT t_us=28499020 name=play_done
    EVT t_us=28770769 name=live
    EVT t_us=28771548 name=btn lat_db_us=247 lat_edge_us=53493
    EVT t_us=29871848 name=rec_start
    EVT t_us=29872648 name=btn lat_db_us=355 lat_edge_us=54523
    REC pitch_cd=2366 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2002 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2002 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=30985704 name=play_start
    EVT t_us=30986513 name=btn lat_db_us=192 lat_edge_us=50321
    REC stop records=44 blocks=1 duration_ms=880 gaps=7 max_int_ms=71
    EVT t_us=31040719 name=rec_stop
    EVT t_us=31858887 name=live
    EVT t_us=31859665 name=btn lat_db_us=372 lat_edge_us=54555
    EVT t_us=31923509 name=imu_err
    EVT t_us=31928287 name=imu_ok
    EVT t_us=32415736 name=rec_start
    EVT t_us=32416534 name=btn lat_db_us=237 lat_edge_us=53331
    REC pitch_cd=910 roll_cd=0 pan_us=2500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=910 roll_cd=0 pan_us=2500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=910 roll_cd=0 pan_us=2500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=33079836 name=play_start
    EVT t_us=33080649 name=btn lat_db_us=297 lat_edge_us=53354
    REC stop records=25 blocks=1 duration_ms=500 gaps=4 max_int_ms=72
    EVT t_us=33135667 name=rec_stop
    EVT t_us=33742952 name=play_done
    EVT t_us=34416643 name=live
    EVT t_us=34417452 name=btn lat_db_us=194 lat_edge_us=52256
    EVT t_us=35282807 name=rec_start
    EVT t_us=35283646 name=btn lat_db_us=252 lat_edge_us=52230
    REC pitch_cd=405 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=405 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=405 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=36321774 name=play_start
    EVT t_us=36322623 name=btn lat_db_us=251 lat_edge_us=53391
    REC stop records=39 blocks=1 duration_ms=780 gaps=7 max_int_ms=97
    EVT t_us=36376504 name=rec_stop
    EVT t_us=37193647 name=live
    EVT t_us=37194423 name=btn lat_db_us=196 lat_edge_us=49239
    EVT t_us=38097704 name=rec_start
    EVT t_us=38098501 name=btn lat_db_us=251 lat_edge_us=52293
    REC pitch_cd=1622 roll_cd=0 pan_us=1916 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1622 roll_cd=0 pan_us=1916 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1622 roll_cd=0 pan_us=1916 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=38968847 name=play_start
    EVT t_us=38969664 name=btn lat_db_us=370 lat_edge_us=55325
    REC stop records=32 blocks=1 duration_ms=640 gaps=6 max_int_ms=95
    EVT t_us=39023379 name=rec_stop
    EVT t_us=39571799 name=live
    EVT t_us=39572578 name=btn lat_db_us=201 lat_edge_us=51407
    EVT t_us=40610639 name=rec_start
    EVT t_us=40611437 name=btn lat_db_us=186 lat_edge_us=51235
    REC pitch_cd=1839 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1839 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=41490903 name=imu_err
    EVT t_us=41494946 name=imu_ok
    EVT t_us=41541859 name=play_start
    EVT t_us=41542715 name=btn lat_db_us=417 lat_edge_us=54338
    REC stop records=34 blocks=1 duration_ms=680 gaps=6 max_int_ms=98
    EVT t_us=41600939 name=rec_stop
    EVT t_us=42309652 name=live
    EVT t_us=42310475 name=btn lat_db_us=202 lat_edge_us=53057
    NOTE S3;
    STAT name=cmd n=85 min_us=102 avg_us=917 max_us=7750
    STAT name=btn n=30 min_us=2053 avg_us=2100 max_us=2147
    STAT name=imu n=4212 min_us=464 avg_us=2501 max_us=5432
    STAT name=pot n=446 min_us=23 avg_us=24 max_us=123
    STAT name=rec n=345 min_us=21 avg_us=29 max_us=44
    STAT name=play n=305 min_us=428 avg_us=531 max_us=4247
    STAT name=oled n=129 min_us=30823 avg_us=71675 max_us=222132
    STAT name=telem n=757 min_us=6423 avg_us=20419 max_us=382566
    STAT name=i2c_burst n=4230 min_us=1723 avg_us=1732 max_us=2832
    STAT name=ctrl n=2862 min_us=26 avg_us=167 max_us=1253
    STAT name=sd_write n=20 min_us=10031 avg_us=10842 max_us=14977
    STAT name=sd_read n=10 min_us=9838 avg_us=10206 max_us=12800
    STAT name=oled_txn n=4198 min_us=999 avg_us=1239 max_us=4034
    STAT name=uart_line n=879 min_us=994 avg_us=9232 max_us=104310
    STAT name=bus_wait n=4251 min_us=2009 avg_us=3465 max_us=30350
    LAT name=btn_db n=30 min_us=186 avg_us=270 max_us=417
    LAT name=btn_edge n=30 min_us=49239 avg_us=52800 max_us=55325
    LAT name=cmd n=85 min_us=207 avg_us=12194 max_us=59354
    LAT name=imu2pwm n=2888 min_us=562 avg_us=2470 max_us=4506
    JIT name=imu period_us=5000 n=4513 min_us=-2876 max_us=25152 p99_us=50000 missed=247
    LOAD last_pct=95 min_pct=88 max_pct=98 windows=27
    I2C recov=2 timeouts=2 imu_err=2 imu_samples=6534 last_to=0x8d
    REC records=34 blocks=1 gaps=6 max_int_ms=98
    REC drops=0

### s3_mutex_deadlock.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=aaadcf03-f9db5de | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=210599 name=rec_start
    EVT t_us=15230933 name=live
    REC stop records=10 blocks=1 duration_ms=200 gaps=0 max_int_ms=20
    EVT t_us=15251452 name=rec_stop
    EVT t_us=15907669 name=rec_start
    EVT t_us=15908449 name=btn lat_db_us=186 lat_edge_us=53046
    EVT t_us=16889636 name=play_start
    EVT t_us=16890430 name=btn lat_db_us=186 lat_edge_us=53033
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=16896811 name=rec_stop
    EVT t_us=17539668 name=live
    EVT t_us=17540427 name=btn lat_db_us=187 lat_edge_us=52214
    EVT t_us=18563665 name=rec_start
    EVT t_us=18564446 name=btn lat_db_us=186 lat_edge_us=51235
    EVT t_us=19730637 name=play_start
    EVT t_us=19731432 name=btn lat_db_us=186 lat_edge_us=53224
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=19737835 name=rec_stop
    EVT t_us=20619665 name=live
    EVT t_us=20620428 name=btn lat_db_us=187 lat_edge_us=52233
    EVT t_us=21571667 name=rec_start
    EVT t_us=21572453 name=btn lat_db_us=187 lat_edge_us=52900
    EVT t_us=22338692 name=play_start
    EVT t_us=22339486 name=btn lat_db_us=241 lat_edge_us=51919
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=22345808 name=rec_stop
    EVT t_us=23079665 name=live
    EVT t_us=23080429 name=btn lat_db_us=186 lat_edge_us=51211
    EVT t_us=24071664 name=rec_start
    EVT t_us=24072455 name=btn lat_db_us=186 lat_edge_us=51233
    EVT t_us=25101635 name=play_start
    EVT t_us=25102435 name=btn lat_db_us=187 lat_edge_us=50755
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=25108841 name=rec_stop
    EVT t_us=26254667 name=live
    EVT t_us=26255433 name=btn lat_db_us=186 lat_edge_us=50286
    EVT t_us=27147665 name=rec_start
    EVT t_us=27148457 name=btn lat_db_us=186 lat_edge_us=52228
    EVT t_us=27828635 name=play_start
    EVT t_us=27829496 name=btn lat_db_us=186 lat_edge_us=50825
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=27835832 name=rec_stop
    EVT t_us=28716721 name=live
    EVT t_us=28717486 name=btn lat_db_us=242 lat_edge_us=50292
    EVT t_us=29818669 name=rec_start
    EVT t_us=29819466 name=btn lat_db_us=186 lat_edge_us=53230
    EVT t_us=30935637 name=play_start
    EVT t_us=30936497 name=btn lat_db_us=186 lat_edge_us=53192
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=30942825 name=rec_stop
    EVT t_us=31805667 name=live
    EVT t_us=31806437 name=btn lat_db_us=186 lat_edge_us=52575
    EVT t_us=32363720 name=rec_start
    EVT t_us=32364505 name=btn lat_db_us=240 lat_edge_us=52685
    EVT t_us=33025636 name=play_start
    EVT t_us=33026435 name=btn lat_db_us=186 lat_edge_us=50196
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=33032792 name=rec_stop
    EVT t_us=34364667 name=live
    EVT t_us=34365440 name=btn lat_db_us=187 lat_edge_us=51678
    EVT t_us=35229664 name=rec_start
    EVT t_us=35230455 name=btn lat_db_us=186 lat_edge_us=51216
    EVT t_us=36266637 name=play_start
    EVT t_us=36267444 name=btn lat_db_us=187 lat_edge_us=50600
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=36273810 name=rec_stop
    EVT t_us=37145668 name=live
    EVT t_us=37146434 name=btn lat_db_us=186 lat_edge_us=53222
    EVT t_us=38046665 name=rec_start
    EVT t_us=38047464 name=btn lat_db_us=186 lat_edge_us=53577
    EVT t_us=38914635 name=play_start
    EVT t_us=38915439 name=btn lat_db_us=186 lat_edge_us=51228
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=38921797 name=rec_stop
    EVT t_us=39522666 name=live
    EVT t_us=39523489 name=btn lat_db_us=187 lat_edge_us=52519
    EVT t_us=40559669 name=rec_start
    EVT t_us=40560466 name=btn lat_db_us=186 lat_edge_us=51190
    EVT t_us=41490636 name=play_start
    EVT t_us=41491448 name=btn lat_db_us=186 lat_edge_us=52171
    REC stop records=0 blocks=0 duration_ms=0 gaps=0 max_int_ms=0
    EVT t_us=41497811 name=rec_stop
    EVT t_us=42259664 name=live
    EVT t_us=42260437 name=btn lat_db_us=186 lat_edge_us=52229
    NOTE S3;
    STAT name=cmd n=100 min_us=183 avg_us=248 max_us=1619
    STAT name=btn n=30 min_us=2059 avg_us=2089 max_us=2153
    STAT name=sd_write n=10 min_us=4097 avg_us=4159 max_us=4221
    STAT name=uart_line n=110 min_us=899 avg_us=3537 max_us=6561
    LAT name=btn_db n=30 min_us=186 avg_us=191 max_us=242
    LAT name=btn_edge n=30 min_us=50196 avg_us=51938 max_us=53577
    LAT name=cmd n=100 min_us=178 avg_us=554 max_us=11583
    JIT name=imu period_us=5000 n=0 min_us=0 max_us=0 p99_us=0 missed=0
    LOAD last_pct=0 min_pct=0 max_pct=0 windows=0
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=42 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0

### s3_qp.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=7eb49375-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=215166 name=rec_start
    EVT t_us=6241281 name=live
    REC stop records=301 blocks=2 duration_ms=6020 gaps=1 max_int_ms=27
    EVT t_us=6305722 name=rec_stop
    EVT t_us=6737807 name=rec_start
    EVT t_us=6738579 name=btn lat_db_us=1260 lat_edge_us=53344
    EVT t_us=6569633 name=dump_start
    REC pitch_cd=96 roll_cd=0 pan_us=1500 tilt_us=1511 dz_cd=0 imu=
    EVT t_us=7468466 name=play_start
    EVT t_us=7469304 name=btn lat_db_us=988 lat_edge_us=52051
    REC stop records=36 blocks=1 duration_ms=720 gaps=0 max_int_ms=22
    EVT t_us=7534790 name=rec_stop
    EVT t_us=8174776 name=live
    EVT t_us=8175573 name=btn lat_db_us=302 lat_edge_us=52355
    EVT t_us=8960785 name=rec_start
    EVT t_us=8961595 name=btn lat_db_us=283 lat_edge_us=55326
    REC pitch_cd=2437 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2437 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=9485716 name=play_start
    EVT t_us=9486549 name=btn lat_db_us=244 lat_edge_us=52298
    REC stop records=26 blocks=1 duration_ms=520 gaps=0 max_int_ms=25
    EVT t_us=9550578 name=rec_stop
    EVT t_us=10136062 name=play_done
    EVT t_us=10150676 name=live
    EVT t_us=10151481 name=btn lat_db_us=192 lat_edge_us=52096
    EVT t_us=10939783 name=rec_start
    EVT t_us=10940578 name=btn lat_db_us=284 lat_edge_us=54275
    REC pitch_cd=400 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=400 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=400 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=11829692 name=play_start
    EVT t_us=11830507 name=btn lat_db_us=192 lat_edge_us=52251
    REC stop records=44 blocks=1 duration_ms=880 gaps=0 max_int_ms=23
    EVT t_us=11895512 name=rec_stop
    EVT t_us=12595090 name=live
    EVT t_us=12595822 name=btn lat_db_us=536 lat_edge_us=52583
    EVT t_us=13149764 name=rec_start
    EVT t_us=13150557 name=btn lat_db_us=239 lat_edge_us=54216
    REC pitch_cd=-2366 roll_cd=0 pan_us=1960 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-2366 roll_cd=0 pan_us=1960 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-2366 roll_cd=0 pan_us=1960 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=13888653 name=play_start
    EVT t_us=13889499 name=btn lat_db_us=1176 lat_edge_us=54226
    REC stop records=36 blocks=1 duration_ms=720 gaps=0 max_int_ms=23
    EVT t_us=13950602 name=rec_stop
    EVT t_us=14543428 name=live
    EVT t_us=14544201 name=btn lat_db_us=885 lat_edge_us=53832
    EVT t_us=15243335 name=rec_start
    EVT t_us=15244127 name=btn lat_db_us=788 lat_edge_us=53389
    REC pitch_cd=-813 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-813 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-813 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=15769503 name=play_start
    EVT t_us=15770322 name=btn lat_db_us=2039 lat_edge_us=52077
    REC stop records=26 blocks=1 duration_ms=520 gaps=0 max_int_ms=21
    EVT t_us=15835346 name=rec_stop
    EVT t_us=16420127 name=play_done
    EVT t_us=16479722 name=live
    EVT t_us=16480499 name=btn lat_db_us=193 lat_edge_us=50979
    EVT t_us=16965684 name=rec_start
    EVT t_us=16966517 name=btn lat_db_us=191 lat_edge_us=50240
    REC pitch_cd=2188 roll_cd=0 pan_us=2238 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2188 roll_cd=0 pan_us=2238 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2188 roll_cd=0 pan_us=2238 tilt_us=2500 dz_cd=0 imu=
    NOTE S3QP;
    REC oled_mode=0 telem_ms=20 imu_hz=200 load_us=0
    STAT name=cmd n=49 min_us=103 avg_us=1033 max_us=5007
    STAT name=btn n=16 min_us=2087 avg_us=2124 max_us=2159
    STAT name=imu n=2492 min_us=462 avg_us=3047 max_us=5724
    STAT name=pot n=250 min_us=23 avg_us=24 max_us=189
    STAT name=rec n=265 min_us=21 avg_us=70 max_us=3604
    STAT name=play n=142 min_us=469 avg_us=727 max_us=4064
    STAT name=oled n=21 min_us=214790 avg_us=497401 max_us=719962
    STAT name=telem n=71 min_us=10235 avg_us=107060 max_us=800012
    STAT name=i2c_burst n=2516 min_us=1712 avg_us=1739 max_us=2223
    STAT name=ctrl n=1827 min_us=27 avg_us=213 max_us=2903
    STAT name=sd_write n=10 min_us=10705 avg_us=12409 max_us=14123
    STAT name=sd_read n=10 min_us=10507 avg_us=12473 max_us=14680
    STAT name=oled_txn n=1190 min_us=996 avg_us=1268 max_us=2017
    STAT name=uart_line n=141 min_us=900 avg_us=12363 max_us=29493
    STAT name=bus_wait n=2540 min_us=2310 avg_us=2367 max_us=4987
    LAT name=btn_db n=16 min_us=191 avg_us=612 max_us=2039
    LAT name=btn_edge n=16 min_us=50240 avg_us=52846 max_us=55326
    LAT name=cmd n=49 min_us=769 avg_us=7945 max_us=73697
    LAT name=imu2pwm n=1698 min_us=650 avg_us=3033 max_us=5646
    JIT name=imu period_us=5000 n=2569 min_us=-2327 max_us=3601 p99_us=5000 missed=0
    LOAD last_pct=100 min_pct=100 max_pct=100 windows=12
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=3801 last_to=0x0
    REC records=116 blocks=0 gaps=0 max_int_ms=25
    REC drops=0
    OSTICK n=12991 min_ns=25250 avg_ns=49041 max_ns=501375
    CTXSW n=12759 per_s=1063
    QUEUE Capture max_used=2/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=2/3
    QUEUE Console max_used=7/20
    QUEUE Logger max_used=2/8
    QUEUE Sensor max_used=3/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=2/5
    POOL 1 min_free=9/16
    POOL 2 min_free=3/4
    POOL 3 min_free=2/10
    POOL 4 min_free=1/7
    LOST lines=0 lines_isr=5 rx_bytes=35 bus_fail_fast=0

### s3_qptest.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=210711 name=rec_start
    EVT t_us=15235288 name=live
    REC stop records=749 blocks=4 duration_ms=14980 gaps=3 max_int_ms=28
    EVT t_us=15299962 name=rec_stop
    EVT t_us=15962909 name=rec_start
    EVT t_us=15963697 name=btn lat_db_us=418 lat_edge_us=49676
    REC pitch_cd=-1752 roll_cd=0 pan_us=1500 tilt_us=1305 dz_cd=0 imu=
    REC pitch_cd=-1752 roll_cd=0 pan_us=1500 tilt_us=1305 dz_cd=0 imu=
    REC pitch_cd=-1752 roll_cd=0 pan_us=1500 tilt_us=1305 dz_cd=0 imu=
    EVT t_us=16949732 name=play_start
    EVT t_us=16950539 name=btn lat_db_us=282 lat_edge_us=54475
    REC stop records=49 blocks=1 duration_ms=980 gaps=0 max_int_ms=23
    EVT t_us=17019930 name=rec_stop
    EVT t_us=17596973 name=live
    EVT t_us=17597745 name=btn lat_db_us=1490 lat_edge_us=51064
    EVT t_us=18625820 name=rec_start
    EVT t_us=18626652 name=btn lat_db_us=330 lat_edge_us=54358
    REC pitch_cd=-285 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-285 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=19789724 name=play_start
    EVT t_us=19790536 name=btn lat_db_us=248 lat_edge_us=53476
    REC stop records=58 blocks=1 duration_ms=1160 gaps=0 max_int_ms=24
    EVT t_us=19859637 name=rec_stop
    EVT t_us=20680541 name=live
    EVT t_us=20681355 name=btn lat_db_us=2061 lat_edge_us=54097
    EVT t_us=21627670 name=rec_start
    EVT t_us=21628464 name=btn lat_db_us=186 lat_edge_us=49705
    REC pitch_cd=2323 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2323 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2323 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=22399730 name=play_start
    EVT t_us=22400547 name=btn lat_db_us=282 lat_edge_us=53333
    REC stop records=38 blocks=1 duration_ms=760 gaps=0 max_int_ms=23
    EVT t_us=22464996 name=rec_stop
    EVT t_us=23139876 name=live
    EVT t_us=23140657 name=btn lat_db_us=397 lat_edge_us=53477
    EVT t_us=24131766 name=rec_start
    EVT t_us=24132569 name=btn lat_db_us=252 lat_edge_us=52371
    REC pitch_cd=-3103 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-3103 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=-3103 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=25161763 name=play_start
    EVT t_us=25162576 name=btn lat_db_us=256 lat_edge_us=53298
    REC stop records=51 blocks=1 duration_ms=1020 gaps=0 max_int_ms=24
    EVT t_us=25224686 name=rec_stop
    EVT t_us=26310516 name=play_done
    EVT t_us=26315745 name=live
    EVT t_us=26316559 name=btn lat_db_us=282 lat_edge_us=54329
    EVT t_us=27208725 name=rec_start
    EVT t_us=27209562 name=btn lat_db_us=1085 lat_edge_us=53838
    REC pitch_cd=572 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=572 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=572 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=27887637 name=play_start
    EVT t_us=27888455 name=btn lat_db_us=194 lat_edge_us=50246
    REC stop records=33 blocks=1 duration_ms=660 gaps=0 max_int_ms=22
    EVT t_us=27955554 name=rec_stop
    EVT t_us=28685316 name=play_done
    EVT t_us=28775668 name=live
    EVT t_us=28776490 name=btn lat_db_us=196 lat_edge_us=50792
    EVT t_us=29874730 name=rec_start
    EVT t_us=29875543 name=btn lat_db_us=244 lat_edge_us=50236
    REC pitch_cd=2432 roll_cd=0 pan_us=1500 tilt_us=1770 dz_cd=0 imu=
    REC pitch_cd=2432 roll_cd=0 pan_us=1500 tilt_us=1770 dz_cd=0 imu=
    REC pitch_cd=2432 roll_cd=0 pan_us=1500 tilt_us=1770 dz_cd=0 imu=
    EVT t_us=30994748 name=play_start
    EVT t_us=30995625 name=btn lat_db_us=298 lat_edge_us=53231
    REC stop records=55 blocks=1 duration_ms=1100 gaps=0 max_int_ms=23
    EVT t_us=31065116 name=rec_stop
    EVT t_us=31862995 name=live
    EVT t_us=31863780 name=btn lat_db_us=517 lat_edge_us=51441
    EVT t_us=32425838 name=rec_start
    EVT t_us=32426679 name=btn lat_db_us=331 lat_edge_us=56377
    EVT t_us=32485621 name=imu_err
    EVT t_us=32489708 name=imu_ok
    REC pitch_cd=1145 roll_cd=0 pan_us=1664 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1145 roll_cd=0 pan_us=1664 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=33085790 name=play_start
    EVT t_us=33086639 name=btn lat_db_us=197 lat_edge_us=51374
    REC stop records=32 blocks=1 duration_ms=640 gaps=0 max_int_ms=23
    EVT t_us=33150602 name=rec_stop
    EVT t_us=33860813 name=play_done
    EVT t_us=34424762 name=live
    EVT t_us=34425549 name=btn lat_db_us=298 lat_edge_us=52350
    EVT t_us=35289771 name=rec_start
    EVT t_us=35290578 name=btn lat_db_us=299 lat_edge_us=52885
    REC pitch_cd=523 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=523 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=36327528 name=play_start
    EVT t_us=36328340 name=btn lat_db_us=1080 lat_edge_us=52772
    EVT t_us=36354899 name=imu_err
    EVT t_us=36359238 name=imu_ok
    EVT t_us=37204745 name=live
    EVT t_us=37205526 name=btn lat_db_us=282 lat_edge_us=53306
    EVT t_us=38105917 name=rec_start
    EVT t_us=38106757 name=btn lat_db_us=380 lat_edge_us=54204
    REC pitch_cd=1630 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1630 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1630 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=38974709 name=play_start
    EVT t_us=38975530 name=btn lat_db_us=237 lat_edge_us=51172
    REC stop records=43 blocks=1 duration_ms=860 gaps=1 max_int_ms=27
    EVT t_us=39040195 name=rec_stop
    EVT t_us=39580722 name=live
    EVT t_us=39581544 name=btn lat_db_us=247 lat_edge_us=50692
    EVT t_us=40619771 name=rec_start
    EVT t_us=40620580 name=btn lat_db_us=282 lat_edge_us=52329
    REC pitch_cd=1718 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1718 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1718 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=41550776 name=play_start
    EVT t_us=41551632 name=btn lat_db_us=241 lat_edge_us=53238
    REC stop records=46 blocks=1 duration_ms=920 gaps=0 max_int_ms=22
    EVT t_us=41620264 name=rec_stop
    EVT t_us=42318201 name=live
    EVT t_us=42318940 name=btn lat_db_us=705 lat_edge_us=51121
    NOTE S3;42580,3159,0,2500,2500,LIVE
    STAT name=cmd n=87 min_us=103 avg_us=2007 max_us=70459
    STAT name=btn n=30 min_us=2046 avg_us=2131 max_us=2202
    STAT name=imu n=8462 min_us=464 avg_us=3050 max_us=5915
    STAT name=pot n=849 min_us=24 avg_us=24 max_us=81
    STAT name=rec n=1205 min_us=21 avg_us=156 max_us=48828
    STAT name=play n=345 min_us=447 avg_us=905 max_us=4444
    STAT name=oled n=91 min_us=4472 avg_us=335282 max_us=755287
    STAT name=telem n=305 min_us=9780 avg_us=70856 max_us=770095
    STAT name=i2c_burst n=8485 min_us=1713 avg_us=1740 max_us=3257
    STAT name=ctrl n=6751 min_us=27 avg_us=191 max_us=2932
    STAT name=sd_write n=25 min_us=10732 avg_us=13564 max_us=19262
    STAT name=sd_read n=10 min_us=10442 avg_us=12193 max_us=13875
    STAT name=oled_txn n=4108 min_us=999 avg_us=1261 max_us=2052
    STAT name=uart_line n=430 min_us=907 avg_us=10870 max_us=123987
    STAT name=bus_wait n=8510 min_us=2312 avg_us=2364 max_us=5034
    LAT name=btn_db n=30 min_us=186 avg_us=453 max_us=2061
    LAT name=btn_edge n=30 min_us=49676 avg_us=52508 max_us=56377
    LAT name=cmd n=88 min_us=283 avg_us=9140 max_us=45832
    LAT name=imu2pwm n=5788 min_us=608 avg_us=3019 max_us=5650
    JIT name=imu period_us=5000 n=8558 min_us=-2348 max_us=3318 p99_us=2000 missed=0
    LOAD last_pct=99 min_pct=83 max_pct=99 windows=42
    I2C recov=2 timeouts=2 imu_err=2 imu_samples=8538 last_to=0x8c
    REC records=46 blocks=1 gaps=0 max_int_ms=22
    REC drops=0

### s3_tick200.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=27266089-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=200 | reset=0x00 ====
    EVT t_us=222478 name=rec_start
    EVT t_us=15243258 name=live
    REC stop records=690 blocks=3 duration_ms=13800 gaps=9 max_int_ms=30
    EVT t_us=15292838 name=rec_stop
    EVT t_us=15497421 name=dump_start
    EVT t_us=15953722 name=rec_start
    EVT t_us=15954470 name=btn lat_db_us=242 lat_edge_us=54530
    REC pitch_cd=-1573 roll_cd=0 pan_us=1500 tilt_us=1325 dz_cd=0 imu=
    REC pitch_cd=-1573 roll_cd=0 pan_us=1500 tilt_us=1325 dz_cd=0 imu=
    REC pitch_cd=-1573 roll_cd=0 pan_us=1500 tilt_us=1325 dz_cd=0 imu=
    EVT t_us=16935204 name=play_start
    EVT t_us=16935970 name=btn lat_db_us=1740 lat_edge_us=54008
    REC stop records=44 blocks=1 duration_ms=880 gaps=1 max_int_ms=30
    EVT t_us=16988666 name=rec_stop
    EVT t_us=17583740 name=live
    EVT t_us=17584471 name=btn lat_db_us=252 lat_edge_us=52556
    EVT t_us=18614070 name=rec_start
    EVT t_us=18614822 name=btn lat_db_us=567 lat_edge_us=57837
    REC pitch_cd=-313 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=19779783 name=play_start
    EVT t_us=19780552 name=btn lat_db_us=1320 lat_edge_us=57287
    REC stop records=53 blocks=1 duration_ms=1060 gaps=1 max_int_ms=30
    EVT t_us=19832646 name=rec_stop
    EVT t_us=20663729 name=live
    EVT t_us=20664462 name=btn lat_db_us=257 lat_edge_us=52516
    EVT t_us=21619350 name=rec_start
    EVT t_us=21620103 name=btn lat_db_us=847 lat_edge_us=60897
    REC pitch_cd=2558 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=2558 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1473 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=22378685 name=play_start
    EVT t_us=22379461 name=btn lat_db_us=246 lat_edge_us=47515
    REC stop records=33 blocks=1 duration_ms=660 gaps=2 max_int_ms=35
    EVT t_us=22442385 name=rec_stop
    EVT t_us=23123701 name=live
    EVT t_us=23124432 name=btn lat_db_us=233 lat_edge_us=51489
    EVT t_us=24123802 name=rec_start
    EVT t_us=24124560 name=btn lat_db_us=300 lat_edge_us=58538
    REC pitch_cd=-2842 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=25148746 name=play_start
    EVT t_us=25149525 name=btn lat_db_us=303 lat_edge_us=53526
    REC stop records=45 blocks=1 duration_ms=900 gaps=1 max_int_ms=30
    EVT t_us=25197985 name=rec_stop
    EVT t_us=26151975 name=play_done
    EVT t_us=26303772 name=live
    EVT t_us=26304508 name=btn lat_db_us=196 lat_edge_us=56534
    EVT t_us=27118401 name=dump_done dur_us=11621017
    EVT t_us=27194823 name=rec_start
    EVT t_us=27195587 name=btn lat_db_us=1322 lat_edge_us=54416
    REC pitch_cd=683 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=683 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=683 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=27142682 name=dump_start
    EVT t_us=27873808 name=play_start
    EVT t_us=27874583 name=btn lat_db_us=193 lat_edge_us=51548
    REC stop records=31 blocks=1 duration_ms=620 gaps=0 max_int_ms=25
    EVT t_us=27937166 name=rec_stop
    EVT t_us=28617182 name=play_done
    EVT t_us=28763710 name=live
    EVT t_us=28764449 name=btn lat_db_us=242 lat_edge_us=53410
    EVT t_us=29864443 name=rec_start
    EVT t_us=29865204 name=btn lat_db_us=940 lat_edge_us=54195
    REC pitch_cd=2287 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=30979835 name=play_start
    EVT t_us=30980614 name=btn lat_db_us=1372 lat_edge_us=52535
    REC stop records=48 blocks=1 duration_ms=960 gaps=3 max_int_ms=30
    EVT t_us=31037209 name=rec_stop
    EVT t_us=31853873 name=live
    EVT t_us=31854612 name=btn lat_db_us=416 lat_edge_us=56551
    EVT t_us=32232904 name=dump_done dur_us=5090265
    EVT t_us=32257187 name=dump_start
    EVT t_us=32409198 name=rec_start
    EVT t_us=32409961 name=btn lat_db_us=600 lat_edge_us=53893
    REC pitch_cd=1213 roll_cd=0 pan_us=2260 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1213 roll_cd=0 pan_us=2260 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1213 roll_cd=0 pan_us=2260 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=33074785 name=play_start
    EVT t_us=33075565 name=btn lat_db_us=1324 lat_edge_us=55557
    REC stop records=29 blocks=1 duration_ms=580 gaps=3 max_int_ms=35
    EVT t_us=33127489 name=rec_stop
    EVT t_us=33756917 name=play_done
    EVT t_us=34409526 name=live
    EVT t_us=34410262 name=btn lat_db_us=1034 lat_edge_us=56056
    EVT t_us=35279202 name=rec_start
    EVT t_us=35279963 name=btn lat_db_us=699 lat_edge_us=56930
    EVT t_us=35467738 name=dump_done dur_us=3210595
    EVT t_us=35521355 name=dump_start
    REC pitch_cd=564 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=564 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=564 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=36262334 name=imu_err
    EVT t_us=36266400 name=imu_ok
    EVT t_us=36313769 name=play_start
    EVT t_us=36314545 name=btn lat_db_us=309 lat_edge_us=53508
    REC stop records=45 blocks=1 duration_ms=900 gaps=2 max_int_ms=30
    EVT t_us=36372729 name=rec_stop
    EVT t_us=37189563 name=live
    EVT t_us=37190302 name=btn lat_db_us=1088 lat_edge_us=53245
    EVT t_us=38093726 name=rec_start
    EVT t_us=38094486 name=btn lat_db_us=247 lat_edge_us=56446
    REC pitch_cd=1891 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1202 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1202 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=38963691 name=play_start
    EVT t_us=38964468 name=btn lat_db_us=252 lat_edge_us=55439
    REC stop records=39 blocks=1 duration_ms=780 gaps=1 max_int_ms=30
    EVT t_us=39027427 name=rec_stop
    EVT t_us=39568750 name=live
    EVT t_us=39569488 name=btn lat_db_us=258 lat_edge_us=54462
    EVT t_us=40474357 name=dump_done dur_us=4953041
    EVT t_us=40516757 name=dump_start
    EVT t_us=40604201 name=rec_start
    EVT t_us=40604966 name=btn lat_db_us=603 lat_edge_us=51869
    REC pitch_cd=1779 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1779 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    REC pitch_cd=1779 roll_cd=0 pan_us=1500 tilt_us=2500 dz_cd=0 imu=
    EVT t_us=41538730 name=play_start
    EVT t_us=41539513 name=btn lat_db_us=252 lat_edge_us=56457
    REC stop records=42 blocks=1 duration_ms=840 gaps=2 max_int_ms=30
    EVT t_us=41591963 name=rec_stop
    EVT t_us=42304818 name=live
    EVT t_us=42305558 name=btn lat_db_us=1326 lat_edge_us=53033
    NOTE S3;
    STAT name=cmd n=82 min_us=104 avg_us=893 max_us=4829
    STAT name=btn n=30 min_us=1982 avg_us=2024 max_us=2065
    STAT name=imu n=4946 min_us=677 avg_us=2905 max_us=4844
    STAT name=pot n=495 min_us=23 avg_us=23 max_us=24
    STAT name=rec n=409 min_us=21 avg_us=70 max_us=3447
    STAT name=play n=343 min_us=466 avg_us=679 max_us=9373
    STAT name=oled n=79 min_us=68374 avg_us=223133 max_us=444765
    STAT name=telem n=331 min_us=3459 avg_us=26453 max_us=589858
    STAT name=i2c_burst n=4966 min_us=1723 avg_us=1731 max_us=2807
    STAT name=ctrl n=3376 min_us=26 avg_us=161 max_us=672
    STAT name=sd_write n=20 min_us=10281 avg_us=12128 max_us=18474
    STAT name=sd_read n=24 min_us=3722 avg_us=9608 max_us=14084
    STAT name=oled_txn n=3196 min_us=998 avg_us=1231 max_us=1956
    STAT name=uart_line n=573 min_us=900 avg_us=10871 max_us=124131
    STAT name=long_op n=4 min_us=3210508 avg_us=6218645 max_us=11620937
    STAT name=bus_wait n=4993 min_us=2305 avg_us=2319 max_us=3830
    LAT name=btn_db n=30 min_us=193 avg_us=632 max_us=1740
    LAT name=btn_edge n=30 min_us=47515 avg_us=54559 max_us=60897
    LAT name=cmd n=82 min_us=198 avg_us=15239 max_us=98336
    LAT name=imu2pwm n=3386 min_us=588 avg_us=2883 max_us=4531
    JIT name=imu period_us=5000 n=5011 min_us=-2314 max_us=10902 p99_us=10000 missed=223
    LOAD last_pct=100 min_pct=100 max_pct=100 windows=27
    I2C recov=1 timeouts=1 imu_err=1 imu_samples=7799 last_to=0x8d
    REC records=42 blocks=1 gaps=2 max_int_ms=30
    REC drops=0

### stack.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=cbe914ec-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    FATAL stack overflow task=Telem

### starve.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    QP starve 1000 t_us=2214510
    NOTE STARVE;
    STAT name=cmd n=3 min_us=4647 avg_us=340127 max_us=1010959
    STAT name=imu n=513 min_us=2671 avg_us=2779 max_us=3159
    STAT name=pot n=51 min_us=24 avg_us=24 max_us=24
    STAT name=oled n=11 min_us=4481 avg_us=153594 max_us=1104660
    STAT name=telem n=22 min_us=6484 avg_us=26653 max_us=374571
    STAT name=i2c_burst n=526 min_us=1713 avg_us=1716 max_us=1851
    STAT name=ctrl n=530 min_us=27 avg_us=27 max_us=179
    STAT name=oled_txn n=119 min_us=1001 avg_us=1235 max_us=1432
    STAT name=uart_line n=22 min_us=5548 avg_us=5915 max_us=8822
    STAT name=bus_wait n=539 min_us=2311 avg_us=2320 max_us=2473
    LAT name=cmd n=3 min_us=187 avg_us=1596 max_us=3619
    JIT name=imu period_us=5000 n=545 min_us=-1919 max_us=1000103 p99_us=2000 missed=1
    LOAD last_pct=74 min_pct=74 max_pct=91 windows=2
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=555 last_to=0x0
    REC records=0 blocks=0 gaps=0 max_int_ms=0
    REC drops=0
    OSTICK n=3850 min_ns=23500 avg_ns=44666 max_ns=156000
    CTXSW n=2802 per_s=934
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=1/20
    QUEUE Logger max_used=0/8
    QUEUE Sensor max_used=1/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=15/16
    POOL 2 min_free=3/4
    POOL 3 min_free=5/10
    POOL 4 min_free=5/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0

### vcd_trace.log

    EVT t_us=2089 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=7eb49375-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=215167 name=rec_start
    EVT t_us=3240896 name=live
    REC stop records=151 blocks=1 duration_ms=3020 gaps=0 max_int_ms=24
    EVT t_us=3305854 name=rec_stop
    EVT t_us=3365516 name=rec_start
    EVT t_us=4000349 name=imu_err
    EVT t_us=4004501 name=imu_ok
    EVT t_us=4052707 name=play_start
    EVT t_us=4053488 name=btn lat_db_us=1242 lat_edge_us=56287
    REC stop records=33 blocks=1 duration_ms=660 gaps=0 max_int_ms=25
    EVT t_us=4129871 name=rec_stop
    EVT t_us=4271798 name=dump_start
    EVT t_us=4855894 name=play_done
    EVT t_us=5349860 name=dump_done dur_us=1078102
    EVT t_us=5580265 name=calib_start
    EVT t_us=5929889 name=live
    EVT t_us=5930638 name=btn lat_db_us=296 lat_edge_us=51450
    EVT t_us=7511865 name=rec_start
    EVT t_us=7512642 name=btn lat_db_us=363 lat_edge_us=55408

### work.log

    EVT t_us=2090 name=boot
    ==== LR5 QP/C 8.1.6 + FreeRTOS | fw=acdd4d4e-cb622fe | NUCLEO-C031C6 | SYSCLK=48000000 | tick=1000 | reset=0x00 ====
    EVT t_us=612680 name=rec_start
    EVT t_us=613409 name=btn lat_db_us=194 lat_edge_us=51908
    EVT t_us=1190745 name=play_start
    EVT t_us=1191534 name=btn lat_db_us=236 lat_edge_us=50840
    REC stop records=29 blocks=1 duration_ms=580 gaps=0 max_int_ms=24
    EVT t_us=1255187 name=rec_stop
    EVT t_us=1626939 name=live
    EVT t_us=1627632 name=btn lat_db_us=456 lat_edge_us=52213
    EVT t_us=2049783 name=rec_start
    EVT t_us=2050537 name=btn lat_db_us=248 lat_edge_us=53937
    EVT t_us=2469743 name=play_start
    EVT t_us=2470515 name=btn lat_db_us=248 lat_edge_us=52343
    REC stop records=20 blocks=1 duration_ms=400 gaps=0 max_int_ms=23
    EVT t_us=2534477 name=rec_stop
    EVT t_us=2924939 name=live
    EVT t_us=2925641 name=btn lat_db_us=339 lat_edge_us=53486
    NOTE WORK_0;
    STAT name=cmd n=2 min_us=4776 avg_us=4918 max_us=5060
    STAT name=btn n=6 min_us=1973 avg_us=2033 max_us=2090
    STAT name=imu n=565 min_us=662 avg_us=2905 max_us=5666
    STAT name=pot n=57 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=49 min_us=21 avg_us=29 max_us=30
    STAT name=play n=33 min_us=488 avg_us=1584 max_us=3837
    STAT name=oled n=6 min_us=207997 avg_us=298841 max_us=424223
    STAT name=telem n=10 min_us=9626 avg_us=54453 max_us=438403
    STAT name=i2c_burst n=586 min_us=1713 avg_us=1726 max_us=2939
    STAT name=ctrl n=412 min_us=27 avg_us=163 max_us=2819
    STAT name=sd_write n=4 min_us=10605 avg_us=12286 max_us=14003
    STAT name=sd_read n=2 min_us=10382 avg_us=12012 max_us=13642
    STAT name=oled_txn n=255 min_us=999 avg_us=1261 max_us=1645
    STAT name=uart_line n=32 min_us=899 avg_us=10513 max_us=24373
    STAT name=bus_wait n=609 min_us=2311 avg_us=2345 max_us=3865
    LAT name=btn_db n=6 min_us=194 avg_us=286 max_us=456
    LAT name=btn_edge n=6 min_us=50840 avg_us=52454 max_us=53937
    LAT name=cmd n=2 min_us=3318 avg_us=10242 max_us=17167
    LAT name=imu2pwm n=250 min_us=594 avg_us=2977 max_us=5460
    JIT name=imu period_us=5000 n=628 min_us=-2225 max_us=2483 p99_us=2000 missed=0
    LOAD last_pct=97 min_pct=88 max_pct=97 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=638 last_to=0x0
    REC records=20 blocks=1 gaps=0 max_int_ms=23
    REC drops=0
    QP work 30 t_us=3480400
    EVT t_us=3917856 name=rec_start
    EVT t_us=3918661 name=btn lat_db_us=207 lat_edge_us=51422
    EVT t_us=4348794 name=play_start
    EVT t_us=4349579 name=btn lat_db_us=1345 lat_edge_us=52351
    REC stop records=15 blocks=1 duration_ms=300 gaps=4 max_int_ms=55
    EVT t_us=4450383 name=rec_stop
    EVT t_us=4868920 name=live
    EVT t_us=4869668 name=btn lat_db_us=1331 lat_edge_us=55489
    EVT t_us=5418826 name=rec_start
    EVT t_us=5419593 name=btn lat_db_us=1337 lat_edge_us=51370
    EVT t_us=5958882 name=play_start
    EVT t_us=5959660 name=btn lat_db_us=1434 lat_edge_us=51784
    REC stop records=19 blocks=1 duration_ms=380 gaps=5 max_int_ms=55
    EVT t_us=6047053 name=rec_stop
    EVT t_us=6407796 name=live
    EVT t_us=6408535 name=btn lat_db_us=16320 lat_edge_us=68365
    NOTE WORK_30;
    STAT name=cmd n=2 min_us=4919 avg_us=4961 max_us=5004
    STAT name=btn n=6 min_us=2041 avg_us=2058 max_us=2092
    STAT name=imu n=431 min_us=407 avg_us=3418 max_us=33655
    STAT name=pot n=44 min_us=24 avg_us=24 max_us=24
    STAT name=rec n=34 min_us=21 avg_us=31 max_us=85
    STAT name=play n=24 min_us=463 avg_us=1295 max_us=3750
    STAT name=oled n=4 min_us=263301 avg_us=472885 max_us=736057
    STAT name=telem n=5 min_us=10039 avg_us=244595 max_us=784925
    STAT name=i2c_burst n=454 min_us=1713 avg_us=1724 max_us=1885
    STAT name=ctrl n=324 min_us=27 avg_us=379 max_us=30714
    STAT name=sd_write n=4 min_us=10664 avg_us=10687 max_us=10708
    STAT name=sd_read n=2 min_us=10487 avg_us=12150 max_us=13814
    STAT name=oled_txn n=221 min_us=1000 avg_us=1270 max_us=1579
    STAT name=uart_line n=27 min_us=1013 avg_us=15491 max_us=44037
    STAT name=bus_wait n=475 min_us=2310 avg_us=2413 max_us=32831
    LAT name=btn_db n=6 min_us=207 avg_us=3662 max_us=16320
    LAT name=btn_edge n=6 min_us=51370 avg_us=55130 max_us=68365
    LAT name=cmd n=2 min_us=3490 avg_us=18824 max_us=34159
    LAT name=imu2pwm n=262 min_us=509 avg_us=3523 max_us=33356
    JIT name=imu period_us=5000 n=495 min_us=-2327 max_us=32435 p99_us=50000 missed=35
    LOAD last_pct=98 min_pct=98 max_pct=99 windows=3
    I2C recov=0 timeouts=0 imu_err=0 imu_samples=1157 last_to=0x0
    REC records=19 blocks=1 gaps=5 max_int_ms=55
    REC drops=0
    OSTICK n=3682 min_ns=28500 avg_ns=47791 max_ns=437145
    CTXSW n=2669 per_s=889
    QUEUE Capture max_used=0/6
    QUEUE Display max_used=2/4
    QUEUE Telem max_used=1/3
    QUEUE Console max_used=7/20
    QUEUE Logger max_used=2/8
    QUEUE Sensor max_used=3/8
    QUEUE Controller max_used=1/4
    QUEUE Bus max_used=1/8
    DEFER Capture min_free=5/5
    POOL 1 min_free=12/16
    POOL 2 min_free=3/4
    POOL 3 min_free=5/10
    POOL 4 min_free=2/7
    LOST lines=0 lines_isr=0 rx_bytes=0 bus_fail_fast=0
    QP work 0 t_us=7811629

