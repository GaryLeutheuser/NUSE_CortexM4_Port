#include "main.h"
#include "stm32f4xx.h"
#include <stddef.h>
#include <stdint.h>

extern uint8_t _stack_pointer;

extern uint8_t _sdata, _edata, _data_flash, _sbss,
    _ebss; // see stm32f407.ld

// For unimplemented ISRs.
void Default_Handler(void) {
  // If you end up here, halt and check the IPSR for the exception
  // number of the interrupt that was firing. You should probably
  // implement its ISR or turn it off.
  while (1) {
  }
}

void Reset_Handler(void) {
  // copy data
  for (ptrdiff_t i = 0; i < &_edata - &_sdata; ++i) {
    (&_sdata)[i] = (&_data_flash)[i];
  }

  // zero bss
  for (ptrdiff_t i = 0; i < &_ebss - &_sbss; ++i) {
    (&_sbss)[i] = 0;
  }

#ifdef __ARM_FP
  // Enable FPU
  SCB->CPACR |= ((3UL << 10 * 2) | (3UL << 11 * 2));
  __DSB();
  __ISB();
#endif

  main();

  // We want to get stuck here so we know main returned so we can try and fix
  // it.
  while (1) {
  }
}

// ISR aliases follow. Function name must match exactly when you override
// in order to implement these. Everything maps to default handler until
// implemented. Names follow the CMSIS/ST convention (stm32f407xx.h IRQn_Type).

// Core exceptions (PM0214 section 2.3.4)
void NMI_Handler(void) __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void) __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void) __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void) __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));

// Peripheral interrupts, IRQ positions 0-81 (RM0090 section 12.2)
void WWDG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TAMP_STAMP_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void RTC_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FLASH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RCC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream0_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream1_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream2_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream3_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream4_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream5_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream6_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void ADC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN1_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI9_5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM1_BRK_TIM9_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM1_UP_TIM10_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM1_TRG_COM_TIM11_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM1_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C1_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C2_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART2_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void USART3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void EXTI15_10_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RTC_Alarm_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_WKUP_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM8_BRK_TIM12_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM8_UP_TIM13_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM8_TRG_COM_TIM14_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void TIM8_CC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA1_Stream7_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void FSMC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SDIO_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void SPI3_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART4_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void UART5_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM6_DAC_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void TIM7_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream0_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream1_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream2_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream3_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream4_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void ETH_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void ETH_WKUP_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_TX_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX0_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_RX1_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void CAN2_SCE_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_FS_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream5_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream6_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void DMA2_Stream7_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void USART6_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C3_EV_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void I2C3_ER_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_OUT_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void OTG_HS_EP1_IN_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void OTG_HS_WKUP_IRQHandler(void)
    __attribute__((weak, alias("Default_Handler")));
void OTG_HS_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void DCMI_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void RNG_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));
void FPU_IRQHandler(void) __attribute__((weak, alias("Default_Handler")));

