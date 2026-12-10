#!/usr/bin/env python3
"""lr5_docx_md.py — збирає docs/lab_5/lr5-docx.md (джерело звіту docx) з lab5-report.md і comparison.md.

Звіт docx = шапка (тема, мета) + розділи 1–16 звіту, де розділ 10 розгорнуто таблицями й примітками
з comparison.md §«Умови», §1–2, а розділ 12 — висновками ЛР4 і реєстром обмежень (comparison.md §3–4).
Посилання markdown → імена файлів у `...`, рисунки → docs/lab_5/img/, заголовки `##` → `#`.

    python3 tools/lr5_docx_md.py > docs/lab_5/lr5-docx.md
"""
import re
import sys

HEAD = """**Тема:** Активні об'єкти й ієрархічні машини станів: перенесення прошивки продукту на QP/C поверх FreeRTOS, вимірювання і порівняння трьох підходів (super loop, FreeRTOS, QP/C).

**Мета роботи:** реалізувати ті самі функціональні вимоги PRD продукту Motion-Mirroring Teleoperator, що в ЛР3 і ЛР4, на фреймворку QP/C 8.1.6 поверх FreeRTOS. Перетворити кожну задачу ЛР4 на активний об'єкт з машиною станів, замінити м'ютекси AO-власниками ресурсів, дотриматися принципів QP/C (§4 методички), намалювати діаграми станів, взаємодії і послідовності, повторити вимірювання ЛР3–ЛР4, виконати сценарії, специфічні для QP/C, звести фінальну таблицю трьох підходів і зробити обґрунтований вибір. Роботу виконано у формі B (симулятор Wokwi) на платі NUCLEO-C031C6 (STM32C031C6, Cortex-M0+, 48 МГц, 32 КБ Flash, 12 КБ RAM). Репозиторій: https://github.com/NightcoreBomb/repo, гілка і тег lab5.

**Виконання лабораторної роботи**

"""


def sections(text, level):
    """{заголовок: тіло} для заголовків рівня `level` (## або ###)."""
    mark = '#' * level + ' '
    out, cur, buf = {}, None, []
    for line in text.splitlines(keepends=True):
        if line.startswith(mark):
            if cur is not None:
                out[cur] = ''.join(buf)
            cur, buf = line[len(mark):].strip(), []
        elif cur is not None:
            buf.append(line)
    if cur is not None:
        out[cur] = ''.join(buf)
    return out


def find(secs, prefix):
    for k, v in secs.items():
        if k.startswith(prefix):
            return k, v
    raise KeyError(prefix)


def clean(body):
    # рисунки: statecharts/x.png → img/x.png з шириною
    body = re.sub(r'!\[([^\]]*)\]\((?:\.\./)?(?:docs/)?statecharts/([\w.-]+\.png)\)',
                  r'![\1](img/\2){width=16.5cm}', body)
    # посилання: [text](path) → `text`, якщо text уже в лапках — як є
    body = re.sub(r'(?<!!)\[(`[^`]+`)\]\([^)]+\)', r'\1', body)
    body = re.sub(r'(?<!!)\[([^\]]+)\]\((?!img/)[^)]+\)', r'`\1`', body)
    # ширини колонок великих таблиць (pandoc бере їх з кількості дефісів роздільника)
    body = body.replace('| # | Метрика (сценарій) | ЛР3 super loop | ЛР4 FreeRTOS | ЛР5 QP/C | Вимога PRD | Кращий |\n'
                        '|---:|---|---:|---:|---:|---|---|',
                        '| # | Метрика (сценарій) | ЛР3 super loop | ЛР4 FreeRTOS | ЛР5 QP/C | Вимога PRD | Кращий |\n'
                        '|--:|------------------------------|--------------:|--------------:|----------------:|----------|-----------|')
    return body


def main():
    rep = open('docs/lab5-report.md', encoding='utf-8').read()
    cmp_ = open('docs/comparison.md', encoding='utf-8').read()
    rs = sections(rep, 2)
    cs = sections(cmp_, 2)
    out = [HEAD]
    for k, v in rs.items():
        num = k.split('.')[0]
        if num == '10':
            _, cond = find(cs, 'Умови')
            _, table = find(cs, '1.')
            _, qual = find(cs, '2.')
            v = ('Усі три прошивки виміряно на одному стенді в один день. Умови вимірювання:\n\n' + cond
                 + table + '## Якісне порівняння\n' + qual)
        elif num == '12':
            _, concl = find(cs, '3.')
            _, reg = find(cs, '4.')
            concl = re.sub(r'^### ', '## ', concl, flags=re.M)
            v = '\n' + concl + '## Реєстр обмежень ЛР3: хто що розв\'язав\n' + reg
        out.append('# ' + k + '\n' + clean(v))
    lines, prev = [], ''
    for line in ''.join(out).splitlines():
        # pandoc вимагає порожній рядок перед списком, що йде одразу за абзацом
        if (line.startswith('- ') and prev.strip() and not prev.startswith(('- ', '  ', '#'))):
            lines.append('')
        lines.append(line)
        prev = line
    sys.stdout.write('\n'.join(lines).rstrip() + '\n')


if __name__ == '__main__':
    main()
