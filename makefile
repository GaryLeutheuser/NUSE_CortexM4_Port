MAKEFLAGS += --no-builtin-rules

# default build is debug
BUILD ?= debug

BUILD_DIR = build/$(BUILD)

DEMO_DIR = examples/demo

CC = arm-none-eabi-gcc
CFLAGS = -DSTM32F407xx -Inuse -Iexamples/demo -I$(DEMO_DIR)/nuse -I$(DEMO_DIR)/cmsis/core -I$(DEMO_DIR)/cmsis/device -ffunction-sections -fdata-sections -Wall -Wextra -ffreestanding -g -MMD -MP
ifeq ($(BUILD),prod)
  CFLAGS += -O2
else ifeq ($(BUILD),debug)
  CFLAGS += -O0 -DENABLE_PENDSV_TRACE
else
  $(error BUILD must be debug or prod)
endif
CPU_FLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
LINK_FLAGS = -nostdlib -T $(DEMO_DIR)/stm32f407.ld -Wl,--gc-sections,--orphan-handling=warn,-Map=$(BUILD_DIR)/out.map

# Filter out nuse_main.c as it would conflict with the project main that 
# already exists.
NUSE_SRCS := $(wildcard nuse/*.c)
NUSE_FILTERED_MAIN := $(filter-out nuse/nuse_main.c, $(NUSE_SRCS))
SRCS := $(wildcard $(DEMO_DIR)/*.c) $(wildcard $(DEMO_DIR)/nuse/*.c) $(NUSE_FILTERED_MAIN)
C_OBJS := $(SRCS:%.c=$(BUILD_DIR)/%.o)
ASM_SRCS := nuse/port.S
ASM_OBJS := $(ASM_SRCS:%.S=$(BUILD_DIR)/%.o)
OBJS := $(C_OBJS) $(ASM_OBJS)
DEPS := $(OBJS:.o=.d)

$(BUILD_DIR)/startup.elf: $(OBJS) $(DEMO_DIR)/stm32f407.ld makefile
	$(CC) $(LINK_FLAGS) $(CPU_FLAGS) $(filter %.o, $^) -o $@ && arm-none-eabi-size $@

$(BUILD_DIR)/%.o: %.c makefile
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $(CPU_FLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.S makefile
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $(CPU_FLAGS) $< -o $@

.PHONY: clean
clean:
	rm -rf build/

.PHONY: flash
flash: $(BUILD_DIR)/startup.elf
	pyocd flash --target stm32f407vg $<


-include $(DEPS)