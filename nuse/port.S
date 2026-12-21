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
LDRB R0, [R0]                // Active (outgoing) task index
LDR R1, =NUSE_Task_Context
MRS R2, PSP                 // Load active (outgoing) task SP from PSP into register
STMDB R2!, {R4-R11}         // Push R4-R11 onto task stack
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
LDMIA R1!, {R4-R11}         // Now pop R11-R4 off that stack...
MSR PSP, R1                 // ... and write the updated SP to PSP.
// End Load

MOV R14, #0xFFFFFFFD        // For now, unconditionally make sure we return to thread mode + PSP.
#ifdef ENABLE_PENDSV_TRACE
// Set PE5 low
LDR R0, =0x40021018         // Load Port E BSRR address into R0
LDR R1, =0x00200000         // Mask value to clear PE5
STR R1, [R0]                // Write value to address in R0
#endif
BX LR

.size PendSV_Handler, . - PendSV_Handler

#endif
