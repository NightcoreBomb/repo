#!/usr/bin/env python3
"""
lr5_statecharts.py — діаграми ЛР5 (методичка §12): діаграма станів кожного AO, діаграма взаємодії
AO і діаграма послідовності фрагмента S3. Джерела — Graphviz DOT у docs/statecharts/*.dot,
зображення — *.png (`dot -Tpng`). Діаграми відповідають коду прошивки збірки `make` (без стенда
QPTEST); перевірка — `grep -n "Q_TRAN(" firmware/App/*.c`.

    python3 tools/lr5_statecharts.py          # усі .dot + .png
"""
import os
import subprocess

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'docs', 'statecharts')

HEAD = '''digraph {name} {{
  graph [fontname="DejaVu Sans" fontsize=11 rankdir={rankdir} compound=true nodesep=0.45 ranksep=0.5
         label=<<b>{title}</b><br/><font point-size="9">{sub}</font>> labelloc=t];
  node  [fontname="DejaVu Sans" fontsize=10 shape=box style="rounded,filled" fillcolor="#f5f7fb" color="#44546a"];
  edge  [fontname="DejaVu Sans" fontsize=9 color="#44546a"];
  init  [shape=point width=0.12 fillcolor=black label=""];
'''


def st(name, body=''):
    """Стан: назва + рядки entry/exit/внутрішні переходи (HTML-підпис)."""
    rows = ''.join(f'<br align="left"/><font point-size="8">{r}</font>' for r in body.split('\n') if r) if body else ''
    return f'  {name} [label=<<b>{name}</b>{rows}<br align="left"/>>];\n'


def cluster(name, label, inner, body=''):
    rows = ''.join(f'<br/><font point-size="8">{r}</font>' for r in body.split('\n') if r) if body else ''
    return (f'  subgraph cluster_{name} {{ label=<<b>{label}</b>{rows}>; style="rounded"; color="#8a99b0";'
            f' fontsize=10; labeljust=l;\n{inner}  }}\n')


def ed(a, b, label, **kw):
    extra = ''.join(f' {k}={v}' for k, v in kw.items())
    return f'  {a} -> {b} [label=<{label}>{extra}];\n'


CH = {}

CH['bus'] = ('Bus (пріоритет 8) — власник I²C', 'TB', 'ignored: — (усі сигнали Bus обробляє суперстан bus)',
    cluster('bus', 'bus', st('serving', 'entry / fails = 0\nBUS_REQ [ok або fails &lt; 3] / обмін; BUS_DONE(st) клієнту')
            + st('fault', 'entry / arm recover 100 мс (період); EVT bus_fault\nexit / disarm; EVT bus_ok\nBUS_REQ / BUS_DONE(EBUSY) одразу (bus_fail_fast++)\nBUS_RECOVER [проба IMU невдала] / —'),
            'CFG [key = FAULT] / plat_i2c_fault(a)')
    + ed('init', 'serving', '')
    + ed('serving', 'fault', 'BUS_REQ [3-й збій поспіль] / BUS_DONE(помилка)')
    + ed('fault', 'serving', 'BUS_RECOVER [проба IMU ok]'))

CH['controller'] = ('Controller (7) — режим продукту, ієрархічна МС', 'LR',
    'MODE (прямі події Sensor, Logger, Console, П-44) надсилає enter_mode() в entry live/recording/playing; ігнорує: MODE_REQ(той самий режим)',
    cluster('active', 'active', st('live', 'entry / MODE(LIVE) → Sensor, Logger, Console (крім старту); EVT live')
            + cluster('storage', 'storage', st('recording', 'entry / MODE(REC) → 3 AO; EVT rec_start')
                      + st('playing', 'entry / MODE(PLAY) → 3 AO; EVT play_start'),
                      'entry / Q_ASSERT(sd_ok)'),
            'MODE_REQ(LIVE) → live')
    + ed('init', 'live', '')
    + ed('live', 'recording', 'BUTTON [sd_ok] / btn_begin; LAT<br/>MODE_REQ(rec|next) [sd_ok]')
    + ed('live', 'playing', 'MODE_REQ(play) [sd_ok]', constraint='false')
    + ed('recording', 'playing', 'BUTTON / LAT<br/>MODE_REQ(next)')
    + ed('playing', 'live', 'BUTTON / LAT<br/>MODE_REQ(next)', constraint='false')
    + ed('recording', 'live', 'MODE_REQ(LIVE) (з storage)', ltail='cluster_storage', style='dashed', constraint='false')
    + '  note [shape=note fillcolor="#fff8e1" fontsize=8 label="[!sd_ok]: ERR SD not ready, mode stays X\\n(внутрішній перехід у live)"];\n'
    + '  live -> note [style=dotted arrowhead=none];\n')

