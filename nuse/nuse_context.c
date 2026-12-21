#include "nuse_config.h"
#include "nuse_codes.h"
#include "nuse_types.h"
#include "nuse_data.h"
#include "nuse_prototypes.h"

// For erroneous task return.
void Task_Returned_Handler(void) {
  while (1) {
  }
}

#if NUSE_SCHEDULER_TYPE != NUSE_RUN_TO_COMPLETION_SCHEDULER

void NUSE_Context_Load(void) {
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

void NUSE_CONTEXT_SWAP(void) {
  // Always set PendSV when we need to swap.
  if (NUSE_Task_Active != NUSE_Task_Next) {
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;

    // If we're in a task context, force the
    // swap by allowing PendSV through the mask.
    // NUSE is designed around context switches
    // happening inside critical sections, which
    // would otherwise mask it.
    if (NUSE_Task_State == NUSE_TASK_CONTEXT)  {
      // Save previous BASEPRI
      U32 BASEPRI_saved = 0;
      asm volatile ("mrs %0, BASEPRI"
                    : "=r"(BASEPRI_saved)
                    :
                    : "memory");
      // Set BASEPRI to 0
      asm volatile ("msr BASEPRI, %0"
                    :
                    : "r"(0)
                    : "memory");
      // Barrier instructions to ensure ordering
      __DSB();
      __ISB();
      // PendSV will fire now
      // Restore BASEPRI
      asm volatile ("msr BASEPRI, %0"
                    :
                    : "r"(BASEPRI_saved)
                    : "memory");
    }
  }
}

#endif
