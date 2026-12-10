#!/usr/bin/env python3
"""
lr5_gen_scenarios.py — сценарії wokwi-cli, специфічні для ЛР5 (tests/sim/lr5_*.yaml).

Базова лінія (S1–S3 і сценарії пошуку меж) — ТІ САМІ файли tests/sim/lr3_*.yaml
(tools/lr3_gen_scenarios.py, SEED=3): усі три прошивки проганяються ними без змін
(методичка ЛР5 §9.1). Тут — лише сценарії §8 і §9.2–9.3:

  збірка build (lab5):
    lr5_s3_qp       S3 + TASKS (завантаження за AO, стеки) + QSTAT (черги, пули)   §8.2–8.4
    (lr4_vcd_trace  хронологія AO на аналізаторі — пріоритет на PB0..PB2)          §8.2, діаграма S3)
  збірка build-qptest (lab5-qptest, команди `qp …`):
    lr5_inversion   Logger пише + займає CPU кожен тік; очікування Sensor на Bus   §9.2 / §9.3.1
    lr5_starve      Controller (7) 1 с безперервно надсилає собі подію             §9.2
    lr5_busblock    Bus блокується в обробнику 5 мс (vTaskDelay)                   §9.3.2
    lr5_logblock    Logger чекає SD циклом vTaskDelay(1) 20 мс після блоку         §9.3.2
    lr5_onestep     calib одним RTC-кроком + таймаут 300 мс                        §9.3.3
    lr5_work        30 мс роботи в обробнику Controller; реакція на кнопку        §9.3.3
    lr5_flood       50 рядків без пауз: із запасом (втрати) і без (Q_onError)      §9.3.4
    lr5_hog         пул 3 зменшено до 1 вільного блоку → Q_onError qf_dyn         §9.3.5
    lr5_calibto     таймаут calib < операції; запізнілий BUS_DONE в idle           §9.3.6
    lr5_imufail     відмова сенсора на 1 с у S2-подібному режимі                   §9.3.7
    (§9.3.8 «збій шини» — lr3_fault.yaml на lab5: fault i2c 1/0)
  збірка build-mutex (lab5-mutex, I²C під м'ютексом FreeRTOS):
    lr5_inversion   той самий сценарій — порівняння з AO-власником                §9.3.1
    (lr3_s3_worst   S3 на м'ютексі)
  збірка build-stk (lab5-stk): lr5_stack — стек Telem менший за виміряний          §9.2
  збірка build-tick200: lr3_s3_worst.yaml                                          §9.2

Запуск — tools/run_lab5.sh; розбір — tools/lr5_compare.py.
"""
import math
import os
import random
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lr3_gen_scenarios as g3  # noqa: E402

SEED = 5


class Sc(g3.Sc):
    def write(self):
        self.delay(300)
        with open(os.path.join(g3.OUT, f'lr5_{self.name}.yaml'), 'w', encoding='utf-8') as f:
            f.write(f'# {self.title}\n# Згенеровано tools/lr5_gen_scenarios.py (SEED={SEED}) — не редагувати вручну.\n')
            f.write(f"name: 'LR5 {self.name}'\nversion: 1\nauthor: '{g3.AUTHOR}'\n\nsteps:\n")
            f.write('\n'.join(self.steps) + '\n')
        return self

    def tasks(self):
        self.cmd('tasks')
        self.wait('TASKS END')

    def qstat(self):
        self.cmd('qstat')
        self.wait('LOST lines=')

    def qp(self, what):
        self.cmd(f'qp {what}')
        self.wait(f'QP {what}')

    def report(self, tag):
        self.stats(tag)
        self.tasks()
        self.qstat()