CH['sensor'] = ('Sensor (6) — IMU, фільтр, серво, АЦП', 'TB',
    'ігнорує: BUS_DONE у noimu (немає), SENSOR_TICK під час pending (запит не дублюється)',
    cluster('common', 'common', st('noimu', 'SENSOR_TICK / джитер, АЦП, CPU-вікно')
            + cluster('imu', 'imu', st('tracking', 'BUS_DONE [ok] / фільтр, серво, REC_SAMPLE → Logger')
                      + st('degraded', 'entry / EVT imu_err\nexit / EVT imu_ok\nBUS_DONE [помилка] / imu_errors++'),
                      'SENSOR_TICK / tick_begin; BUS_REQ → Bus (якщо не pending)'),
            'MODE / mode; PLAY_POS [PLAY] / серво\nQUERY / SNAPSHOT → запитувач\nCFG rate|angle; BIAS / зсуви гіроскопа')
    + ed('init', 'tracking', '[imu_ok]') + ed('init', 'noimu', '[!imu_ok]')
    + ed('tracking', 'degraded', 'BUS_DONE [st ≠ OK]')
    + ed('degraded', 'tracking', 'BUS_DONE [st = OK] / обробити відлік'))

CH['logger'] = ('Logger (5) — власник microSD', 'TB',
    'ігнорує: REC_SAMPLE поза recording, PLAY_TICK поза playing (запізнілі)',
    st('nosd', 'DUMP_REQ / DUMP_DATA(помилка)')
    + cluster('ready', 'ready', st('idle', 'entry / —')
              + st('recording', 'entry / новий журнал\nexit / rec_flush, DIR_INFO → Console; REC stop\nREC_SAMPLE / rec_add (блок 512 Б → SD)')
              + st('playing', 'entry / play_load; arm PLAY_TICK 20 мс\nexit / disarm\nPLAY_TICK / PLAY_POS → Sensor; кінець → PLAY done'),
              'DUMP_REQ / читання блоку → DUMP_DATA')
    + ed('init', 'idle', '[sd_ok]') + ed('init', 'nosd', '[!sd_ok]')
    + ed('idle', 'recording', 'MODE(REC)') + ed('idle', 'playing', 'MODE(PLAY)')
    + ed('recording', 'playing', 'MODE(PLAY)') + ed('playing', 'idle', 'MODE(LIVE)')
    + ed('recording', 'idle', 'MODE(LIVE)'))

CH['console'] = ('Console (4) — власник UART TX, CLI', 'TB',
    'один стан: кожна подія — один RTC-крок; ігнорує: невідомі сигнали',
    st('serving', 'READY / друк READY (перша подія після старту, П-37)\nLINE / розбір команди; L_CMD; OK …\nLINE(status) [st_wait = 0] / QUERY → Sensor; st_wait++ (П-46)\nLOG / рядок іншого AO → UART\nSNAPSHOT / рядок STATUS × st_wait; st_wait = 0\nDIR_INFO / блоків у журналі\nMODE / режим для status і stats')
    + ed('init', 'serving', ''))

CH['telem'] = ('Telem (2) — телеметрія FR-11', 'TB',
    'ігнорує: TELEM_TICK і SNAPSHOT в off (запізнілі)',
    cluster('top', 'top', st('on', 'entry / arm TELEM_TICK (одноразова, ao_arm_next, П-35)\nexit / disarm\nTELEM_TICK / перевзвести; QUERY → Sensor\nSNAPSHOT / рядок t,pitch,roll,… → Console')
            + st('off', ''), 'CFG(telem)')
    + ed('init', 'on', '') + ed('on', 'on', 'CFG [ms &gt; 0] / новий період') + ed('on', 'off', 'CFG [ms = 0]')
    + ed('off', 'on', 'CFG [ms &gt; 0]'))

CH['display'] = ('Display (3) — OLED FR-10', 'TB',
    'ігнорує: SNAPSHOT/BUS_DONE в idle (запізнілі); у absent — усе',
    st('absent', '(OLED не знайдено)')
    + cluster('active', 'active', st('idle', 'OLED_TICK / перевзвести; QUERY → Sensor')
              + st('drawing', 'entry / t0; left = кроків кадру\nexit / T_OLED\nSNAPSHOT / перший обмін (рядок без змін — пропустити, П-43)\nBUS_DONE [left &gt; 1] / наступні 8 Б (П-39); [помилка] / valid = 0\nOLED_TICK / перевзвести (кадр ще малюється)'),
              'CFG(oled N) / режим, arm')
    + ed('init', 'idle', '[oled_ok]') + ed('init', 'absent', '[!oled_ok]')
    + ed('idle', 'drawing', 'OLED_TICK') + ed('drawing', 'idle', 'BUS_DONE [left = 0]'))

