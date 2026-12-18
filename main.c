#include "main.h"
#include <stdint.h>

// These includes have to be in this order to resolve definitions correctly.
// They are spaced out so that the formatter leaves them alone but we can still
// organize our other includes. Fixing this would mean modifying a lot of NUSE.
// Don't do it.

// Start of order matters.
#include "nuse/nuse_types.h"
#include "nuse_config.h"

#include "nuse_codes.h"

#include "nuse_types.h"

#include "nuse_data.h"

#include "nuse_prototypes.h"
// End of order matters.

// Idle task.
void NUSE_Idle_Task(void) {}

// SysTick timer ISR mapping.
void SysTick_Handler(void) { NUSE_Real_Time_Clock_ISR(); }

// SysTick registers.
volatile uint32_t *const STK_CTRL = (volatile uint32_t *)0xE000E010;
volatile uint32_t *const STK_LOAD = (volatile uint32_t *)0xE000E014;
volatile uint32_t *const STK_VAL = (volatile uint32_t *)0xE000E018;

// SysTick priority is bits 7:4 of the highest byte of SHPR3. Byte-accessible.
volatile uint8_t *const SHPR3_SysTick = (volatile uint8_t *)0xE000ED23;

int main(void) {
  NUSE_Init(); /* initialize kernel data */

  // User Initialization

  // SysTick configuration
  *SHPR3_SysTick = (NUSE_PRIORITY_LEVEL << 4);
  *STK_VAL = 0;      // zero systick counter value
  *STK_LOAD = 15999; // 15999 @ 16 MHz for a 1 ms tick
  *STK_CTRL = (1 << 2) | (1 << 1) |
              (1 << 0); // Set TICKINT, CLKSOURCE, and enable the counter

  NUSE_Scheduler(); /* start tasks */
}