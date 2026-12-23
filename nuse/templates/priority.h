#ifndef PRIORITY_H
#define PRIORITY_H

// Un-comment and set your priority level below.
// The application decides what priority NUSE-modifying ISRs run at.
// #define NUSE_PRIORITY_LEVEL 5

#ifndef NUSE_PRIORITY_LEVEL
#error You must specify a priority for NUSE OS interrupts to run at.
#endif

#endif