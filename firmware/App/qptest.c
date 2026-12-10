/**
 * qptest.c — команди стенда `qp …` (методичка ЛР5 §9.2–9.3), див. qptest.h.
 * Компілюється лише з `make QPTEST=1|2`.
 */
#include <string.h>
#include "ao.h"
#include "plat.h"

#ifdef LR5_QPTEST

volatile QpTest g_qpt;

static QEvt const *s_hog[10];
static uint8_t s_hog_n;

void qpt_spin_us(uint32_t us)
{
  uint32_t t0 = plat_cycles(), need = us * plat_cyc_per_us();
  while (plat_cycles() - t0 < need) { }
}

static void post_cfg(QActive *me, QActive *to, uint8_t key, int32_t a)
{
  Q_UNUSED_PAR(me);
  CfgEvt *c = Q_NEW(CfgEvt, CFG_SIG);
  c->key = key;
  c->a = a;
  c->b = c->c = 0;
  QACTIVE_POST(to, &c->super, me);
}

void qpt_command(QActive *me, const char *arg)
{
  const char *sp = strchr(arg, ' ');
  long v = 0;
  if (sp) for (const char *p = sp + 1; *p >= '0' && *p <= '9'; p++) v = v * 10 + (*p - '0');
  size_t n = sp ? (size_t)(sp - arg) : strlen(arg);
#define IS(s_) (n == sizeof(s_) - 1u && !strncmp(arg, s_, n))
  if (IS("busblock"))      g_qpt.bus_block_ms = (uint16_t)v;
  else if (IS("logblock")) g_qpt.log_block_ms = (uint16_t)v;
  else if (IS("calibto"))  g_qpt.calib_to_ms = (uint16_t)v;
  else if (IS("onestep"))  g_qpt.onestep = (uint8_t)v;
  else if (IS("nomargin")) g_qpt.nomargin = (uint8_t)v;
  else if (IS("imufail"))  g_qpt.imu_fail = (uint8_t)v;
  else if (IS("work"))   { g_qpt.ctrl_work_ms = (uint16_t)v; post_cfg(me, AO_Controller, CFG_QP_WORK, v); }
  else if (IS("starve"))   post_cfg(me, AO_Controller, CFG_QP_STARVE, v);
  else if (IS("mid"))    { g_qpt.mid_us = (uint16_t)v; post_cfg(me, AO_Logger, CFG_QP_MID, v); }
  else if (IS("hog")) {                       /* утримати v блоків пулу 3 (без надсилання) */
    while (s_hog_n) QF_gc(s_hog[--s_hog_n]);
    while (s_hog_n < v && s_hog_n < Q_DIM(s_hog)) s_hog[s_hog_n++] = &Q_NEW(BusReqEvt, BUS_REQ_SIG)->super;
  }
  else { plat_log("ERR qp\r\n"); return; }
#undef IS
  plat_log("QP %s t_us=%lu\r\n", arg, (unsigned long)plat_us());
}

#endif /* LR5_QPTEST */