CH['capture'] = ('Capture (1) — довгі операції dump, calib; load N', 'TB',
    'ігнорує: DUMP_DATA/BUS_DONE в idle (запізнілі)',
    cluster('top', 'capture', st('idle', 'entry / recall (відкладений запит)\nCAPTURE_REQ(calib) [!imu_ok] / CALIB n=0')
            + cluster('busy', 'busy', st('dumping', 'entry / DUMP_REQ(каталог) → Logger\nDUMP_DATA / рядок D … → Console; наступні 32 Б\nCAPTURE_TICK / повтор рядка')
                      + st('calibrating', 'entry / arm CAPTURE_TICK 5 мс\nCAPTURE_TICK / BUS_REQ → Bus\nBUS_DONE [i &lt; 200] / сума; arm 5 мс'),
                      'exit / disarm tick\nCAPTURE_REQ / defer (deferQ 4+1)'),
            'CFG(load) / arm LOAD_TICK\nLOAD_TICK / N мкс роботи; arm 1 тік')
    + ed('init', 'idle', '')
    + ed('idle', 'dumping', 'CAPTURE_REQ(dump)') + ed('idle', 'calibrating', 'CAPTURE_REQ(calib) [imu_ok]')
    + ed('dumping', 'idle', 'DUMP_DATA [кінець | помилка] / DUMP end')
    + ed('calibrating', 'idle', 'BUS_DONE [i = 200] / BIAS → Sensor; OK calib'))

INTERACTION = '''digraph interaction {
  graph [fontname="DejaVu Sans" fontsize=11 rankdir=LR nodesep=0.35 ranksep=0.9
         label=<<b>Взаємодія AO ЛР5</b><br/><font point-size="9">лише прямі події (QACTIVE_POST, MODE — три прямі події, П-44), ресурси та їхні власники</font>> labelloc=t];
  node [fontname="DejaVu Sans" fontsize=10 shape=box style="rounded,filled" fillcolor="#eef3fb" color="#44546a"];
  edge [fontname="DejaVu Sans" fontsize=8 color="#44546a"];
  isr  [label="USART2 ISR\\ntick hook\\nEXTI" shape=box style="filled" fillcolor="#fde9e7"];
  subgraph cluster_res { label="ресурси"; style=dashed; color="#99aaaa";
    i2c [label="I²C: MPU-6050 + SSD1306" shape=cylinder fillcolor="#ffffff"];
    sd  [label="SPI: microSD" shape=cylinder fillcolor="#ffffff"];
    uart [label="UART TX" shape=cylinder fillcolor="#ffffff"];
    hw [label="TIM3 PWM серво, ADC" shape=cylinder fillcolor="#ffffff"]; }
  Bus [label="Bus (8)" fillcolor="#dce8fa"]; Controller [label="Controller (7)"]; Sensor [label="Sensor (6)"];
  Logger [label="Logger (5)"]; Console [label="Console (4)"]; Telem [label="Telem (2)"];
  Display [label="Display (3)"]; Capture [label="Capture (1)"];
  isr -> Console [label="LINE (FROM_ISR, запас 1)"]; isr -> Controller [label="BUTTON"];
  isr -> Sensor [label="SENSOR_TICK (QTimeEvt)" style=dotted];
  Console -> Controller [label="MODE_REQ"]; Console -> Capture [label="CAPTURE_REQ"];
  Console -> Sensor [label="QUERY, CFG rate/angle"]; Console -> Telem [label="CFG"]; Console -> Display [label="CFG"];
  Console -> Bus [label="CFG fault"];
  Controller -> Sensor [label="MODE" color="#c0504d"]; Controller -> Logger [label="MODE" color="#c0504d"];
  Controller -> Console [label="MODE" color="#c0504d"];
  Sensor -> Bus [label="BUS_REQ(IMU)"]; Bus -> Sensor [label="BUS_DONE"]; Display -> Bus [label="BUS_REQ(OLED 8 Б)"];
  Bus -> Display [label="BUS_DONE"]; Capture -> Bus [label="BUS_REQ (calib)"]; Bus -> Capture [label="BUS_DONE"];
  Sensor -> Logger [label="REC_SAMPLE (POST_X)"]; Logger -> Sensor [label="PLAY_POS"];
  Telem -> Sensor [label="QUERY"]; Display -> Sensor [label="QUERY"]; Sensor -> Telem [label="SNAPSHOT"];
  Sensor -> Display [label="SNAPSHOT"]; Sensor -> Console [label="SNAPSHOT"];
  Capture -> Logger [label="DUMP_REQ"]; Logger -> Capture [label="DUMP_DATA"]; Capture -> Sensor [label="BIAS"];
  Logger -> Console [label="DIR_INFO"];
  {Controller Sensor Logger Telem Display Capture Bus} -> Console [label="LOG (ao_log, POST_X)" style=dashed color="#7f7f7f"];
  Bus -> i2c [dir=both style=bold color="#1f4e79"]; Logger -> sd [dir=both style=bold color="#1f4e79"];
  Console -> uart [style=bold color="#1f4e79"]; Sensor -> hw [style=bold color="#1f4e79"];
}
'''

