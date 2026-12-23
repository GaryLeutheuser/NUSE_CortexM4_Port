#include "nuse_config.h"
#if NUSE_SCHEDULER_TYPE != NUSE_RUN_TO_COMPLETION_SCHEDULER
.syntax unified
.thumb
.section .text.PendSV_Handler, "ax", %progbits
.global PendSV_Handler
.type PendSV_Handler, %function


#include "priority.h"

.align 2
PendSV_Handler:
#ifdef ENABLE_PENDSV_TRACE
// Set PE5 high
LDR R0, =0x40021018         // Load Port E BSRR address into R0
LDR R1, =0x00000020         // Mask value to set PE5
STR R1, [R0]                // Write value to address in R0
#endif
// Only use R0-3 and R12 until R4-11 are saved.
TST R14, #0x4               // Check if bit 2 of LR is set to determine if this is the first task run.

BEQ Load                    // if bit 2 wasn't set, skip saving by branching straight to Load.

// Begin Save
LDR R0, =NUSE_Task_Active
LDRB R0, [R0]               // Active (outgoing) task index
LDR R1, =NUSE_Task_Context
MRS R2, PSP                 // Load active (outgoing) task SP from PSP into register
#ifdef __ARM_FP             // Float support enabled
TST R14, #0x10              // Check if the outgoing context was using FPU
BNE No_FPU_Save             // Bit 4 of LR set: Non-FPU context
VSTMDB R2!, {S16-S31}       // Store FPU registers. Will also trigger core to store S0-15
#endif
No_FPU_Save:
STMDB R2!, {R4-R11,R14}     // Push R4-R11 + EXC_RETURN (R14) onto task stack
STR R2, [R1, R0, LSL #2]    // Write updated SP into task slot table
// End Save

Load:
// Begin Load
LDR R0, =NUSE_Task_Active
// Begin critical - if interrupted, task next could be modified after we read it
MOV R3, #(NUSE_PRIORITY_LEVEL << 4)
MSR BASEPRI, R3
LDR R1, =NUSE_Task_Next
LDRB R1, [R1]
STRB R1, [R0]               // Update active task: NUSE_Task_Active = NUSE_Task_Next
MOV R3, #0x00
MSR BASEPRI, R3
// End critical
#ifdef ENABLE_PENDSV_TRACE
// Output the active task index onto PE6-7 as a 2-bit number
LDR R2, =0x40021018         // Load Port E BSRR address
LSL R3, R1, #6              // Move task index to proper pin position
ORR R3, #0x00C00000         // OR in the clear flags
STR R3, [R2]                // Write value to address
#endif
LDR R1, =NUSE_Task_Context  // First, get the base address of NUSE_Task_Context[]
LDRB R0, [R0]               // Then grab the value of active task
LDR R1, [R1, R0, LSL #2]    // Then, use both to get the SP for the active task
LDMIA R1!, {R4-R11,R14}     // Now pop R14 (EXC_RETURN), R11-R4 off that stack...
#ifdef __ARM_FP             // Float support enabled - pop FPU context first
TST R14, #0x10              // Check if the incoming context was using FPU
BNE No_FPU_Load             // Bit 4 of LR set: Non-FPU context
VLDMIA R1!, {S16-S31}       // Restore S16-S31 from task stack
#endif
No_FPU_Load:
MSR PSP, R1                 // ... and write the updated SP to PSP.
// End Load

#ifdef ENABLE_PENDSV_TRACE
// Set PE5 low
LDR R0, =0x40021018         // Load Port E BSRR address into R0
LDR R1, =0x00200000         // Mask value to clear PE5
STR R1, [R0]                // Write value to address in R0
#endif
BX LR

.size PendSV_Handler, . - PendSV_Handler

#endif
