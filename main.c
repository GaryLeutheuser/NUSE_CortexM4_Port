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

// Idle task.
void NUSE_Idle_Task(void) {
  while (1) {
  }
}

void NUSE_Higher_Priority_Task(void) {
  while (1) {
    NUSE_Semaphore_Release(0);
    NUSE_Task_Sleep(100);
  }
}

void NUSE_Middle_Priority_Task(void) {
  while (1) {
    NUSE_Semaphore_Obtain(0, NUSE_SUSPEND);
    toggle_green_led();
  }
}

void NUSE_Lower_Priority_Task(void) {
  while (1) {
  }
}

// SysTick timer ISR mapping.
void SysTick_Handler(void) { NUSE_Real_Time_Clock_ISR(); }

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

  // Set PendSV to lowest priority (15) for context switching
  // without interrupting other execution.
  NVIC_SetPriority(PendSV_IRQn, 15);

  NUSE_Scheduler(); /* start tasks */
}