SEQUENCE = '''digraph seq {
  graph [fontname="DejaVu Sans" fontsize=11 rankdir=TB nodesep=0.05 ranksep=0.18 splines=false
         label=<<b>S3: один період IMU під час dump — діаграма послідовності</b><br/><font point-size="9">порядок підтверджено записом аналізатора docs/captures/lr5_aos.vcd (рис. «s3_sequence_vcd»): крок Capture (1) — лише коли Sensor (6), Logger (5) і Bus (8) вільні</font>> labelloc=t];
  node [fontname="DejaVu Sans" fontsize=9 shape=plaintext];
  edge [fontname="DejaVu Sans" fontsize=8];
  t [label=<<table border="0" cellborder="1" cellspacing="0" cellpadding="4">
   <tr><td bgcolor="#dce8fa"><b>tick ISR</b></td><td bgcolor="#dce8fa"><b>Bus (8)</b></td><td bgcolor="#dce8fa"><b>Sensor (6)</b></td><td bgcolor="#dce8fa"><b>Logger (5)</b></td><td bgcolor="#dce8fa"><b>Console (4)</b></td><td bgcolor="#dce8fa"><b>Capture (1)</b></td></tr>
   <tr><td></td><td></td><td></td><td></td><td></td><td bgcolor="#efe6f7">DUMP_DATA: формує рядок D … (RTC-крок)</td></tr>
   <tr><td>QTimeEvt_tick → SENSOR_TICK</td><td></td><td bgcolor="#e2f0d9">▶ SENSOR_TICK (раніше за крок Capture)</td><td></td><td></td><td>⏸ готовий, чекає</td></tr>
   <tr><td></td><td></td><td bgcolor="#e2f0d9">tick_begin; BUS_REQ(IMU) →</td><td></td><td></td><td></td></tr>
   <tr><td></td><td bgcolor="#dce8fa">▶ BUS_REQ: читання 14 Б (прийом — у крит. секції, П-36)</td><td>чекає BUS_DONE</td><td></td><td></td><td></td></tr>
   <tr><td></td><td bgcolor="#dce8fa">BUS_DONE → Sensor</td><td></td><td></td><td></td><td></td></tr>
   <tr><td></td><td></td><td bgcolor="#e2f0d9">▶ фільтр, серво; REC_SAMPLE → Logger</td><td></td><td></td><td></td></tr>
   <tr><td></td><td></td><td></td><td bgcolor="#fbe5d6">▶ rec_add; блок готовий → SD 10 мс</td><td></td><td></td></tr>
   <tr><td></td><td></td><td></td><td></td><td bgcolor="#fff2cc">LOG рядки (коли вільно)</td><td></td></tr>
   <tr><td></td><td></td><td></td><td></td><td></td><td bgcolor="#efe6f7">▶ крок dump (≈ 1.3 мс); DUMP_REQ → Logger</td></tr>
  </table>>];
}
'''


def main():
    os.makedirs(OUT, exist_ok=True)
    files = []
    for name, (title, rankdir, sub, body) in CH.items():
        files.append((name, HEAD.format(name=name, rankdir=rankdir, title=title, sub=sub) + body + '}\n'))
    files += [('interaction', INTERACTION), ('s3_sequence', SEQUENCE)]
    for name, src in files:
        p = os.path.join(OUT, f'{name}.dot')
        open(p, 'w', encoding='utf-8').write(src)
        subprocess.run(['dot', '-Tpng', '-Gdpi=130', p, '-o', p[:-4] + '.png'], check=True)
        print(p[:-4] + '.png')


if __name__ == '__main__':
    main()
