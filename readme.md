### Summary

This project is an educational effort to port [Nucleus SE](https://github.com/colin-walls/NUSE) to Cortex-M4 for use on an STM32F407G-DISC1 board that I own.

After reading and working through "Embedded RTOS Design: Insights and Implementation", by Colin Walls, I felt it made sense to continue building on the knowledge obtained and solidify it by doing a port to hardware I actually own (the NUSE source Colin provides is written for ColdFire - you could specifically look at [`nuse_context.c`](https://github.com/colin-walls/NUSE/blob/master/src/nuse_context.c) if you don't know what I mean by that).

It also seemed like a good opportunity to build from foundations to get an understanding of the entire stack, all the way up through the RTOS itself. As a result, this project seeks to contain the minimal necessary logic and configuration to work with the given hardware, in order to both show what a minimum configuration can look like for an STM32F407, as well as serve as an educational opportunity for myself to work through every part of the process.

The idea is to have a project representing what you end up with if you work from just the defining documents of an architecture and microcontroller. Liberties will be taken: I'm not going to rewrite the header files defining the memory map of an STM32F407. But there will be some moments in the commit history where I'll do that for a register or two before bringing in the rest of the file, to show how the pattern would work if necessary.

### Status
- 12/23/2026: FPU support complete. Verified with FPU context register test pattern save/restore tests, and the current high/middle tasks continuously compute two floats.
- 12/21/2026: Split out debug and prod builds. Added instrumentation to debug build. via ENABLE_PENDSV_TRACE. Completed writeup at https://personal-site-4y3.pages.dev/projects/porting-nucleus-se/.
- 12/20/2026: Non-FPU port complete. Verified on the board with a semaphore demo under all four schedulers: run to completion, round robin, time slice and priority.
- 12/19/2026: Context swap implementation complete (via PendSV). Managed ISRs made to match native since ISRs don't perform switches in this port. Round robin application with two tasks blinking LEDs at different rates using `NUSE_Task_Sleep()`.
- 12/18/2026: Critical section port complete, with an improvement to masking to a shared OS priority interrupt level. Basic LED toggle on button press program complete under NUSE RTC scheduler.
- 12/09/2026: Implemented SysTick to provide NUSE tick timing.
- 12/08/2026: A roughly 700 ms, busy loop LED blink program is complete. Booting into minimal C support is done, and the vector table ISR placeholder names are established.

### Usage notes

- To make a new app, copy `nuse/templates/*` into the app and make sure these files are on the include path. Don't place them into `nuse/`.
- The consuming application is expected to provide CMSIS and the `stm32f4xx.h` header and associated files.
- The `ENABLE_PENDSV_TRACE` trace functionality reserves the use of pins PE4-PE7.

### Building/flashing/etc.

To build debug (includes tracing output on pins E4-7 and no optimization):
- `make`

To build prod (no tracing output, `O2` optimization):
- `make BUILD=prod`

To flash (plug the board in via its USB port, this relies on `pyocd`):
- `make flash`
- `make BUILD=prod flash`

To clean:
- `make clean`