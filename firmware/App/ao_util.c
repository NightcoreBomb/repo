/**
 * ao_util.c — спільні допоміжні функції AO (лише API QP): рядок у консоль подією LOG.
 * У консоль пише тільки Console (власник UART, методичка §4.1): інші AO форматують рядок у
 * динамічну подію і надсилають їй. Нестача пулу або місця в черзі Console — втрата рядка з
 * лічильником (meas: lost_lines), а не блокування відправника.
 */
#include <stdarg.h>
#include <string.h>
#include "ao.h"
#include "meas.h"
#include "plat.h"

#ifndef FW_ID
#define FW_ID "dev"
#endif
const char *const g_fw_id = FW_ID;

const char *app_mode_str(unsigned m)
{
  return m == MODE_REC ? "REC" : (m == MODE_PLAY ? "PLAY" : "LIVE");
}

static LogEvt *log_new(void)
{
  LogEvt *e = Q_NEW_X(LogEvt, 1U, LOG_SIG);        /* запас 1 блок — для рядків з ISR-контексту */
  if (!e) g_meas.lost_lines++;
  return e;
}

static bool log_post(QActive const *sender, LogEvt *e)
{
  Q_UNUSED_PAR(sender);
  if (QACTIVE_POST_X(AO_Console, &e->super, 2U, sender)) return true;
  g_meas.lost_lines++;                              /* подія повернулась у пул сама */
  return false;
}

void ao_log(QActive const *sender, const char *fmt, ...)
{
  LogEvt *e = log_new();
  if (!e) return;
  va_list ap;
  va_start(ap, fmt);
  plat_vfmt(e->s, sizeof e->s, fmt, ap);
  va_end(ap);
  e->s[sizeof e->s - 1u] = '\0';
  (void)log_post(sender, e);
}

bool ao_log_str(QActive const *sender, const char *s)
{
  Q_UNUSED_PAR(sender);
  LogEvt *e = log_new();
  if (!e) { g_meas.lost_lines--; return false; }   /* викликач повторить — це не втрата */
  strncpy(e->s, s, sizeof e->s - 1u);
  e->s[sizeof e->s - 1u] = '\0';
  if (QACTIVE_POST_X(AO_Console, &e->super, 2U, sender)) return true;
  return false;
}

void ao_arm_next(QTimeEvt *te, uint32_t *next_ms, uint32_t period_ms)
{
  uint32_t now = plat_millis();
  *next_ms += period_ms;
  int32_t d = (int32_t)(*next_ms - now);
  if (d <= 0) { *next_ms = now + period_ms; d = (int32_t)period_ms; }   /* пропущено — ресинхронізація */
  /* П-38: подію могли перевзвести (CFG: rate/telem/oled), поки стара вже стояла в черзі —
     QTimeEvt_armX на зведену подію порушує контракт (qf_time). Тому спершу зняти */
  (void)QTimeEvt_disarm(te);
  QTimeEvt_armX(te, MS(d), 0U);
}
