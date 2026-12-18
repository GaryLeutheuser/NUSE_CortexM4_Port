#include "main.h"
#include "stm32f4xx.h"
#include <stdint.h>

// These includes have to be in this order to resolve definitions correctly.
// They are spaced out so that the formatter leaves them alone but we can still
// organize our other includes. Fixing this would mean modifying a lot of NUSE.
// Don't do it.

// Start of order matters.
#include "nuse_config.h"

#include "nuse_codes.h"

#include "nuse_types.h"

#include "nuse_data.h"

#include "nuse_prototypes.h"
// End of order matters.

// Idle task.
void NUSE_Idle_Task(void) {}

// LED task - toggle on button press (signal received).
void NUSE_LED_Task(void) {
  U8 signals = NUSE_Signals_Receive();

  if (signals & 0x01) {
    U32 state = GPIOD->ODR;

    // LED was on, turn it off.
    if (state & GPIO_ODR_OD12_Msk) {
      GPIOD->BSRR = GPIO_BSRR_BR12;
    } else {
      GPIOD->BSRR = GPIO_BSRR_BS12;
    }
  }
}

// SysTick timer ISR mapping.
void SysTick_Handler(void) { NUSE_Real_Time_Clock_ISR(); }

// Button handler. Send signal 0x1 to LED task on button press.
void EXTI0_IRQHandler(void) {
  NUSE_NISR_Enter();

  // Clear interrupt.
  EXTI->PR = 1;
  // Send signal.
  NUSE_Signals_Send(1, 0x01);

  NUSE_NISR_Exit();
}

int main(void) {
  NUSE_Init(); /* initialize kernel data */

  // User Initialization

  // SysTick configuration
  NVIC_SetPriority(SysTick_IRQn, NUSE_PRIORITY_LEVEL);
  SysTick->VAL = 0;      // zero systick counter value
  SysTick->LOAD = 15999; // 15999 @ 16 MHz for a 1 ms tick
  SysTick->CTRL = (1 << SysTick_CTRL_TICKINT_Pos) |
                  (1 << SysTick_CTRL_CLKSOURCE_Pos) |
                  (1 << SysTick_CTRL_ENABLE_Pos);

  // Enable GPIOA clock
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  // Falling edge interrupt as button pulls low
  EXTI->RTSR |= EXTI_RTSR_TR0;
  // Unmask.
  EXTI->IMR |= EXTI_IMR_MR0;
  // Set priority.
  NVIC_SetPriority(EXTI0_IRQn, NUSE_PRIORITY_LEVEL);
  __NVIC_EnableIRQ(EXTI0_IRQn);

  // LED
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
  MODIFY_REG(GPIOD->MODER, GPIO_MODER_MODER12_Msk, GPIO_MODER_MODER12_0);

  NUSE_Scheduler(); /* start tasks */
}