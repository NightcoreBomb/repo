/**
 * ao.h — ЛР5: активні об'єкти продукту на QP/C 8.1.6 поверх FreeRTOS V11.1.0.
 *
 * Той самий продукт, що в ЛР3 (super loop) і ЛР4 (задачі FreeRTOS). Змінено лише організацію:
 * кожна задача ЛР4 стала активним об'єктом (AO) з машиною станів, м'ютекси — AO-власниками
 * ресурсів, черги й сповіщення — подіями. Схема — docs/qp-design.md, діаграми — docs/statecharts/.
 *
 *   AO          пріоритет  задача ЛР4 / ресурс       чим володіє
 *   Bus             8      м'ютекс I²C               шина I²C: MPU-6050 + SSD1306
 *   Controller      7      btn (6)                   режим продукту (ієрархічна МС)
 *   Sensor          6      imu (5)                   IMU-фільтр, серво (PWM), потенціометр (АЦП)
 *   Logger          5      journal (4) + м'ютекс SD  microSD: журнал, відтворення, читання для dump
 *   Console         4      cmd (3) + м'ютекс UART    UART TX: усі рядки в консоль пише лише він
 *   Telem           3      telem (2)                 —
 *   Display         2      oled (2)                  —
 *   Capture         1      long_op (1)               довгі операції dump, calib; `load N`
 *
 * Правила (методичка ЛР5 §4.1): файли AO використовують лише API QP і модулі продукту, без
 * FreeRTOS; AO не блокуються; дані AO приватні (поля структури); спільні — лише вимірювальні
 * лічильники (App/meas.h). FreeRTOS видно тільки в App/bsp.c, Core/Src/main.c і Platform/.
 */
#ifndef APP_AO_H
#define APP_AO_H

#include <stdbool.h>
#include <stdint.h>
#include "qpc.h"
#include "mpu6050.h"
#include "ssd1306.h"
#include "sdcard.h"
#include "traj.h"

#define APP_FW_TAG        "LR5"

#if defined(LR5_QPTEST) && LR5_QPTEST == 2
#define LR5_MUTEX 1                 /* стенд §9.3.1: I²C під м'ютексом FreeRTOS (make QPTEST=2) */
#endif

/* Періоди — ті самі, що в ЛР3–ЛР4 (docs/tasks.md) */
#define IMU_PERIOD_US     5000u     /* FR-01: 200 Гц */
#define POT_EVERY_TICKS   10u       /* FR-04: потенціометр кожні 50 мс = 10 періодів IMU */
#define OLED_PERIOD_MS    200u      /* FR-10: ≥ 5 Гц */
#define TELEM_PERIOD_MS   100u      /* FR-11 */
#define REC_PERIOD_MS     TRAJ_PERIOD_MS   /* FR-07/08: 50 Гц */
#define REC_GAP_MS        25u       /* FR-07: інтервал між записами > 25 мс = пропуск */
#define BUS_FAIL_LIMIT    3u        /* 3 збої поспіль → Bus у стан fault */
#define BUS_RECOVER_MS    100u      /* fault: спроба відновлення шини (одна транзакція) */

#ifndef LR4_TICK_HZ
#define LR4_TICK_HZ 1000
#endif
#define BSP_TICKS_PER_SEC ((uint32_t)LR4_TICK_HZ)   /* = configTICK_RATE_HZ (make TICK_HZ=200, §9.2) */
/* П-35: періодична подія часу в AO низького пріоритету переповнює його чергу, поки AO
   витіснений (QTimeEvt постить без запасу → Q_onError qf_port 630). Тому для таких AO —
   одноразова подія, перевзведена на наступний дедлайн (без накопичення дрейфу). */
void ao_arm_next(QTimeEvt *te, uint32_t *next_ms, uint32_t period_ms);
#define MS(ms_)  ((uint32_t)((((uint32_t)(ms_)) * BSP_TICKS_PER_SEC + 999u) / 1000u))

