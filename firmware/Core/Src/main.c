/* USER CODE BEGIN Header */
/**
 * main.c — ЛР5: продукт Motion-Mirroring Teleoperator на QP/C 8.1.6 поверх FreeRTOS V11.1.0
 * Плата: NUCLEO-C031C6 (Cortex-M0+, 48 МГц, 32 КБ Flash, 12 КБ RAM), Форма B (Wokwi)
 *
 * Шар Core: ініціалізація тактування й периферії (структура як у STM32CubeMX, тіла MX_*
 * — у стилі LL, регістри напряму: HAL_I2C/SPI/ADC/TIM/UART не вміщалися у 32 КБ Flash,
 * журнал ЛР3 П-13), перевірка пристроїв при старті (FR-12) і запуск активних об'єктів:
 * QF_init → пули подій → таблиця підписників → конструктори → QActive_start → QF_run.
 */
/* USER CODE END Header */
#include "main.h"
#include "FreeRTOS.h"

/* USER CODE BEGIN Includes */
#include <string.h>
#include "plat.h"
#include "ao.h"
#include "bsp.h"
#include "meas.h"
#include "pot.h"
#include "servo.h"
#include "status.h"
/* USER CODE END Includes */

/* USER CODE BEGIN PV */
/* Пристрої: стан після перевірки FR-12 передається власникам (Bus — IMU і OLED, Logger — SD) */
static mpu6050_t s_imu;
static ssd1306_t s_oled;
static sdcard_t  s_sd;

/* Пули подій (у порядку зростання блоку, методичка §5.10): розміри — за `qstat` після S3 */
static QF_MPOOL_EL(RecEvt)  s_pool1[16];     /* 16 Б: U32, Btn, Rec, Pos, Query, DumpReq */
static QF_MPOOL_EL(CfgEvt)  s_pool2[4];      /* 24 Б: Cfg, Bias */
/* П-40: рядки команд з RX ISR (LineEvt, 52 Б) — у пулі 4 разом з LogEvt, а не в пулі 3 подій
   AO: потік команд (uart_flood) забирав пул 3 і Q_NEW(BusDone) у Bus падав (Q_onError qf_dyn 630) */
static QF_MPOOL_EL(BusReqEvt) s_pool3[10];   /* 48 Б: BusReq, BusDone, Snap, DumpData */
static QF_MPOOL_EL(LogEvt)  s_pool4[7];      /* 96 Б: рядок для консолі (LogEvt) і рядок команди (LineEvt) */
_Static_assert(sizeof(U32Evt) <= 16 && sizeof(BtnEvt) <= 16 && sizeof(PosEvt) <= 16 &&
               sizeof(QueryEvt) <= 16 && sizeof(DumpReqEvt) <= 16, "pool1");
_Static_assert(sizeof(CfgEvt) <= 24 && sizeof(BiasEvt) <= 24, "pool2");
_Static_assert(sizeof(BusDoneEvt) <= sizeof(BusReqEvt) && sizeof(SnapEvt) <= sizeof(BusReqEvt) &&
               sizeof(DumpDataEvt) <= sizeof(BusReqEvt), "pool3");
_Static_assert(sizeof(LineEvt) > sizeof(BusReqEvt) && sizeof(LineEvt) <= sizeof(LogEvt), "pool4: LineEvt");

/* Черги (вказівники на події) і стеки задач AO — статично; розміри — за `qstat`/`tasks` після S3 */
#define AO_DEF(n_, q_, w_) static QEvtPtr n_##_q[q_]; static StackType_t n_##_stk[w_]
#ifdef LR5_MUTEX           /* §9.3.1: I²C у задачах Sensor/Display; Bus обслуговує лише Capture */
AO_DEF(bus, 4, 80);
#else
AO_DEF(bus, 8, 148);
#endif
AO_DEF(ctrl, 4, 116);
#ifdef LR5_MUTEX
AO_DEF(sensor, 8, 152);
#else
AO_DEF(sensor, 8, 104);
#endif
AO_DEF(logger, 8, 116);
/* П-45: черга Console — LINE+LOG ≤ 7 (усі в пулі 4) + SNAPSHOT ≤ 10 (пул 3) + MODE/DIR_INFO/READY
   (одиниці: режим змінюється не частіше за debounce 50 мс) ≈ 20. З 10 місцями S3 з `status` і telem 20 мс
   переповнив її: SNAPSHOT від Sensor (POST без запасу) → Q_onError qf_port 130 (qp/s3_qp.log) */
