MAKEFLAGS += --no-builtin-rules

BUILD_DIR = build

CC = arm-none-eabi-gcc
CFLAGS = -ffunction-sections -fdata-sections -Wall -Wextra -ffreestanding -g -MMD -MP
CPU_FLAGS = -mcpu=cortex-m4 -mthumb
LINK_FLAGS = -nostdlib -T stm32f407.ld -Wl,--gc-sections,--orphan-handling=warn,-Map=$(BUILD_DIR)/out.map

SRCS := startup.c main.c
OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

$(BUILD_DIR)/startup.elf: $(OBJS) stm32f407.ld makefile
	$(CC) $(LINK_FLAGS) $(CPU_FLAGS) $(filter %.o, $^) -o $@ && arm-none-eabi-size $@

$(BUILD_DIR)/%.o: %.c makefile
	$(CC) -c $(CFLAGS) $(CPU_FLAGS) $< -o $@

$(OBJS): | $(BUILD_DIR)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)

.PHONY: flash
flash: $(BUILD_DIR)/startup.elf
	pyocd flash --target stm32f407vg $<


-include $(DEPS)