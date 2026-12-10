#!/usr/bin/env python3
"""
lr5_compare.py — дані порівняння трьох підходів: super loop (ЛР3) ↔ FreeRTOS (ЛР4) ↔ QP/C (ЛР5)
і метрики сценаріїв QP/C (методичка ЛР5 §8, §9.2–9.4).

Вхід: docs/metrics/{lab3,lab4,lab5}/*.log (ті самі сценарії tests/sim/lr3_*.yaml),
      docs/metrics/qp/*.log (сценарії tests/sim/lr5_*.yaml і варіанти прошивки).
Вихід (stdout): markdown. Вердикт ЛР5 — відносно ЛР4: зміна ≤ 5 % — «без змін».

  python3 tools/lr5_compare.py [--root docs/metrics] > docs/comparison-data.md
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lr3_metrics as m3  # noqa: E402
import lr4_compare as c4  # noqa: E402

QP_KEYS = ('TASK ', 'OSTICK', 'CTXSW', 'MSP ', 'QUEUE ', 'DEFER ', 'POOL ', 'LOST ', 'FATAL', 'QP ',
           'CALIB', 'EVT ', 'STAT name=', 'JIT name=', 'LAT name=', 'LOAD ', 'I2C ', 'REC ', 'NOTE ', '====')


def three(root):
    rows = []
    d = {k: os.path.join(root, k) for k in ('lab3', 'lab4', 'lab5')}
    if not all(os.path.isdir(p) for p in d.values()):
        return rows
    for f in sorted(os.listdir(d['lab5'])):
        if not f.endswith('.log'):
            continue
        runs = {}
        for k, p in d.items():
            fp = os.path.join(p, f)
            runs[k] = c4.flat(m3.parse(fp)) if os.path.exists(fp) and os.path.getsize(fp) else {}
        for key, (v5, direction, unit) in runs['lab5'].items():
            v3 = runs['lab3'].get(key, (None,))[0]
            v4 = runs['lab4'].get(key, (None,))[0]
            rows.append({'scenario': f[:-4], 'metric': key, 'lab3': v3, 'lab4': v4, 'lab5': v5,
                         'unit': unit, 'verdict': c4.verdict(v4, v5, direction)})
    return rows


def qp_lines(path):
    out = []
    with open(path, encoding='utf-8', errors='replace') as f:
        for raw in f:
            for line in m3.GLUE.split(raw):
                line = line.strip().replace('\x00', '')
                for k in QP_KEYS:
                    i = line.find(k)
                    if i >= 0:
                        out.append(line[i:])
                        break
    return out


def main(argv):
    root = 'docs/metrics'
    if '--root' in argv:
        root = argv[argv.index('--root') + 1]
    print('# Дані порівняння super loop ↔ FreeRTOS ↔ QP/C (згенеровано tools/lr5_compare.py)\n')
    print('> Сценарії `tests/sim/lr3_*.yaml`, Wokwi. ЛР5 — 10.12.2026 (tools/run_lab5.sh); ЛР3 і ЛР4 — логи'
          ' прогону ЛР4 (ті самі сценарії, стенд, частота ядра, тік і UART; інший день — квота Wokwi CI'
          ' вичерпана, див. docs/comparison.md §«Умови»). Вердикт ЛР5 — відносно ЛР4.\n')
    print('| Сценарій | Метрика | ЛР3 | ЛР4 | ЛР5 | Вердикт ЛР5 vs ЛР4 |')
    print('|---|---|---:|---:|---:|---|')
    for r in three(root):
        u = r['unit']
        print(f"| {r['scenario']} | {r['metric']} | {c4.fmt(r['lab3'], u)} | {c4.fmt(r['lab4'], u)} | "
              f"{c4.fmt(r['lab5'], u)} | {r['verdict']} |")
    qd = os.path.join(root, 'qp')
    if os.path.isdir(qd):
        print('\n## Сценарії QP/C (§8, §9.2–9.3)\n')
        for f in sorted(os.listdir(qd)):
            if not f.endswith('.log'):
                continue
            lines = qp_lines(os.path.join(qd, f))
            print(f'### {f}\n')
            t = c4.tasks_table(lines)
            if t:
                print('\n'.join(t) + '\n')
            for l in lines:
                if not l.startswith(('TASK ', 'MSP')):
                    print(f'    {l}')
            print()


if __name__ == '__main__':
    main(sys.argv[1:])