AO_DEF(console, 20, 152);
#ifdef LR5_STKTEST
AO_DEF(telem, 3, 64);      /* §9.2 «переповнення стека»: менше за виміряний залишок (432 − 88 = 344 Б) */
#else
AO_DEF(telem, 3, 116);
#endif
#ifdef LR5_MUTEX
AO_DEF(display, 4, 168);
#else
AO_DEF(display, 4, 128);
#endif
AO_DEF(capture, 6, 132);
/* USER CODE END PV */

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
static int  MX_ADC1_Init(void);
static void MX_TIM3_Init(void);

/* ЛР5: GPIO — регістрами (HAL_GPIO_Init 372 Б + HAL_RCC 1 КБ: прошивка з QP/C не вміщувалась
   у 32 КБ, журнал ЛР5 П-33). Конфігурація пінів та сама, що в ЛР3–ЛР4.
   mode: 0 вхід, 1 вихід, 2 альтернативна функція, 3 аналог; od — open-drain; pull: 1 pull-up */
enum { GM_IN = 0, GM_OUT = 1, GM_AF = 2, GM_AN = 3 };
static void gpio_cfg(GPIO_TypeDef *port, uint32_t pins, uint32_t mode, uint32_t od, uint32_t pull,
                     uint32_t speed, uint32_t af)
{
  for (uint32_t i = 0; i < 16u; i++) {
    if (!(pins & (1u << i))) continue;
    uint32_t sh = 2u * i;
    port->OSPEEDR = (port->OSPEEDR & ~(3u << sh)) | (speed << sh);
    port->OTYPER  = (port->OTYPER & ~(1u << i)) | (od << i);
    port->PUPDR   = (port->PUPDR & ~(3u << sh)) | (pull << sh);
    if (mode == GM_AF) {
      volatile uint32_t *afr = &port->AFR[i >> 3];
      uint32_t ash = 4u * (i & 7u);
      *afr = (*afr & ~(0xFu << ash)) | (af << ash);
    }
    port->MODER = (port->MODER & ~(3u << sh)) | (mode << sh);
  }
}
#define gpio_af(port_, pins_, od_, pull_, speed_, af_) gpio_cfg(port_, pins_, GM_AF, od_, pull_, speed_, af_)

