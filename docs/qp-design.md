# Проєкт застосунку на QP/C (ЛР5)

Той самий продукт (Motion-Mirroring Teleoperator, PRD — [`PRD.md`](PRD.md)), що в ЛР3 (super loop)
і ЛР4 (задачі FreeRTOS). У ЛР5 кожна задача ЛР4 стала **активним об'єктом** (AO) QP/C 8.1.6 з власною
ієрархічною машиною станів, черговою подій і задачею FreeRTOS. Взаємодія — лише подіями.
М'ютекси замінено AO-власниками ресурсів.

- Прошивка: `firmware/App/` (AO), `firmware/Middlewares/qpc/` (QP/C 8.1.6, [`VERSION.md`](../firmware/Middlewares/qpc/VERSION.md)).
- Діаграми: [`statecharts/`](statecharts/) — джерела Graphviz `*.dot`, зображення `*.png`
  (`tools/lr5_statecharts.py`).
- Метрики й сценарії: [`comparison.md`](comparison.md), [`lab5-report.md`](lab5-report.md).

## 1. Активні об'єкти і пріоритети

| AO | Пріор. | Задача ЛР4 → AO | Чим володіє | Черга | Стек, Б | Стани (суперстани) |
|---|---:|---|---|---:|---:|---|
| Bus | 8 | м'ютекс I²C → AO-власник | I²C: MPU-6050 + SSD1306 | 8 | 592 | bus{serving, fault} |
| Controller | 7 | `btn` (6) | режим продукту; розсилає MODE | 4 | 464 | active{live, storage{recording, playing}} |
| Sensor | 6 | `imu` (5) | фільтр, серво (TIM3), АЦП | 8 | 416 | common{noimu, imu{tracking, degraded}} |
| Logger | 5 | `journal` (4) + м'ютекс SD | microSD (SPI) | 8 | 464 | nosd, ready{idle, recording, playing} |
| Console | 4 | `cmd` (3) + м'ютекс UART | UART TX | 20 | 608 | serving |
| Display | 3 | `oled` (2) | — (I²C — через Bus) | 4 | 512 | absent, active{idle, drawing} |
| Telem | 2 | `telem` (2) | — | 3 | 464 | top{on, off} |
| Capture | 1 | `long_op` (1) + `q_long` | — | 6 (+5 відкладених) | 528 | capture{idle, busy{dumping, calibrating}} |

Стек і черга — розміри вимірюваної прошивки (`docs/metrics/fw/lab5.hex`, коміт `cb622fe`, тег `lab5`);
вибрано за `tasks`/`qstat` після S3 і за графом викликів компілятора (`-fcallgraph-info`, журнал П-34).
Задача idle — 192 Б (`configMINIMAL_STACK_SIZE 48`, використано 80 Б), резерв MSP — 704 Б (584 Б).
Після S3 (`qp/s3_qp.log`) найменший запас стека — Controller 60 Б і Console 72 Б.

**Обґрунтування пріоритетів (PRD):**

- **Bus — найвищий (8).** Власник ресурсу має бути вищим за всіх клієнтів (Sensor 6, Display 3, Capture 1):
  запит обслуговується одразу, жоден AO середнього пріоритету не витіснить власника, поки клієнт
  чекає (п. 5.8 методички; аналог протоколу стелі пріоритетів). Інверсія неможлива за побудовою.
- **Controller (7)** — реакція на кнопку (FR-06): крок короткий (≈ 0.2 мс), а затримка понад 100 мс
  помітна людині.
- **Sensor (6)** — найжорсткіший період: 200 Гц, FR-01 (±2 %), FR-03 (IMU→PWM ≤ 50 мс).
- **Logger (5)** вищий за CLI: інтервал запису ≤ 25 мс (FR-07) — вимога продукту, а не зручності.
- **Console (4)** — відповідь на команду «без затримки» (FR-11), але не за рахунок керування.
- **Display (3)** — кадр OLED ≥ 5/с (FR-10). Вище Telem, бо кадр — 17 кроків Bus, а телеметрія — один
  рядок; нижче Console, бо інакше команда чекала весь кадр (до 400 мс, П-43).
- **Telem (2)** — рядок раз на 100 мс (FR-11), м'який дедлайн.
- **Capture (1)** — `dump`, `calib` і навантаження `load`: довгі операції, які в ЛР3 блокували все.

## 2. Події

