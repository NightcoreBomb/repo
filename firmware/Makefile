# Прошивка ЛР5 (QP/C 8.1.6 поверх FreeRTOS V11.1.0) — NUCLEO-C031C6 (Wokwi).
# Прошивки ЛР3 (super loop) і ЛР4 (FreeRTOS) — git-теги lab3 і lab4 (tools/fw_snapshot.sh).
#
#  Варіанти для сценаріїв ЛР5 §9.2–9.3 (окремий каталог збірки):
#    make TICK_HZ=200    BUILD_DIR=build-tick200   — вплив частоти тіку (§9.2)
#    make STACK_CHECK=0  BUILD_DIR=build-nocheck   — переповнення стека без контролю (§9.2)
#    make QPTEST=1       BUILD_DIR=build-qptest    — стенд сценаріїв QP/C (§9.2–9.3, команди `qp …`)
#    make QPTEST=2       BUILD_DIR=build-mutex     — стенд + I²C під м'ютексом без Bus (§9.3.1)
#    make STKTEST=1      BUILD_DIR=build-stk       — стек Telem менший за виміряний (§9.2)
#
#  Шари (див. docs/architecture.md):
#    Core/        код у стилі CubeMX (init периферії, IRQ, main)
#    Drivers/     CMSIS + HAL від ST — НЕ редагуються, власні прапорці попереджень
#    Interfaces/  контракти: bus_i2c.h, bus_spi.h, plat.h, status.h
#    Platform/    адаптація до плати: board.h + реалізації шин над HAL
#    Devices/     драйвери пристроїв, залежать лише від Interfaces/
#    App/         прикладна логіка, не знає про HAL

TARGET    = firmware
BUILD_DIR ?= build
TICK_HZ     ?= 1000
STACK_CHECK ?= 2
QPTEST      ?= 0
STKTEST     ?= 0
DEBUG    ?= 1
# -Os: з -Og прошивка ЛР2 не вміщується у 32 КБ Flash C031C6 (журнал проблем, П-3)
OPT      ?= -Os

# ---------- вендорський код ----------
HAL = Drivers/STM32C0xx_HAL_Driver/Src
# Лише модулі, увімкнені в stm32c0xx_hal_conf.h (обґрунтування — там само).
# ЛР3: I2C/SPI/ADC/TIM/UART — регістри напряму (журнал ЛР3, П-13)
VENDOR_SOURCES = \
  $(HAL)/stm32c0xx_hal.c \
  $(HAL)/stm32c0xx_hal_cortex.c \
  $(HAL)/stm32c0xx_hal_rcc.c \
  $(HAL)/stm32c0xx_hal_gpio.c \
  Core/Src/system_stm32c0xx.c \
  Core/Src/syscalls.c \
  Core/Src/sysmem.c

# ---------- FreeRTOS-Kernel V11.1.0 (Middlewares/FreeRTOS/VERSION.md) ----------
RTOS = Middlewares/FreeRTOS/Source
RTOS_SOURCES = $(RTOS)/tasks.c $(RTOS)/queue.c $(RTOS)/list.c \
               $(RTOS)/portable/GCC/ARM_CM0/port.c $(RTOS)/portable/GCC/ARM_CM0/portasm.c
# ЛР5: heap_4 прибрано — задачі й черги AO статичні (configSUPPORT_DYNAMIC_ALLOCATION 0)
VENDOR_SOURCES += $(RTOS_SOURCES)

# ---------- QP/C 8.1.6 (Middlewares/qpc/VERSION.md), порт до FreeRTOS ----------
# qf_actq.c не потрібен: черги AO в цьому порті — черги FreeRTOS; QV/QK/QXK — не використовуються;
# qep_msm.c і qf_qmact.c — лише для QMsm (генерований QM код), тут — QHsm
QPC = Middlewares/qpc
QP_SOURCES = $(addprefix $(QPC)/src/qf/,qep_hsm.c qf_act.c qf_defer.c qf_dyn.c qf_mem.c qf_ps.c \
             qf_qact.c qf_qeq.c qf_time.c) $(QPC)/ports/freertos/qf_port.c
VENDOR_SOURCES += $(QP_SOURCES)

