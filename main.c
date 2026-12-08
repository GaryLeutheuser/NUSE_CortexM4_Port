#include "main.h"
#include <stdint.h>

volatile uint32_t *const GPIOD_BSRR = (volatile uint32_t *)0x40020C18;
volatile uint32_t *const RCC_AHB1ENR = (volatile uint32_t *)0x40023830;
volatile uint32_t *const GPIOD_MODER = (volatile uint32_t *)0x40020C00;

int main(void) {
  // LED Setup
  *RCC_AHB1ENR |= (1 << 3);
  *GPIOD_MODER |= (1 << 24);

  while (1) {
    *GPIOD_BSRR = (1 << 12);
    for (volatile int i = 0; i < 800000; ++i) {
    }
    *GPIOD_BSRR = (1 << 28);
    for (volatile int i = 0; i < 800000; ++i) {
    }
  };
}