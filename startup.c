#include "main.h"
#include <stdint.h>

extern uint8_t _stack_pointer;

extern uint8_t _sdata, _edata, _data_flash, _sbss,
    _ebss; // see stm32f407.ld

void reset_handler(void) {
  // copy data
  for (uint32_t i = 0; i < &_edata - &_sdata; ++i) {
    (&_sdata)[i] = (&_data_flash)[i];
  }

  // zero bss
  for (uint32_t i = 0; i < &_ebss - &_sbss; ++i) {
    (&_sbss)[i] = 0;
  }

  main();

  while (1) {
  }
}

const uint32_t vector_table[2] __attribute__((section(".vector_table"))) = {
    (uint32_t)(&_stack_pointer), (uint32_t)(&reset_handler)};
