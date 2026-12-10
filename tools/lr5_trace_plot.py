#!/usr/bin/env python3
"""lr5_trace_plot.py — хронологія AO ЛР5 зі службових пінів (`trace pins`, методичка §8.2).

Пін = 1, поки виконується задача AO: MARK ← Controller (7), P_IMU ← Sensor (6), P_PWM ← Logger (5),
P_LONG ← Capture (1). Bus (8), Console (4), Display (3), Telem (2) пінів не мають (їх лише 4):
коли жоден пін не активний, виконується один із них або idle. BTN — вхід кнопки.

    python3 tools/lr5_trace_plot.py docs/captures/lr5_aos.vcd out.png [t0_ms t1_ms]
"""
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lr4_trace_plot as T  # noqa: E402

T.ROWS = [('BTN', 'кнопка PA8 (1 — відпущена)'), ('MARK', 'Controller, пріоритет 7'),
          ('P_IMU', 'Sensor, пріоритет 6'), ('P_PWM', 'Logger, пріоритет 5'),
          ('P_LONG', 'Capture (dump), пріоритет 1')]


def main(a):
    import matplotlib.pyplot as plt
    orig = plt.Axes.set_title

    text = os.environ.get('LR5_TITLE', 'Хронологія AO під час dump (trace pins): кроки Capture (1) — лише між кроками '
                          'Sensor (6) і Logger (5); без імпульсів — Bus (8), Console, Display, Telem, idle')

    def title(self, *_args, **kw):
        return orig(self, text, fontsize=9)
    plt.Axes.set_title = title
    T.main(a)


if __name__ == '__main__':
    main(sys.argv[1:])