# ---------- власний код ----------
CORE_SOURCES     = Core/Src/main.c Core/Src/stm32c0xx_it.c Core/Src/stm32c0xx_hal_msp.c Core/Src/os_simfix.c
PLATFORM_SOURCES = $(wildcard Platform/*.c)
# w25qxx.c — драйвер для Форми A; у Wokwi чипа немає, тож у прошивку не лінкується
# (тестується на хості, tests/test_w25qxx.c)
DEVICES_SOURCES  = Devices/mpu6050.c Devices/ssd1306.c Devices/font5x7.c \
                   Devices/sdcard.c Devices/servo.c Devices/pot.c Devices/button.c
APP_SOURCES      = $(wildcard App/*.c)
OWN_SOURCES      = $(CORE_SOURCES) $(PLATFORM_SOURCES) $(DEVICES_SOURCES) $(APP_SOURCES)

ASM_SOURCES = startup_stm32c031xx.s
LDSCRIPT    = STM32C031C6Tx_FLASH.ld

PREFIX = arm-none-eabi-
CC  = $(PREFIX)gcc
AS  = $(PREFIX)gcc -x assembler-with-cpp
CP  = $(PREFIX)objcopy
SZ  = $(PREFIX)size

# Cortex-M0+ не має FPU. (Для F411/F446: -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard)
MCU = -mcpu=cortex-m0plus -mthumb

C_DEFS = -DUSE_HAL_DRIVER -DSTM32C031xx \
         -DLR4_TICK_HZ=$(TICK_HZ) -DLR4_STACK_CHECK=$(STACK_CHECK)
ifneq ($(QPTEST), 0)
C_DEFS += -DLR5_QPTEST=$(QPTEST)
endif
# Стенд м'ютекса (§9.3.1): +0.9 КБ коду м'ютексів FreeRTOS не вміщується з контрактами QP —
# у цьому варіанті вони вимкнені (Q_UNSAFE); сценарії Q_onError (§9.3.4–5) — на QPTEST=1
ifeq ($(QPTEST), 2)
C_DEFS += -DQ_UNSAFE
endif
ifneq ($(STKTEST), 0)
C_DEFS += -DLR5_STKTEST
endif
C_INCLUDES = \
  -ICore/Inc -IPlatform -IInterfaces -IDevices -IApp \
  -I$(RTOS)/include -I$(RTOS)/portable/GCC/ARM_CM0 \
  -I$(QPC)/include -I$(QPC)/ports/freertos \
  -IDrivers/STM32C0xx_HAL_Driver/Inc \
  -IDrivers/STM32C0xx_HAL_Driver/Inc/Legacy \
  -IDrivers/CMSIS/Device/ST/STM32C0xx/Include \
  -IDrivers/CMSIS/Include

BASE_CFLAGS = $(MCU) $(C_DEFS) $(C_INCLUDES) $(OPT) -std=gnu11 -fdata-sections -ffunction-sections
# ЛР3 §5.4: статична оцінка стека — build/*.su (кадр кожної функції);
# ЛР4: + граф викликів (*.ci) для оцінки стека кожної задачі (tools/stack_tree.py)
BASE_CFLAGS += -fstack-usage -fcallgraph-info=su
ifeq ($(DEBUG), 1)
BASE_CFLAGS += -g -gdwarf-2
endif
# Відтворювана збірка: прибираємо шляхи хоста з debug-інфо
BASE_CFLAGS += '-ffile-prefix-map=$(CURDIR)=.'   # лапки: шлях репозиторію може мати пробіли й дужки

# Власний код: усі попередження, і вони — помилки (WERROR=0 щоб тимчасово вимкнути)
WERROR     ?= 1
OWN_WARN    = -Wall -Wextra -Wshadow -Wundef -Wstrict-prototypes -Wstack-usage=256
# ЛР5: макроси QP/C без QS (QP Spy) відкидають аргумент sender (кома-вираз), а
# Q_DEFINE_THIS_MODULE не використовується у файлах без перевірок — це не наші помилки
OWN_WARN   += -Wno-unused-value -Wno-unused-const-variable
# Ідентифікатор збірки в банері й логах (ЛР3 §6: «та сама збірка»): хеш вихідних кодів
# власного шару — однаковий і в Docker, і поза ним; плюс git-хеш, якщо є
FW_SRC_HASH := $(shell (cat $(sort $(wildcard Core/Src/*.c Core/Inc/FreeRTOSConfig.h App/*.[ch] Devices/*.[ch] Platform/*.[ch] Interfaces/*.h)); echo $(TICK_HZ) $(STACK_CHECK) $(QPTEST) $(STKTEST)) 2>/dev/null | sha1sum | cut -c1-8)
FW_GIT      := $(shell git rev-parse --short HEAD 2>/dev/null || echo nogit)
C_DEFS     += -DFW_ID=\"$(FW_SRC_HASH)-$(FW_GIT)\"
# ЛР3 П-20: FW_ID «вшивається» лише в app.o — без цієї залежності зміна main.c не оновлювала
# банер (обидва прогони показали той самий fw=51601fab). Штамп змінюється разом з ідентифікатором.
FW_ID_STAMP := $(BUILD_DIR)/fw_id.stamp
$(shell mkdir -p $(BUILD_DIR); echo '$(FW_SRC_HASH)-$(FW_GIT)' | cmp -s - $(FW_ID_STAMP) 2>/dev/null || echo '$(FW_SRC_HASH)-$(FW_GIT)' > $(FW_ID_STAMP))
ifeq ($(WERROR), 1)
OWN_WARN   += -Werror
endif
# Вендорський код: -Wall -Wextra без -Werror (HAL 1.4.1 під ними чистий — перевірено).
# Додаткові -Wundef/-Wstrict-prototypes дають 49 попереджень: 48× -Wundef у
# stm32c0xx_hal_spi.c і 1× -Wstrict-prototypes у syscalls.c (журнал, П-2) —
# тому ці прапорці лише для власного коду.
# Якщо оновлення HAL принесе нові попередження, вони буде видно у виводі збірки.
VENDOR_WARN = -Wall -Wextra

ASFLAGS = $(MCU) $(OPT) -Wall -fdata-sections -ffunction-sections

LIBS    = -lc -lm -lnosys
# --no-warn-rwx-segments є лише в binutils >= 2.39 (Ubuntu 22.04 має 2.38)
LD_RWX := $(shell $(CC) -Wl,--help 2>/dev/null | grep -q no-warn-rwx-segments && echo -Wl,--no-warn-rwx-segments)
LDFLAGS = $(MCU) $(OPT) $(LTO) -specs=nano.specs -nostartfiles -T$(LDSCRIPT) $(LIBS) \
          -Wl,-Map=$(BUILD_DIR)/$(TARGET).map,--cref -Wl,--gc-sections -Wl,--print-memory-usage $(LD_RWX)

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin

OWN_OBJECTS    = $(addprefix $(BUILD_DIR)/,$(notdir $(OWN_SOURCES:.c=.o)))
VENDOR_OBJECTS = $(addprefix $(BUILD_DIR)/,$(notdir $(VENDOR_SOURCES:.c=.o)))
ASM_OBJECTS    = $(addprefix $(BUILD_DIR)/,$(notdir $(ASM_SOURCES:.s=.o)))
OBJECTS = $(OWN_OBJECTS) $(VENDOR_OBJECTS) $(ASM_OBJECTS)
vpath %.c $(sort $(dir $(OWN_SOURCES) $(VENDOR_SOURCES)))
vpath %.s $(sort $(dir $(ASM_SOURCES)))

$(OWN_OBJECTS):    CFLAGS = $(BASE_CFLAGS) $(OWN_WARN)
$(VENDOR_OBJECTS): CFLAGS = $(BASE_CFLAGS) $(VENDOR_WARN)
# Обробник SysTick порту викликається з нашого SysTick_Handler (Core/Src/stm32c0xx_it.c)
$(BUILD_DIR)/port.o: CFLAGS += -DSysTick_Handler=xPortSysTickHandler
# LTO (ЛР4): ядро + застосунок не вміщувались у 32 КБ (+6.6 КБ); -flto прибирає дублікати
# і вбудовує дрібні функції між файлами. Порт (naked-асемблер з літеральними пулами) — без LTO.
LTO ?= -flto
$(OWN_OBJECTS) $(VENDOR_OBJECTS): CFLAGS += $(LTO)
$(BUILD_DIR)/port.o $(BUILD_DIR)/portasm.o $(BUILD_DIR)/os_simfix.o: LTO =
# П-29: PendSV_Handler порту стає xPortPendSVHandler; вектор — обгортка в Core/Src/os_simfix.c
$(BUILD_DIR)/portasm.o: CFLAGS += -DPendSV_Handler=xPortPendSVHandler
# П-29: ядро (списки через приведення MiniListItem_t/ListItem_t) — без strict aliasing
$(BUILD_DIR)/tasks.o $(BUILD_DIR)/queue.o $(BUILD_DIR)/list.o: CFLAGS += -fno-strict-aliasing

# V=1 — показати повні команди компілятора
V ?= 0
ifeq ($(V), 0)
Q = @
endif

$(BUILD_DIR)/%.o: %.c Makefile | $(BUILD_DIR)
	@echo "  CC  $<"
	$(Q)$(CC) -c $(CFLAGS) -MMD -MP -MF"$(@:%.o=%.d)" $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile | $(BUILD_DIR)
	@echo "  AS  $<"
	$(Q)$(AS) -c $(ASFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) Makefile
	@echo "  LD  $@"
	$(Q)$(CC) $(OBJECTS) $(LDFLAGS) -o $@
	$(SZ) $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O ihex $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf | $(BUILD_DIR)
	$(CP) -O binary -S $< $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
-include $(wildcard $(BUILD_DIR)/*.d)

# FW_ID (див. вище): ao_util.o перекомпільовується, коли змінився ідентифікатор збірки
$(BUILD_DIR)/ao_util.o: $(FW_ID_STAMP)