| Сигнал | Від → до | Тип події, пул | Спосіб |
|---|---|---|---|
| MODE | Controller → Sensor, Logger, Console | U32Evt, 1 | три прямі події (POST); `qf_ps` прибрано (П-44) |
| BUTTON | tick hook (debounce) → Controller | BtnEvt, 1 | `QACTIVE_POST_FROM_ISR` |
| LINE | USART2 ISR → Console | LineEvt, 4 (П-40) | `QACTIVE_POST_X_FROM_ISR`, запас 1; втрата → `LOST lines_isr` |
| LOG | будь-який AO → Console | LogEvt, 4 | `QACTIVE_POST_X`, запас 2; втрата → `LOST lines` |
| MODE_REQ | Console → Controller | U32Evt, 1 | POST |
| CFG | Console → Sensor/Telem/Display/Bus/Capture | CfgEvt, 2 | POST |
| BUS_REQ / BUS_DONE | Sensor, Display, Capture ↔ Bus | BusReqEvt/BusDoneEvt, 3 | POST (запит із `reply`) |
| QUERY / SNAPSHOT | Telem, Display, Console ↔ Sensor | QueryEvt 1 / SnapEvt 3 | POST; Console тримає не більше одного запиту і відповідає на всі `status`, що накопичились (П-46) |
| REC_SAMPLE | Sensor → Logger | RecEvt, 1 | `QACTIVE_POST_X`, запас 1; втрата → `QREC drops` |
| PLAY_POS | Logger → Sensor | PosEvt, 1 | POST |
| BIAS | Capture → Sensor | BiasEvt, 2 | POST |
| DUMP_REQ / DUMP_DATA | Capture ↔ Logger | DumpReqEvt 1 / DumpDataEvt 3 | POST |
| DIR_INFO | Logger → Console | U32Evt, 1 | POST |
| CAPTURE_REQ | Console → Capture | U32Evt, 1 | POST; у `busy` — `QActive_defer` |
| READY | main → Console | статична | POST до старту планувальника (П-37) |
| SENSOR_TICK, TELEM_TICK, OLED_TICK, PLAY_TICK, CAPTURE_TICK, LOAD_TICK, BUS_RECOVER | часові події | `QTimeEvt` | `QTIMEEVT_TICK_FROM_ISR` у tick hook |

Пули (статичні, `main.c`): 1 — 16 × 16 Б, 2 — 4 × 24 Б, 3 — 10 × 48 Б (BusReq, BusDone, Snap, DumpData),
4 — 7 × 96 Б (LogEvt і LineEvt, П-40); разом 1 504 Б. `Static_assert` у `main.c` перевіряє, що кожен тип
потрапляє у свій пул. Запас після S3: 9/16, 3/4, 2/10, 1/7.

**Часові події періодичних AO — одноразові** з перевзведенням на наступний дедлайн (`ao_arm_next`).
Періодична `QTimeEvt` у витісненому AO низького пріоритету переповнювала його чергу
(`Q_onError qf_port 630`, П-35), а перевзведення поверх події, що вже стоїть у черзі, порушувало
контракт `qf_time` (П-38).

## 3. Заміна механізмів ЛР4

| Механізм ЛР4 | Чим замінено в ЛР5 |
|---|---|
| задача `btn` + сповіщення з tick hook | AO Controller; BUTTON — подія з tick hook (`Q_NEW_FROM_ISR` + `POST_FROM_ISR`) |
| задача `imu` + `vTaskDelayUntil(5 мс)` | AO Sensor; часова подія SENSOR_TICK |
| задача `journal` + черга `q_rec` (8 × 8 Б) | AO Logger; подія REC_SAMPLE у черзі Logger (8) |
| задача `cmd` + сповіщення з USART ISR + кільце RX | AO Console; ISR збирає рядок і надсилає LINE |
| задачі `telem`, `oled` + `vTaskDelayUntil` | AO Telem, Display; часові події |
| задача `long_op` + черга `q_long` | AO Capture; CAPTURE_REQ, `QActive_defer`/`recall` |
| **м'ютекс I²C** | **AO Bus** (власник; BUS_REQ/BUS_DONE) |
| **м'ютекс журналу/SD** | **AO Logger** (власник SD; DUMP_REQ від Capture) |
| **м'ютекс UART-виводу** | **AO Console** (власник UART TX; LOG від інших AO) |
| глобальні `a->pitch_cd` тощо, читання з чужої задачі | знімок SNAPSHOT від Sensor за запитом QUERY |
| `heap_4` для задач і черг | усе статично: `xTaskCreateStatic`/`xQueueCreateStatic` (порт QP), пули, `configSUPPORT_DYNAMIC_ALLOCATION 0` |

## 4. AO-власники ресурсів