const uint32_t vector_table[] __attribute__((section(".vector_table"))) = {
    // Core: exceptions 0-15
    (uint32_t)(&_stack_pointer),     // 0: initial SP
    (uint32_t)(&Reset_Handler),      // 1
    (uint32_t)(&NMI_Handler),        // 2
    (uint32_t)(&HardFault_Handler),  // 3
    (uint32_t)(&MemManage_Handler),  // 4
    (uint32_t)(&BusFault_Handler),   // 5
    (uint32_t)(&UsageFault_Handler), // 6
    0,                               // 7: reserved
    0,                               // 8: reserved
    0,                               // 9: reserved
    0,                               // 10: reserved
    (uint32_t)(&SVC_Handler),        // 11
    (uint32_t)(&DebugMon_Handler),   // 12
    0,                               // 13: reserved
    (uint32_t)(&PendSV_Handler),     // 14
    (uint32_t)(&SysTick_Handler),    // 15
    // Peripherals: exception 16 + IRQ position
    (uint32_t)(&WWDG_IRQHandler),               // 16: IRQ 0
    (uint32_t)(&PVD_IRQHandler),                // 17: IRQ 1
    (uint32_t)(&TAMP_STAMP_IRQHandler),         // 18: IRQ 2
    (uint32_t)(&RTC_WKUP_IRQHandler),           // 19: IRQ 3
    (uint32_t)(&FLASH_IRQHandler),              // 20: IRQ 4
    (uint32_t)(&RCC_IRQHandler),                // 21: IRQ 5
    (uint32_t)(&EXTI0_IRQHandler),              // 22: IRQ 6
    (uint32_t)(&EXTI1_IRQHandler),              // 23: IRQ 7
    (uint32_t)(&EXTI2_IRQHandler),              // 24: IRQ 8
    (uint32_t)(&EXTI3_IRQHandler),              // 25: IRQ 9
    (uint32_t)(&EXTI4_IRQHandler),              // 26: IRQ 10
    (uint32_t)(&DMA1_Stream0_IRQHandler),       // 27: IRQ 11
    (uint32_t)(&DMA1_Stream1_IRQHandler),       // 28: IRQ 12
    (uint32_t)(&DMA1_Stream2_IRQHandler),       // 29: IRQ 13
    (uint32_t)(&DMA1_Stream3_IRQHandler),       // 30: IRQ 14
    (uint32_t)(&DMA1_Stream4_IRQHandler),       // 31: IRQ 15
    (uint32_t)(&DMA1_Stream5_IRQHandler),       // 32: IRQ 16
    (uint32_t)(&DMA1_Stream6_IRQHandler),       // 33: IRQ 17
    (uint32_t)(&ADC_IRQHandler),                // 34: IRQ 18
    (uint32_t)(&CAN1_TX_IRQHandler),            // 35: IRQ 19
    (uint32_t)(&CAN1_RX0_IRQHandler),           // 36: IRQ 20
    (uint32_t)(&CAN1_RX1_IRQHandler),           // 37: IRQ 21
    (uint32_t)(&CAN1_SCE_IRQHandler),           // 38: IRQ 22
    (uint32_t)(&EXTI9_5_IRQHandler),            // 39: IRQ 23
    (uint32_t)(&TIM1_BRK_TIM9_IRQHandler),      // 40: IRQ 24
    (uint32_t)(&TIM1_UP_TIM10_IRQHandler),      // 41: IRQ 25
    (uint32_t)(&TIM1_TRG_COM_TIM11_IRQHandler), // 42: IRQ 26
    (uint32_t)(&TIM1_CC_IRQHandler),            // 43: IRQ 27
    (uint32_t)(&TIM2_IRQHandler),               // 44: IRQ 28
    (uint32_t)(&TIM3_IRQHandler),               // 45: IRQ 29
    (uint32_t)(&TIM4_IRQHandler),               // 46: IRQ 30
    (uint32_t)(&I2C1_EV_IRQHandler),            // 47: IRQ 31
    (uint32_t)(&I2C1_ER_IRQHandler),            // 48: IRQ 32
    (uint32_t)(&I2C2_EV_IRQHandler),            // 49: IRQ 33
    (uint32_t)(&I2C2_ER_IRQHandler),            // 50: IRQ 34
    (uint32_t)(&SPI1_IRQHandler),               // 51: IRQ 35
    (uint32_t)(&SPI2_IRQHandler),               // 52: IRQ 36
    (uint32_t)(&USART1_IRQHandler),             // 53: IRQ 37
    (uint32_t)(&USART2_IRQHandler),             // 54: IRQ 38
    (uint32_t)(&USART3_IRQHandler),             // 55: IRQ 39
    (uint32_t)(&EXTI15_10_IRQHandler),          // 56: IRQ 40
    (uint32_t)(&RTC_Alarm_IRQHandler),          // 57: IRQ 41
    (uint32_t)(&OTG_FS_WKUP_IRQHandler),        // 58: IRQ 42
    (uint32_t)(&TIM8_BRK_TIM12_IRQHandler),     // 59: IRQ 43
    (uint32_t)(&TIM8_UP_TIM13_IRQHandler),      // 60: IRQ 44
    (uint32_t)(&TIM8_TRG_COM_TIM14_IRQHandler), // 61: IRQ 45
    (uint32_t)(&TIM8_CC_IRQHandler),            // 62: IRQ 46
    (uint32_t)(&DMA1_Stream7_IRQHandler),       // 63: IRQ 47
    (uint32_t)(&FSMC_IRQHandler),               // 64: IRQ 48
    (uint32_t)(&SDIO_IRQHandler),               // 65: IRQ 49
    (uint32_t)(&TIM5_IRQHandler),               // 66: IRQ 50
    (uint32_t)(&SPI3_IRQHandler),               // 67: IRQ 51
    (uint32_t)(&UART4_IRQHandler),              // 68: IRQ 52
    (uint32_t)(&UART5_IRQHandler),              // 69: IRQ 53
    (uint32_t)(&TIM6_DAC_IRQHandler),           // 70: IRQ 54
    (uint32_t)(&TIM7_IRQHandler),               // 71: IRQ 55
    (uint32_t)(&DMA2_Stream0_IRQHandler),       // 72: IRQ 56
    (uint32_t)(&DMA2_Stream1_IRQHandler),       // 73: IRQ 57
    (uint32_t)(&DMA2_Stream2_IRQHandler),       // 74: IRQ 58
    (uint32_t)(&DMA2_Stream3_IRQHandler),       // 75: IRQ 59
    (uint32_t)(&DMA2_Stream4_IRQHandler),       // 76: IRQ 60
    (uint32_t)(&ETH_IRQHandler),                // 77: IRQ 61
    (uint32_t)(&ETH_WKUP_IRQHandler),           // 78: IRQ 62
    (uint32_t)(&CAN2_TX_IRQHandler),            // 79: IRQ 63
    (uint32_t)(&CAN2_RX0_IRQHandler),           // 80: IRQ 64
    (uint32_t)(&CAN2_RX1_IRQHandler),           // 81: IRQ 65
    (uint32_t)(&CAN2_SCE_IRQHandler),           // 82: IRQ 66
    (uint32_t)(&OTG_FS_IRQHandler),             // 83: IRQ 67
    (uint32_t)(&DMA2_Stream5_IRQHandler),       // 84: IRQ 68
    (uint32_t)(&DMA2_Stream6_IRQHandler),       // 85: IRQ 69
    (uint32_t)(&DMA2_Stream7_IRQHandler),       // 86: IRQ 70
    (uint32_t)(&USART6_IRQHandler),             // 87: IRQ 71
    (uint32_t)(&I2C3_EV_IRQHandler),            // 88: IRQ 72
    (uint32_t)(&I2C3_ER_IRQHandler),            // 89: IRQ 73
    (uint32_t)(&OTG_HS_EP1_OUT_IRQHandler),     // 90: IRQ 74
    (uint32_t)(&OTG_HS_EP1_IN_IRQHandler),      // 91: IRQ 75
    (uint32_t)(&OTG_HS_WKUP_IRQHandler),        // 92: IRQ 76
    (uint32_t)(&OTG_HS_IRQHandler),             // 93: IRQ 77
    (uint32_t)(&DCMI_IRQHandler),               // 94: IRQ 78
    0, // 95: IRQ 79: reserved on STM32F407 (CRYP on F415/417)
    (uint32_t)(&RNG_IRQHandler), // 96: IRQ 80
    (uint32_t)(&FPU_IRQHandler), // 97: IRQ 81
};

// There are 98 entries in the vector table: the stack pointer + 97 ISR
// addresses.
static_assert(sizeof(vector_table) / sizeof(vector_table[0]) == 98);
