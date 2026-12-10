# QP/C — зафіксована версія

| Поле | Значення |
|---|---|
| Репозиторій | https://github.com/QuantumLeaps/qpc |
| Тег | **v8.1.6** |
| Коміт | `1a078e8ff` |
| Ліцензія | **GPL-3.0-or-later** (`LICENSE.txt`, `LICENSES/GPL-3.0-or-later.txt`) або комерційна від Quantum Leaps (`LicenseRef-QL-commercial.txt`); проєкт використовує GPLv3 |
| Порт | `ports/freertos` (QP/C поверх FreeRTOS V11.1.0 з `Middlewares/FreeRTOS`, той самий, що в ЛР4) |
| Ядро QP | лише QF (активні об'єкти, події, часові події, публікація/підписка, відкладення) і QEP (ієрархічні МС `QHsm`). QV/QK/QXK і QS (QP Spy) — ні |

Скопійовано лише потрібне для збірки: `include/`, `src/qf/` (з них компілюються `qep_hsm.c`, `qf_act.c`,
`qf_defer.c`, `qf_dyn.c`, `qf_mem.c`, `qf_ps.c`, `qf_qact.c`, `qf_qeq.c`, `qf_time.c` — `firmware/Makefile`,
`VENDOR_SOURCES`), `ports/freertos/` (`qf_port.c`, `qp_port.h`) і тексти ліцензій.

Конфігурація — `firmware/App/qp_config.h`: `QF_MAX_ACTIVE 8`, `QF_MAX_EPOOL 4`, `QF_MAX_TICK_RATE 1`,
розміри лічильників 4/1/2. Контракти (`Q_onError`) увімкнено; у збірці стенда `QPTEST=2` — `Q_UNSAFE`
(лише так вміщується код м'ютексів FreeRTOS, `docs/lab5-report.md` П-33).

Код QP/C **не змінено**. Попередження `-Wunused-parameter` у `qf_port.c` (параметр `sender` без QS)
лишено як є: вендорський код збирається з власними прапорцями (`VENDOR_WARN`).
