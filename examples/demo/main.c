#include "main.h"
#include "priority.h"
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

static void toggle_green_led(void) {
  U32 state = GPIOD->ODR;
  if (state & GPIO_ODR_OD12_Msk) {
    GPIOD->BSRR = GPIO_BSRR_BR12;
  } else {
    GPIOD->BSRR = GPIO_BSRR_BS12;
  }
}

void NUSE_Idle_Task(void) {
  while (1) {
  }
}

volatile float x_high = 1.75f;
void NUSE_Higher_Priority_Task(void) {
  while (1) {
    x_high *= 1.2f;

    NUSE_Semaphore_Release(0);
    NUSE_Task_Sleep(100);
  }
}

volatile float x_middle = 1.5f;
void NUSE_Middle_Priority_Task(void) {
  while (1) {
    x_middle *= 2.0f;

    NUSE_Semaphore_Obtain(0, NUSE_SUSPEND);
    toggle_green_led();
  }
}

void NUSE_Lower_Priority_Task(void) {
  while (1) {
  }
}

// SysTick timer ISR mapping.
void SysTick_Handler(void) {
#ifdef ENABLE_PENDSV_TRACE
  GPIOE->BSRR = GPIO_BSRR_BS4; // PE4 High
#endif
  NUSE_Real_Time_Clock_ISR();
#ifdef ENABLE_PENDSV_TRACE
  GPIOE->BSRR = GPIO_BSRR_BR4; // PE4 Low
#endif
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

  // LEDs
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
  MODIFY_REG(GPIOD->MODER, GPIO_MODER_MODER12_Msk,
             GPIO_MODER_MODER12_0); // Green

  // Demo logic analyzer GPIO, PE4-7 as outputs
  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
  MODIFY_REG(GPIOE->MODER,
             GPIO_MODER_MODER4_Msk | GPIO_MODER_MODER5_Msk |
                 GPIO_MODER_MODER6_Msk | GPIO_MODER_MODER7_Msk,
             GPIO_MODER_MODER4_0 | GPIO_MODER_MODER5_0 | GPIO_MODER_MODER6_0 |
                 GPIO_MODER_MODER7_0);

  // Set PendSV to lowest priority (15) for context switching
  // without interrupting other execution.
  NVIC_SetPriority(PendSV_IRQn, 15);

  NUSE_Scheduler(); /* start tasks */
}