| Ресурс | Власник (пріор.) | Клієнти | Протокол | Збої |
|---|---|---|---|---|
| I²C (MPU-6050, SSD1306) | Bus (8) | Sensor (6): читання IMU 14 Б; Display (3): вікно або 8 Б даних OLED (П-39); незмінений рядок не надсилається (П-43); Capture (1): читання для `calib` | BUS_REQ{reply, op, n, d} → один обмін у RTC-кроці → BUS_DONE{op, st, data} | 3 збої поспіль → `fault`: відповідь `EBUSY` одразу, проба раз на 100 мс → `serving`. Клієнти не чекають таймауту |
| microSD (SPI) | Logger (5) | Sensor: REC_SAMPLE; Capture: DUMP_REQ | REC_SAMPLE без відповіді; DUMP_REQ{blk, off} → DUMP_DATA 32 Б | помилка запису → `ERR sd_write`; без SD — стан `nosd`, DUMP_DATA з помилкою |
| UART TX | Console (4) | усі AO: LOG | LOG{рядок} → друк | пул 4 або черга повні → рядок відкинуто, `LOST lines` |
| Серво (TIM3), АЦП | Sensor (6) | Logger: PLAY_POS | PLAY_POS{pan, tilt} | — |

Пріоритет власника вищий за пріоритет кожного клієнта, тож очікування клієнта обмежене одним кроком
власника (найдовший обмін Bus — читання IMU 1.7 мс у критичній секції, П-36) плюс чергою запитів
перед ним.

## 5. Порт QP/C на FreeRTOS (BSP)

- `QActive_start` — задача з `xTaskCreateStatic`, черга з `xQueueCreateStatic`; **початковий перехід AO
  виконується ще в `QActive_start`**, до старту планувальника (П-37).
- `QF_CRIT_ENTRY` = `taskENTER_CRITICAL`; з ISR — `...FROM_ISR`-API.
- HAL ядра немає: `Core/Src/hal_tick.c` дає `HAL_GetTick`/`HAL_Delay` і налаштовує SysTick (П-33).
- Хук тіку (`vApplicationTickHook`, `App/bsp.c`): `HAL_IncTick`, debounce кнопки → BUTTON,
  відкладений рядок RX (П-29), `QTIMEEVT_TICK_FROM_ISR`.
- `Q_onError` (`App/bsp.c`): переходить на MSP і друкує `FATAL Q_onError module=… id=… task=…`,
  потім скидає МК (П-34). `reset` так само переходить на MSP перед скиданням (П-41).
- NVIC: SysTick, PendSV і USART2 — однаковий пріоритет 3 (найнижчий на M0+), тож ISR, що викликають
  QP, не вкладаються. Wokwi не маскує їх `PRIMASK` — обхід у `Core/Src/os_simfix.c` (П-29 з ЛР4).
- FreeRTOS видно лише в `App/bsp.c`, `Core/`, `Platform/`. Стенд (`App/qptest.c`) — лише у збірці QPTEST.

## 6. Перевірка §4.4

```
$ grep -nE "xQueue|xSemaphore|vTask|xTask|taskENTER|portMAX_DELAY|FreeRTOS\.h" \
       firmware/App/*.c firmware/App/*.h | grep -v "App/bsp\.[ch]"
$                                       # порожньо
$ grep -n "volatile" firmware/App/*.c firmware/App/*.h | grep -v "bsp\.c\|qptest"
$                                       # порожньо: volatile лише в BSP (ISR) і стенді
```

Винятки (описані і обмежені):

1. **`g_meas`** (`App/meas.h`) — лічильники вимірювань, які пишуть різні AO і ISR, а читає Console
   (`stats`). Методичка дозволяє це для вимірювального коду. На логіку продукту не впливають.
2. **`g_qpt`** (`App/qptest.h`) — прапорці стенда сценаріїв §9.2–9.3; є лише у збірці `QPTEST`.
3. **`App/bsp.c`** — BSP: єдине місце App з FreeRTOS (хук тіку, ISR, звіти `tasks`/`qstat`).

Інших спільних змінних, м'ютексів і семафорів у прикладному шарі немає. Навмисне порушення
(м'ютекс I²C у Sensor/Display, `vTaskDelay` в обробниках) є лише у збірках стенда `QPTEST=1|2`.

## 7. Діаграми

- Діаграми станів AO: [bus](statecharts/bus.png), [controller](statecharts/controller.png),
  [sensor](statecharts/sensor.png), [logger](statecharts/logger.png), [console](statecharts/console.png),
  [telem](statecharts/telem.png), [display](statecharts/display.png), [capture](statecharts/capture.png).
- Взаємодія: [interaction.png](statecharts/interaction.png).
- Послідовність S3: [s3_sequence.png](statecharts/s3_sequence.png), підтвердження аналізатором —
  [s3_sequence_vcd.png](statecharts/s3_sequence_vcd.png) (`docs/captures/lr5_aos.vcd`, `trace pins`).

Відповідність коду: 31 стан (разом із суперстанами), 23 переходи між станами без початкових і внутрішніх;
`grep -c "Q_TRAN(" firmware/App/*.c` дає 37 місць (разом з 11 початковими переходами і кількома місцями
одного переходу, напр. `dumping → idle`).