static void start_ao(QActive *ao, uint8_t prio, const char *name, QEvtPtr *q, unsigned q_len,
                     StackType_t *stk, unsigned stk_bytes, int probe)
{
  QActive_setAttr(ao, TASK_NAME_ATTR, name);
  QActive_start(ao, prio, q, q_len, stk, stk_bytes, (void *)0);
  bsp_register_ao(ao, q_len, stk_bytes, probe);
}
#define START(ao_, prio_, name_, n_, probe_) \
  start_ao(ao_, prio_, name_, n_##_q, Q_DIM(n_##_q), n_##_stk, sizeof(n_##_stk), probe_)

int main(void)
{
  /* USER CODE BEGIN 1 */
  plat_stack_paint();             /* до будь-яких викликів: шаблон для виміру глибини стека */
  /* USER CODE END 1 */
  __HAL_RCC_SYSCFG_CLK_ENABLE();  /* було HAL_Init → HAL_MspInit (ЛР5 П-33: без stm32c0xx_hal.c) */
  __HAL_RCC_PWR_CLK_ENABLE();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART2_UART_Init();          /* UART перший — щоб бачити решту */
  MX_I2C1_Init();
  MX_SPI1_Init();
  int adc = MX_ADC1_Init();
  MX_TIM3_Init();

  /* USER CODE BEGIN 2 */
  /* FR-12: перевірка пристроїв — ще без планувальника (HAL_Delay), як у ЛР3–ЛР4 */
  mpu6050_setup(&s_imu, &board_i2c1, MPU6050_ADDR_AD0_LOW);
  ssd1306_setup(&s_oled, &board_i2c1, SSD1306_ADDR_SA0_LOW);
  sd_setup(&s_sd, &board_sd_spi);
  plat_servo_set_us(0, SERVO_US_CENTER);          /* FR-12: серво в центр до будь-яких перевірок */
  plat_servo_set_us(1, SERVO_US_CENTER);
  plat_log("EVT t_us=%lu name=boot\r\n", (unsigned long)plat_us());
  plat_log("\r\n==== %s QP/C 8.1.6 + FreeRTOS | fw=%s | %s | SYSCLK=%lu | tick=%lu | reset=0x%02lX ====\r\n",
           APP_FW_TAG, g_fw_id, plat_board_name(), (unsigned long)plat_sysclk_hz(),
           (unsigned long)configTICK_RATE_HZ, (unsigned long)plat_reset_cause());
  int s = mpu6050_identify(&s_imu);
  if (s == ST_OK) s = mpu6050_init(&s_imu);
  bool imu_ok = (s == ST_OK);
  int so = ssd1306_init(&s_oled);
  if (so == ST_OK) so = ssd1306_clear(&s_oled);
  bool oled_ok = (so == ST_OK);
  int ss = sd_init(&s_sd);
  bool sd_ok = (ss == ST_OK);
  traj_dir_t dir;
  bool dir_ok = Logger_load(&s_sd, sd_ok, &dir);  /* каталог журналу читає власник SD (без QP) */
  plat_log("CHK imu=%s who=0x%02X oled=%s sd=%s type=%s adc=%s\r\n",
           imu_ok ? "OK" : st_str(s), s_imu.who_am_i, oled_ok ? "OK" : st_str(so),
           sd_ok ? "OK" : st_str(ss), sd_type_str(s_sd.type), adc == 0 ? "OK" : "FAIL");
  if (!imu_ok) plat_log("ERR IMU not found: servo centered, LIVE disabled\r\n");
  if (!sd_ok)  plat_log("ERR SD not ready: REC/PLAY disabled\r\n");
  plat_log("DIR %s blocks=%u records=%lu duration_ms=%lu\r\n", dir_ok ? "OK" : "NONE",
           dir.blocks, (unsigned long)dir.records, (unsigned long)dir.duration_ms);
  if (oled_ok) {
    ssd1306_line(&s_oled, 0, "MOTION MIRROR LR5");
    ssd1306_line(&s_oled, 1, imu_ok ? "IMU OK" : "IMU NOT FOUND");
    ssd1306_line(&s_oled, 2, sd_ok ? "SD OK" : "SD ERROR");
  }
  int raw = plat_pot_read_raw();                  /* dead-zone — до першого періоду IMU (П-15) */
  int32_t dz = raw >= 0 ? pot_raw_to_deadzone_cdeg((uint32_t)raw) : 0;
  meas_reset();
  /* READY друкує Console першою подією після старту планувальника: до QF_run RX ISR ще не
     приймає рядків (s_started), і команда, надіслана одразу після READY, губилася (П-37) */
  /* далі HAL-час веде хук тіку FreeRTOS: HAL_IncTick додає uwTickFreq мс на тік ядра */
  uwTickFreq = (HAL_TickFreqTypeDef)(1000u / configTICK_RATE_HZ);

  /* Від першого виклику QP (критична секція FreeRTOS до старту планувальника) і до QF_run
     переривання вимкнені (ЛР4 П-22): після цього рядка — жодних HAL_Delay і обміну з пристроями */
  QF_init();
  QF_poolInit(s_pool1, sizeof s_pool1, sizeof s_pool1[0]);
  QF_poolInit(s_pool2, sizeof s_pool2, sizeof s_pool2[0]);
  QF_poolInit(s_pool3, sizeof s_pool3, sizeof s_pool3[0]);
  QF_poolInit(s_pool4, sizeof s_pool4, sizeof s_pool4[0]);
  bsp_pool_sizes(Q_DIM(s_pool1), Q_DIM(s_pool2), Q_DIM(s_pool3), Q_DIM(s_pool4));

  Bus_ctor(&s_imu, &s_oled, oled_ok);
  Controller_ctor(sd_ok);
  Sensor_ctor(imu_ok, imu_ok ? ST_OK : s, dz);
  Logger_ctor();
  Console_ctor(sd_ok, dir.blocks);
  Telem_ctor();
  Display_ctor(oled_ok);
  Capture_ctor(imu_ok);
  /* Від нижчого пріоритету до вищого: початковий перехід Logger уже надсилає подію Console.
     Службові піни для `trace pins` — ті самі канали аналізатора, що в ЛР3–ЛР4. */
  START(AO_Capture,    PRIO_CAPTURE,    "Capture",    capture, PROBE_LONG);
  START(AO_Display,    PRIO_DISPLAY,    "Display",    display, -1);
  START(AO_Telem,      PRIO_TELEM,      "Telem",      telem,   -1);
  START(AO_Console,    PRIO_CONSOLE,    "Console",    console, -1);
  START(AO_Logger,     PRIO_LOGGER,     "Logger",     logger,  PROBE_PWM);
  START(AO_Sensor,     PRIO_SENSOR,     "Sensor",     sensor,  PROBE_IMU);
  START(AO_Controller, PRIO_CONTROLLER, "Controller", ctrl,    PROBE_MARK);
  START(AO_Bus,        PRIO_BUS,        "Bus",        bus,     -1);
  bsp_start();                    /* RX і кнопка починають надсилати події */
  static QEvt const ready = QEVT_INITIALIZER(READY_SIG);
  QACTIVE_POST(AO_Console, &ready, (void *)0);   /* П-37: READY — першим кроком Console після старту */
  return QF_run();                /* QF_onStartup(), vTaskStartScheduler(); не повертається */
  /* USER CODE END 2 */
}

/* HSI 48 МГц, без дільників: SYSCLK = HCLK = PCLK = 48 МГц (RM0490, RCC) — те саме, що
   HAL_RCC_OscConfig/ClockConfig у ЛР3–ЛР4, регістрами (ЛР5 П-33: Flash) */
void SystemClock_Config(void)
{
  FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY) | FLASH_ACR_LATENCY_0;   /* 1 такт очікування */
  while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_0) { }
  RCC->CR |= RCC_CR_HSION;
  while (!(RCC->CR & RCC_CR_HSIRDY)) { }
  RCC->CFGR &= ~(RCC_CFGR_SW | RCC_CFGR_HPRE | RCC_CFGR_PPRE);          /* HSISYS, /1, /1 */
  while (RCC->CFGR & RCC_CFGR_SWS) { }
  RCC->CR &= ~RCC_CR_HSIDIV;                                             /* HSISYS = HSI48/1 */
  SystemCoreClock = 48000000u;
  hal_tick_init();                                                       /* SysTick на новій частоті */
}

