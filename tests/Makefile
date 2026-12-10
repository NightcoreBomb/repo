# Хостові тести (gcc, без плати). Запуск: make -C tests  /  з кореня: make test
FW      = ../firmware
CC     ?= gcc
BUILD   = build
UNITY   = vendor/unity
CFLAGS  = -std=gnu11 -O0 -g -Wall -Wextra -Werror -Wshadow -Wundef \
          -I$(FW)/Interfaces -I$(FW)/Devices -I$(FW)/App -Ilr4_app -I. -Idoubles -I$(UNITY) \
          -DUNITY_INCLUDE_DOUBLE -DUNITY_OUTPUT_COLOR -DAPP_COOP
# Покриття вимірюється лише для коду, що тестується (Devices/, App/)
COVFLAGS = --coverage -fprofile-update=atomic

DEV  = $(FW)/Devices
APP  = $(FW)/App
DBL  = doubles

# test_<name>: перелік файлів під тестом + потрібні дублери
SRC_mpu6050  = $(DEV)/mpu6050.c $(DBL)/mock_i2c.c $(DBL)/fake_mpu6050.c $(DBL)/stub_i2c.c
SRC_ssd1306  = $(DEV)/ssd1306.c $(DEV)/font5x7.c $(DBL)/mock_i2c.c $(DBL)/stub_i2c.c
SRC_sdcard   = $(DEV)/sdcard.c $(DBL)/spi_log.c $(DBL)/fake_sd.c
SRC_w25qxx   = $(DEV)/w25qxx.c $(DBL)/spi_log.c $(DBL)/fake_w25q.c
SRC_conv     = $(DEV)/servo.c $(DEV)/pot.c
SRC_button   = $(DEV)/button.c
SRC_app      = lr4_app/app.c lr4_app/selftest.c $(APP)/motion.c $(APP)/perf.c $(APP)/traj.c \
               $(FW)/Platform/fmt.c \
               $(DEV)/mpu6050.c $(DEV)/ssd1306.c $(DEV)/font5x7.c $(DEV)/sdcard.c \
               $(DEV)/servo.c $(DEV)/pot.c $(DEV)/button.c \
               $(DBL)/fake_mpu6050.c $(DBL)/spi_log.c $(DBL)/fake_sd.c $(DBL)/fake_plat.c $(DBL)/fake_os.c

SRC_motion   = $(APP)/motion.c $(DEV)/mpu6050.c
SRC_traj     = $(APP)/traj.c
SRC_perf     = $(APP)/perf.c
SRC_fmt      = $(FW)/Platform/fmt.c

TESTS = mpu6050 ssd1306 sdcard w25qxx conv button motion traj perf fmt app
BINS  = $(addprefix $(BUILD)/test_,$(TESTS))

all: run

$(BUILD):
	mkdir -p $@

.SECONDEXPANSION:
$(BUILD)/test_%: test_%.c $$(SRC_$$*) $(UNITY)/unity.c $(wildcard $(FW)/*/*.h doubles/*.h) | $(BUILD)
	@rm -f $(BUILD)/test_$*-*.gcda
	$(CC) $(CFLAGS) $(COVFLAGS) -o $@ $< $(SRC_$*) $(UNITY)/unity.c -lm

# vectors з реальних записів I²C (ЛР1–ЛР2) — перегенеровуються, якщо змінились ці .vcd.
# ЛР5: лише lr1_/lr2_*: записи хронології задач/AO (lr4_*, lr5_*) не містять обміну з MPU-6050,
# а новий lr5_*.vcd ламав генератор (і `> $@` лишав порожній файл)
CAPTURES := $(wildcard ../docs/captures/lr1_*.vcd ../docs/captures/lr2_*.vcd)
vectors/capture_vectors.h: $(CAPTURES) ../tools/vcd2vectors.py ../tools/vcdtool.py
	python3 ../tools/vcd2vectors.py $(CAPTURES) > $@.tmp && mv $@.tmp $@

$(BUILD)/test_mpu6050: vectors/capture_vectors.h

run: $(BINS)
	@fail=0; for t in $(BINS); do echo "== $$t"; ./$$t || fail=1; done; \
	if [ $$fail -ne 0 ]; then echo "TESTS FAILED"; exit 1; fi; echo "ALL TESTS PASSED"

# Звіт покриття: build/coverage/index.html + підсумок у консолі.
# Пороги (обґрунтування — docs/lab2-report.md §6): рядки ≥ 90 %, гілки ≥ 70 %.
COV_MIN    ?= 90
COV_BR_MIN ?= 70
coverage: clean run
	lcov --quiet --capture --directory $(BUILD) --output-file $(BUILD)/all.info \
	     --rc branch_coverage=1 --ignore-errors inconsistent,unused 2>/dev/null || \
	lcov --quiet --capture --directory $(BUILD) --output-file $(BUILD)/all.info --rc lcov_branch_coverage=1
	lcov --quiet --extract $(BUILD)/all.info '*/firmware/Devices/*' '*/firmware/App/*' \
	     --output-file $(BUILD)/cov.info --rc branch_coverage=1 --ignore-errors unused 2>/dev/null || \
	lcov --quiet --extract $(BUILD)/all.info '*/firmware/Devices/*' '*/firmware/App/*' \
	     --output-file $(BUILD)/cov.info --rc lcov_branch_coverage=1
	lcov --list $(BUILD)/cov.info --rc branch_coverage=1 2>/dev/null || lcov --list $(BUILD)/cov.info
	genhtml --quiet $(BUILD)/cov.info --output-directory $(BUILD)/coverage >/dev/null 2>&1 || true
	@python3 ../tools/cov_gate.py $(BUILD)/cov.info $(COV_MIN) $(COV_BR_MIN)

clean:
	rm -rf $(BUILD)

.PHONY: all run coverage clean
