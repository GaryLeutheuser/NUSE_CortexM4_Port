Build command: 
```
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -T stm32f407.ld -Wl,--gc-sections,--orphan-handling=warn,-Map=out.map startup.c main.c -o startup.elf -ffreestanding -g -ffunction-sections -fdata-sections -Wall -Wextra
```