/* USART2 → VCP, 115200 8N1: BRR = 417 (−0.08 %), переривання на прийом (консоль) */
static void MX_USART2_UART_Init(void)
{
  __HAL_RCC_USART2_CLK_ENABLE();
  gpio_af(BOARD_VCP_TX_Port, BOARD_VCP_TX_Pin | BOARD_VCP_RX_Pin, 0, 0, 0, BOARD_VCP_AF);
  BOARD_UART->BRR = BOARD_UART_BRR;
  BOARD_UART->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE_RXFNEIE | USART_CR1_UE;
  NVIC_SetPriority(USART2_IRQn, 3);   /* П-29: як SysTick/PendSV — без вкладення ISR */
  NVIC_EnableIRQ(USART2_IRQn);
}

/* I2C1 100 кГц (TIMINGR — board.h), open-drain + pull-up (UM10204 §3.1.1) */
static void MX_I2C1_Init(void)
{
  MODIFY_REG(RCC->CCIPR, RCC_CCIPR_I2C1SEL, 0u);             /* I2C1CLK = PCLK */
  gpio_af(BOARD_I2C_SCL_Port, BOARD_I2C_SCL_Pin | BOARD_I2C_SDA_Pin, 1, 1, 0, BOARD_I2C_AF);
  __HAL_RCC_I2C1_CLK_ENABLE();
  BOARD_I2C->CR1 = 0;                                        /* PE=0, аналоговий фільтр ON, DNF=0 */
  BOARD_I2C->TIMINGR = BOARD_I2C_TIMING;
  BOARD_I2C->CR1 |= I2C_CR1_PE;
}

/* SPI1 master, mode 0, 8 біт, CS# програмний (PB0), старт на 375 кГц */
static void MX_SPI1_Init(void)
{
  __HAL_RCC_SPI1_CLK_ENABLE();
  gpio_af(BOARD_SPI_SCK_Port, BOARD_SPI_SCK_Pin | BOARD_SPI_MISO_Pin | BOARD_SPI_MOSI_Pin,
          0, 0, 2, BOARD_SPI_AF);
  BOARD_SPI->CR1 = SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI | BOARD_SPI_BR_SLOW;
  BOARD_SPI->CR2 = (7u << SPI_CR2_DS_Pos) | SPI_CR2_FRXTH;   /* 8 біт, RXNE на 8 біт */
  BOARD_SPI->CR1 |= SPI_CR1_SPE;
}