def build():
    rnd = random.Random(SEED)
    out = []

    s = Sc('s3_qp', 'S3 + TASKS (завантаження за AO, стеки) + QSTAT (черги, пули, LOST)')
    s.boot(); s.cmd('telem 20'); s.record(6)
    s.cmd('oled 0'); s.cmd('stats reset')
    for i in range(16):                                     # як S3: dump, кнопка, команди, рух
        s.tilt(25 * math.sin(i / 2))
        if i % 4 == 0:
            s.cmd('dump')
        s.delay(rnd.randint(40, 400))
        s.press()
        s.delay(rnd.randint(300, 600))
        s.send('status\\nstatus\\nstatus\\n')
    s.delay(1500)
    s.report('S3QP')
    out.append(s.write())

    s = Sc('inversion', 'Інверсія (§9.2/§9.3.1): Logger пише й займає CPU 0.8 мс кожен тік; очікування Sensor на шину')
    s.boot(); s.cmd('oled 0'); s.cmd('mode rec'); s.wait('MODE REC')
    s.cmd('stats reset'); s.delay(3000); s.stats('INV_base')
    s.qp('mid 800'); s.cmd('stats reset')
    for i in range(4):
        s.tilt(20 * math.sin(i)); s.delay(1000)
    s.report('INV_mid800')
    s.qp('mid 0')
    out.append(s.write())

    s = Sc('starve', 'Голодування (§9.2): Controller (пріоритет 7) 1 с безперервно надсилає собі подію')
    s.boot(); s.cmd('stats reset'); s.delay(1000)
    s.qp('starve 1000'); s.delay(1500)
    s.report('STARVE')
    out.append(s.write())

    s = Sc('busblock', 'Блокування в обробнику (§9.3.2): Bus чекає vTaskDelay 5 мс після кожного обміну')
    s.boot(); s.cmd('stats reset'); s.delay(3000); s.stats('BB_0'); s.qstat()
    s.qp('busblock 5'); s.cmd('stats reset'); s.delay(3000)
    s.report('BB_5')
    s.qp('busblock 0')
    out.append(s.write())

    s = Sc('logblock', 'Блокування в обробнику (§9.3.2): Logger після кожного блоку SD «чекає» vTaskDelay(1)×20')
    s.boot(); s.cmd('mode rec'); s.wait('MODE REC')
    s.cmd('stats reset'); s.delay(3000); s.stats('LB_0'); s.qstat()
    s.qp('logblock 20'); s.cmd('stats reset')
    for i in range(3):
        s.tilt(20 * math.sin(i)); s.delay(1000)
    s.report('LB_20')
    s.qp('logblock 0')
    out.append(s.write())

    s = Sc('onestep', 'Довгий RTC-крок (§9.3.3): calib одним кроком ~1 с і таймаут 300 мс')
    s.boot(); s.qp('calibto 300'); s.qp('onestep 1')
    s.cmd('calib'); s.wait('CALIB timeout'); s.delay(500)
    s.qp('onestep 0'); s.qp('calibto 0')
    s.cmd('calib'); s.wait('OK calib')
    s.stats('ONESTEP')
    out.append(s.write())

    s = Sc('work', 'Довгий RTC-крок (§9.3.3): 30 мс роботи в обробнику Controller кожні 100 мс; реакція на кнопку')
    s.boot(); s.cmd('stats reset')
    for _ in range(6):
        s.delay(rnd.randint(300, 500)); s.press()
    s.stats('WORK_0')
    s.qp('work 30'); s.cmd('stats reset')
    for _ in range(6):
        s.delay(rnd.randint(300, 500)); s.press()
    s.report('WORK_30')
    s.qp('work 0')
    out.append(s.write())

    s = Sc('flood', 'Переповнення черги (§9.3.4): 50 рядків без пауз — із запасом, потім без запасу')
    s.boot(); s.cmd('telem 0'); s.cmd('stats reset')
    s.send('status\\n' * 50); s.delay(2000)
    s.stats('FLOOD_margin'); s.qstat()
    s.qp('nomargin 1')
    s.send('status\\n' * 50)
    s.wait('FATAL'); s.wait('READY')
    out.append(s.write())

    s = Sc('hog', 'Вичерпання пулу (§9.3.5): утримати 9 з 10 блоків пулу 3 → Q_NEW без запасу')
    s.boot(); s.delay(500); s.qstat()
    s.cmd('qp hog 9')                        # Q_NEW у Console або іншому AO падає раніше за відлуння
    s.wait('FATAL'); s.wait('READY')
    out.append(s.write())

    s = Sc('calibto', 'Неочікувана подія (§9.3.6): таймаут calib 100 мс; запізнілий BUS_DONE в idle')
    s.boot(); s.qp('calibto 100')
    s.cmd('calib'); s.wait('CALIB timeout'); s.wait('late_bus_done'); s.delay(500)
    s.cmd('calib'); s.wait('CALIB timeout'); s.delay(500)
    s.qp('calibto 0'); s.cmd('calib'); s.wait('OK calib')
    s.stats('CALIBTO')
    out.append(s.write())

    s = Sc('imufail', 'Відмова сенсора (§9.3.7): S2-подібний режим, IMU «від’єднано» на 1 с')
    s.boot(); s.cmd('mode rec'); s.wait('MODE REC'); s.cmd('stats reset')
    s.tilt(10); s.delay(1500)
    s.qp('imufail 1'); s.wait('name=imu_err'); s.delay(1000)
    s.qp('imufail 0'); s.wait('name=imu_ok'); s.delay(1500)
    s.report('IMUFAIL')
    out.append(s.write())

    s = Sc('stack', 'Переповнення стека (§9.2): стек Telem 256 Б < виміряних 344 Б')
    s.wait('READY'); s.wait('FATAL stack overflow')   # хук не перезапускає: далі — зависання
    out.append(s.write())
    return out


if __name__ == '__main__':
    for sc in build():
        print(f'tests/sim/lr5_{sc.name}.yaml  {len(sc.steps)} кроків')
