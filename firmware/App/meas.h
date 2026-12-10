/**
 * meas.h — вимірювальні лічильники ЛР5 (ті самі метрики й формат, що в ЛР3–ЛР4).
 *
 * Єдині дані, спільні для кількох AO: методичка ЛР5 §4.1 дозволяє виняток для вимірювальних
 * лічильників. Кожен лічильник пише один AO (його власник), Console лише читає їх для `stats`
 * і обнуляє за `stats reset`. На логіку продукту ці дані не впливають.
 */
#ifndef APP_MEAS_H
#define APP_MEAS_H

#include <stdint.h>
#include "perf.h"

enum {
  T_LOOP = 0, T_CMD, T_BTN, T_IMU, T_POT, T_REC, T_PLAY, T_OLED, T_TELEM,
  B_I2C_BURST, B_CTRL, B_SD_WRITE, B_SD_READ, B_OLED_TXN, B_UART_LINE, B_LONG,
  B_BUS_WAIT,                         /* ЛР5: Sensor від BUS_REQ до BUS_DONE (ЛР4: очікування м'ютекса) */
  T_COUNT
};
enum { L_BTN_DB = 0, L_BTN_EDGE, L_CMD, L_CTRL, L_COUNT };

typedef struct {
  perf_stat_t st[T_COUNT];
  perf_stat_t lat[L_COUNT];
  perf_jit_t  jit_imu;
  perf_load_t load;
  uint32_t load_win_t0, load_idle0;
  uint32_t imu_errors, imu_samples, first_imu_us;   /* Sensor */
  uint32_t rec_records, rec_gaps, rec_max_int, rec_drops;  /* Logger (drops — Sensor) */
  uint16_t rec_blocks;
  uint32_t oled_frames, oled_frames_t0;             /* Display */
  uint32_t lost_lines;                              /* рядки, що не потрапили до Console */
  uint32_t lost_lines_isr, rx_dropped, rx_bytes, rx_ore;   /* RX ISR (bsp.c) */
  uint32_t bus_fail_fast;                           /* Bus: запитів відхилено у стані fault */
} meas_t;

extern meas_t g_meas;

void meas_reset(void);                  /* `stats reset`, `rate` */
uint32_t meas_cyc_us(uint32_t cyc);
void meas_done(int id, uint32_t t0_cyc); /* STAT id += (зараз − t0) */
void meas_print_stats(const char *mode, unsigned oled_mode, unsigned telem_ms, uint32_t busy_us);
void meas_print_hist(void);

#endif
