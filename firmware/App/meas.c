/**
 * meas.c — вимірювальні лічильники і вивід `stats`/`hist` (формат ЛР3–ЛР4: tools/lr3_metrics.py).
 * Друкує лише Console (власник UART): meas_print_* викликається з її обробника.
 */
#include "meas.h"
#include "ao.h"
#include "plat.h"
#include "os.h"

meas_t g_meas;

static const char *const st_name[T_COUNT] = {
  "loop", "cmd", "btn", "imu", "pot", "rec", "play", "oled", "telem",
  "i2c_burst", "ctrl", "sd_write", "sd_read", "oled_txn", "uart_line", "long_op", "bus_wait"
};
static const char *const lat_name[L_COUNT] = { "btn_db", "btn_edge", "cmd", "imu2pwm" };

uint32_t meas_cyc_us(uint32_t cyc) { return cyc / plat_cyc_per_us(); }

void meas_done(int id, uint32_t t0)
{
  perf_add_us(&g_meas.st[id], meas_cyc_us(plat_cycles() - t0));
}

void meas_reset(void)
{
  meas_t *m = &g_meas;
  for (int i = 0; i < T_COUNT; i++) { perf_reset(&m->st[i]); m->st[i].name = st_name[i]; }
  for (int i = 0; i < L_COUNT; i++) { perf_reset(&m->lat[i]); m->lat[i].name = lat_name[i]; }
  m->jit_imu.name = "imu";
  if (!m->jit_imu.period_us) m->jit_imu.period_us = IMU_PERIOD_US;
  perf_jit_reset(&m->jit_imu);
  perf_load_reset(&m->load, plat_cycles(), 1000u * 1000u * plat_cyc_per_us());
  m->oled_frames = 0;
  m->oled_frames_t0 = plat_millis();
  m->rec_gaps = m->rec_max_int = m->rec_drops = 0;
  if (os_running()) os_stats_reset();
  m->load_win_t0 = plat_us();
  m->load_idle0 = os_running() ? os_idle_us() : 0;
}

static void print_stat(const char *kind, const perf_stat_t *s)
{
  if (!s->n) return;
  plat_log("%s name=%s n=%lu min_us=%lu avg_us=%lu max_us=%lu\r\n", kind, s->name,
           (unsigned long)s->n, (unsigned long)s->min_us, (unsigned long)perf_avg_us(s),
           (unsigned long)s->max_us);
}

void meas_print_stats(const char *mode, unsigned oled_mode, unsigned telem_ms, uint32_t busy_us)
{
  meas_t *m = &g_meas;
  uint32_t ms = plat_millis(), dt = ms - m->oled_frames_t0;
  plat_log("STAT BEGIN fw=%s t_ms=%lu mode=%s oled_mode=%u telem_ms=%u imu_hz=%lu load_us=%lu\r\n",
           g_fw_id, (unsigned long)ms, mode, oled_mode, telem_ms,
           (unsigned long)(1000000u / m->jit_imu.period_us), (unsigned long)busy_us);
  for (int i = 0; i < T_COUNT; i++) print_stat("STAT", &m->st[i]);
  for (int i = 0; i < L_COUNT; i++) print_stat("LAT", &m->lat[i]);
  const perf_jit_t *j = &m->jit_imu;
  plat_log("JIT name=imu period_us=%lu n=%lu min_us=%ld max_us=%ld p99_us=%lu missed=%lu\r\n",
           (unsigned long)j->period_us, (unsigned long)j->n, (long)(j->n ? j->jmin_us : 0),
           (long)(j->n ? j->jmax_us : 0), (unsigned long)perf_jit_p99_us(j), (unsigned long)j->missed);
  plat_log("LOAD last_pct=%u min_pct=%u max_pct=%u windows=%lu\r\n", m->load.last_pct,
           m->load.windows ? m->load.min_pct : 0, m->load.max_pct, (unsigned long)m->load.windows);
  plat_log("RX bytes=%lu dropped=%lu ore=%lu\r\n", (unsigned long)m->rx_bytes,
           (unsigned long)m->rx_dropped, (unsigned long)m->rx_ore);
  plat_log("I2C recov=%lu timeouts=%lu imu_err=%lu imu_samples=%lu last_to=0x%x\r\n",
           (unsigned long)plat_i2c_recoveries(), (unsigned long)plat_i2c_timeouts(),
           (unsigned long)m->imu_errors, (unsigned long)m->imu_samples, plat_i2c_last_to());
  plat_log("REC records=%lu blocks=%u gaps=%lu max_int_ms=%lu\r\n", (unsigned long)m->rec_records,
           m->rec_blocks, (unsigned long)m->rec_gaps, (unsigned long)m->rec_max_int);
  plat_log("OLED frames=%lu fps_x10=%lu\r\n", (unsigned long)m->oled_frames,
           (unsigned long)(dt ? m->oled_frames * 10000u / dt : 0));
  /* ЛР5: heap ОС для AO не використовується (уся пам'ять статична) → heap=0 */
  plat_log("MEM stack_used=%lu stack_size=%lu ram_static=%lu heap=0 first_imu_us=%lu\r\n",
           (unsigned long)plat_stack_used(), (unsigned long)plat_stack_size(),
           (unsigned long)plat_ram_static(), (unsigned long)m->first_imu_us);
  plat_log("QREC drops=%lu\r\n", (unsigned long)m->rec_drops);
  plat_log("STAT END\r\n");
}

void meas_print_hist(void)
{
  plat_log("HIST name=imu");
  for (int i = 0; i < PERF_JH_BINS; i++)
    plat_log(" lt%lu=%u", (unsigned long)perf_jh_edges_us[i], g_meas.jit_imu.hist[i]);
  plat_log("\r\n");
}