/* Пріоритети AO (1..QF_MAX_ACTIVE, більше — вищий; = пріоритет задачі FreeRTOS) */
/* П-43: Display (FR-10 ≥ 5 Гц) вище за Telem: кожен шматок OLED вимагає кроку Display між обмінами
   Bus, а на пріоритеті 2 при CPU 93–99 % він отримував 1–1.6 кадр/с. Вище за Console (FR-11) — ні:
   прогін 494ec6c з Display (4) > Console (3) дав відповідь на команду в S3 до 400 мс (ЛР4 — 73 мс) */
enum { PRIO_CAPTURE = 1, PRIO_TELEM, PRIO_DISPLAY, PRIO_CONSOLE, PRIO_LOGGER, PRIO_SENSOR,
       PRIO_CONTROLLER, PRIO_BUS };

typedef enum { MODE_LIVE = 0, MODE_REC, MODE_PLAY } app_mode_t;

/* ---------------- сигнали ---------------- */
enum Signals {
  MODE_SIG = Q_USER_SIG,  /* публікується Controller: новий режим (U32Evt) */
  MAX_PUB_SIG,
  BUTTON_SIG = MAX_PUB_SIG, /* tick hook (debounce) → Controller (BtnEvt) */
  LINE_SIG,               /* RX ISR → Console: рядок команди (LineEvt) */
  LOG_SIG,                /* будь-який AO → Console: готовий рядок для UART (LogEvt) */
  MODE_REQ_SIG,           /* Console → Controller: команда mode (U32Evt: 0..2, 3 — наступний) */
  CFG_SIG,                /* Console → AO: налаштування (CfgEvt) */
  BUS_REQ_SIG,            /* клієнт → Bus: запит обміну (BusReqEvt, з replyTo) */
  BUS_DONE_SIG,           /* Bus → клієнт: результат (BusDoneEvt) */
  BUS_RECOVER_SIG,        /* часова подія Bus у стані fault */
  SENSOR_TICK_SIG,        /* часова подія Sensor: період IMU */
  QUERY_SIG,              /* Telem/Display/Console → Sensor: знімок стану (QueryEvt) */
  SNAPSHOT_SIG,           /* Sensor → запитувач (SnapEvt) */
  REC_SAMPLE_SIG,         /* Sensor → Logger: запис траєкторії (RecEvt) — замість черги q_rec */
  PLAY_POS_SIG,           /* Logger → Sensor: положення серво з журналу (PosEvt) */
  BIAS_SIG,               /* Capture → Sensor: результат calib (BiasEvt) */
  PLAY_TICK_SIG,          /* часова подія Logger: темп відтворення 20 мс */
  DUMP_REQ_SIG,           /* Capture → Logger: каталог або 32 байти блока (DumpReqEvt) */
  DUMP_DATA_SIG,          /* Logger → Capture (DumpDataEvt) */
  DIR_INFO_SIG,           /* Logger → Console: блоків у журналі (U32Evt) — для `status` */
  TELEM_TICK_SIG,         /* часова подія Telem */
  OLED_TICK_SIG,          /* часова подія Display */
  CAPTURE_REQ_SIG,        /* Console → Capture: довга операція (U32Evt: CAP_DUMP/CAP_CALIB) */
  CAPTURE_TICK_SIG,       /* часова подія Capture: крок calib 5 мс / повтор рядка dump */
  LOAD_TICK_SIG,          /* часова подія Capture: штучне навантаження `load N` раз на тік */
  READY_SIG,              /* main → Console (статична): перша подія після старту планувальника */
#ifdef LR5_QPTEST
  QPT_TICK_SIG,           /* стенд §9.3 (make QPTEST=1): часова подія Controller/Logger/Capture */
  QPT_STARVE_SIG,         /* стенд §9.2 «голодування»: Controller надсилає собі */
#endif
  MAX_SIG
};

