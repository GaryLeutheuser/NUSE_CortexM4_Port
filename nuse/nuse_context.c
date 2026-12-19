#include "nuse_types.h"

// For erroneous task return.
void Task_Returned_Handler(void) {
  while (1) {
  }
}

void NUSE_Context_Load() {
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}