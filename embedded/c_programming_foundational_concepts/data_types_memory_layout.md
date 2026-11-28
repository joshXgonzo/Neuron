# Data Types & Memory Layout

## 1. Memory Regions

In ARM Cortex-M family MCU's there are different memory regions where different types of data resides:

1. `.data`
   - initialized globals/statics
   - copied from flash storage
2. `.bss`
   - zero-initialized globals/statics
3. `.rodata`
   - constants
4. `.text`
   - code region
5. stack
   - locals
   - automatic
6. heap
   - malloc

Adding `static` to a variable changes local variables from the stack to the `.bss`/`.data`, which survives between calls but introdues reentrancy issues.

In embedded systems, the heap-use is discouraged due to eliminate fragmentation and non-deterministic timing.

## 2. Memory Regions

There are two physical memories that a typical Cortex-M MCU uses: flash and RAM.

### 2.1 Flash

Inside of the flash, there are the vectors + `.text`, `.rodata`, and `.data`

### 2.2 RAM

Inside of the RAM, there are `.data`, `.bss`, and the heap/stack

Inside of the startup sequence for the MCU, the `.data` region (holds the initialized global and static variables) is copied from flash to RAM. This happens at the `Reset_Handler`, which executes before `main()`:

1. Copies the `.data` from flash to RAM
2. Zeros `.bss` in RAM