/* ADC1: f_ADC = PCLK/2 = 24 МГц, 12 біт, IN0 (PA0), 39.5 циклу вибірки → 2.17 мкс */
static int MX_ADC1_Init(void)
{
  gpio_cfg(BOARD_POT_Port, BOARD_POT_Pin, GM_AN, 0, 0, 0, 0);
  __HAL_RCC_ADC_CLK_ENABLE();
  /* ЛР3 П-16: після програмного скиду (команда reset) Wokwi не повертає АЦП у стан після скиду:
   * ADEN лишався 1, калібрування не стартувало → adc=FAIL. Явний скид блоку через RCC. */
  __HAL_RCC_ADC_FORCE_RESET();
  __HAL_RCC_ADC_RELEASE_RESET();
  ADC1->CR |= ADC_CR_ADVREGEN;                               /* регулятор: tADCVREG_STUP ≤ 20 мкс */
  HAL_Delay(1);
  ADC1->CFGR2 = (1u << ADC_CFGR2_CKMODE_Pos);                /* PCLK/2 */
  ADC1->CFGR1 = 0;                                           /* 12 біт, вирівнювання вправо, одиночне */
  ADC1->SMPR  = (5u << ADC_SMPR_SMP1_Pos);                   /* 39.5 циклу */
  if (board_adc_calibrate() != 0) return -1;
  ADC1->CHSELR = 1u << BOARD_POT_ADC_CH;
  uint32_t t0 = HAL_GetTick();
  while (!(ADC1->ISR & ADC_ISR_CCRDY)) if (HAL_GetTick() - t0 > 5u) return -1;
  ADC1->ISR = ADC_ISR_CCRDY;
  return 0;
}

/* TIM3: 1 МГц (PSC=47), 50 Гц (ARR=19999), CH1/CH2 PWM1 з preload, 1500 мкс (центр) */
static void MX_TIM3_Init(void)
{
  __HAL_RCC_TIM3_CLK_ENABLE();
  gpio_af(BOARD_SERVO_Port, BOARD_SERVO_PAN_Pin | BOARD_SERVO_TILT_Pin, 0,
          GPIO_NOPULL, GPIO_SPEED_FREQ_LOW, BOARD_SERVO_AF);
  TIM_TypeDef *T = BOARD_PWM_TIM;
  T->PSC   = BOARD_TIM3_PSC;
  T->ARR   = BOARD_TIM3_ARR;
  T->CCR1  = 1500;
  T->CCR2  = 1500;
  T->CCMR1 = (6u << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE |
             (6u << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;   /* PWM mode 1 */
  T->CCER  = TIM_CCER_CC1E | TIM_CCER_CC2E;
  T->CR1   = TIM_CR1_ARPE;
  T->EGR   = TIM_EGR_UG;                                     /* завантажити PSC/ARR/CCR */
  T->CR1  |= TIM_CR1_CEN;
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  BOARD_LED_Port->BRR   = BOARD_LED_Pin;
  BOARD_SD_CS_Port->BSRR = BOARD_SD_CS_Pin;                    /* CS# неактивний */
  BOARD_MARK_Port->BRR  = BOARD_MARK_Pin;
  BOARD_PROBE_Port->BRR = BOARD_PROBE0_Pin | BOARD_PROBE1_Pin | BOARD_PROBE2_Pin;

  gpio_cfg(BOARD_LED_Port, BOARD_LED_Pin, GM_OUT, 0, 0, 0, 0);
  gpio_cfg(BOARD_SD_CS_Port, BOARD_SD_CS_Pin, GM_OUT, 0, 0, 2, 0);
  gpio_cfg(BOARD_MARK_Port, BOARD_MARK_Pin, GM_OUT, 0, 0, 2, 0);
  gpio_cfg(BOARD_PROBE_Port, BOARD_PROBE0_Pin | BOARD_PROBE1_Pin | BOARD_PROBE2_Pin, GM_OUT, 0, 0, 2, 0);

  /* Кнопка: на GND, внутрішній pull-up; EXTI на обидва фронти — лічильник брязкоту і
     мітка першого спаду; рішення «натиснуто» — debounce 1 кГц у тіку (П-12) */
  gpio_cfg(BOARD_BTN_Port, BOARD_BTN_Pin, GM_IN, 0, 1, 0, 0);
  EXTI->EXTICR[2] &= ~EXTI_EXTICR3_EXTI8;                      /* лінія 8 ← порт A */
  EXTI->RTSR1 |= BOARD_BTN_Pin;
  EXTI->FTSR1 |= BOARD_BTN_Pin;
  EXTI->IMR1  |= BOARD_BTN_Pin;

  NVIC_SetPriority(BOARD_BTN_IRQn, 3);
  NVIC_EnableIRQ(BOARD_BTN_IRQn);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1) {
    BOARD_LED_Port->ODR ^= BOARD_LED_Pin;   /* швидке мигання = фатальна помилка */
    for (volatile uint32_t i = 0; i < 200000; i++) { }
  }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  plat_log("assert failed: %s:%lu\r\n", file, (unsigned long)line);
}
#endif