/* ---------------- події ---------------- */
typedef struct { QEvt super; uint32_t v; } U32Evt;
typedef struct { QEvt super; uint32_t press_cyc, edge_cyc; } BtnEvt;
typedef struct { QEvt super; uint32_t t_eol_cyc; char s[40]; } LineEvt;
#define LOG_LEN 88u
typedef struct { QEvt super; char s[LOG_LEN]; } LogEvt;

enum { CFG_RATE = 1, CFG_ANGLE, CFG_TELEM, CFG_OLED, CFG_FAULT, CFG_LOAD };
typedef struct { QEvt super; uint8_t key; int32_t a, b, c; } CfgEvt;

enum { BUS_IMU_READ = 1, BUS_OLED_WIN, BUS_OLED_DATA };
typedef struct { QEvt super; QActive *reply; uint8_t op, n; uint8_t d[32]; } BusReqEvt;
typedef struct { QEvt super; uint8_t op; int8_t st; mpu6050_data_t data; } BusDoneEvt;

enum { Q_TELEM = 1, Q_OLED, Q_STATUS };
typedef struct { QEvt super; QActive *reply; uint8_t kind; } QueryEvt;
typedef struct {
  QEvt super;
  uint8_t kind, mode;
  int8_t  imu_st;
  int32_t pitch_cd, roll_cd, dz_cd;
  uint16_t pan_us, tilt_us;
  uint16_t rec_s, play_s, play_total_s;
} SnapEvt;

typedef struct { QEvt super; uint32_t t_ms; int16_t pan, tilt; } RecEvt;
typedef struct { QEvt super; int16_t pan, tilt; uint16_t play_s, total_s; } PosEvt;
typedef struct { QEvt super; int32_t bias[3]; } BiasEvt;

#define DUMP_INFO 0xFFFFu                /* DumpReqEvt.blk: запит каталогу */
typedef struct { QEvt super; QActive *reply; uint16_t blk, off; } DumpReqEvt;
typedef struct { QEvt super; int8_t st; uint16_t blk, off; uint8_t d[32]; } DumpDataEvt;

enum { CAP_DUMP = 1, CAP_CALIB = 2 };

/* ---------------- активні об'єкти ---------------- */
extern QActive * const AO_Bus;
extern QActive * const AO_Controller;
extern QActive * const AO_Sensor;
extern QActive * const AO_Logger;
extern QActive * const AO_Console;
extern QActive * const AO_Telem;
extern QActive * const AO_Display;
extern QActive * const AO_Capture;

/* Конструктори: стан пристроїв після перевірки FR-12 (main.c) — лише для читання */
void Bus_ctor(mpu6050_t *imu, ssd1306_t *oled, bool oled_ok);
void Controller_ctor(bool sd_ok);
void Sensor_ctor(bool imu_ok, int imu_status, int32_t dz_cd);
/* Logger читає каталог журналу (FR-09) сам — він власник SD; повертає dir_ok і копію каталогу.
   Викликається в main.c ДО будь-яких викликів QP (див. logger.c) */
bool Logger_load(sdcard_t *sd, bool sd_ok, traj_dir_t *dir_out);
void Logger_ctor(void);
void Console_ctor(bool sd_ok, uint16_t dir_blocks);
void Telem_ctor(void);
void Display_ctor(bool oled_ok);
void Capture_ctor(bool imu_ok);

/* Рядок у консоль від будь-якого AO: подія LOG для Console (власника UART). Якщо пул або
   черга Console заповнені — рядок втрачено з лічильником (meas: lost_lines). */
void ao_log(QActive const *sender, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
/* Те саме з готового тексту; false — пул/черга заповнені (подію не створено) */
bool ao_log_str(QActive const *sender, const char *s);

const char *app_mode_str(unsigned m);
extern const char *const g_fw_id;

#ifdef LR5_QPTEST
#include "qptest.h"
#endif

#endif
