APP = App
RTOS = FreeRTOS-Kernel
TEST = profiles

OUT := output
TARGET := $(OUT)/$(if $(PROFILE),$(TEST)/$(PROFILE)/)image.elf

DEPS := $(OUT)/dependencies

CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
AS = arm-none-eabi-as

CPU = -mcpu=cortex-m3
THUMB = -mthumb

RTOS_PORT = $(RTOS)/portable/GCC/ARM_CM3

CFLAGS += -ffreestanding $(CPU) $(THUMB)
CFLAGS += -Wall -Wextra -Wshadow
CFLAGS += -Wcast-qual -Wcast-align -Wincompatible-pointer-types
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += -MMD -MP -MF"$(DEPS)/$(subst /,_,$(<:.c=.d))" -MT $@
CFLAGS += -I$(APP) -I$(RTOS)/include -I$(RTOS_PORT)

LDFLAGS += -T $(APP)/linker.ld
LDFLAGS += -Xlinker --gc-sections
LDFLAGS += -nostartfiles

## FreeRTOS, App and profile C files

RTOS_SRC += tasks.c
RTOS_SRC += list.c 
RTOS_SRC += queue.c 
RTOS_SRC += portable/MemMang/heap_4.c 
RTOS_SRC += portable/GCC/ARM_CM3/port.c 

RTOS_OBJ := $(RTOS_SRC:%.c=%.o)

APP_SRC += main.c 
APP_SRC += uart.c 
APP_SRC += printf/printf.c 

APP_OBJ := $(APP_SRC:%.c=%.o)

OBJECTS := $(APP_OBJ) $(RTOS_OBJ)
OBJECTS_TEST := $(OBJECTS) setup.o

head = $(firstword $(subst /, ,$1))
rest = $(subst $(firstword $(subst /, ,$1))/,,$1)

VPATH = $(APP) $(RTOS)

all: $(TARGET)

.SECONDARY:

.SECONDEXPANSION:

$(OUT)/$(TEST)/%.o: $(TEST)/%.c
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) -I$(TEST)/$(call head,$*) $(CFLAGS) -c $< -o $@

$(OUT)/$(TEST)/%.o: $$(call rest,%.c)
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) -I$(TEST)/$(call head,$*) $(CFLAGS) -c $< -o $@

$(OUT)/%.o: %.s
	@mkdir -p $(dir $@) $(DEPS)
	$(AS) $(CPU) $(THUMB) $< -o $@

$(OUT)/%.o: %.c
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/image.elf: $(addprefix $(OUT)/, $(OBJECTS)) $(OUT)/startup.o
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(OUT)/$(TEST)/%/image.elf: $(addprefix $(OUT)/$(TEST)/%/, $(OBJECTS_TEST)) $(OUT)/startup.o
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

clean:
	@rm -rf $(OUT)

run: $(TARGET)
	qemu-system-arm -machine mps2-an385 -cpu cortex-m3 -kernel $(TARGET) -monitor none -nographic -serial stdio

debug: $(TARGET)
	python3 scripts/debug.py $(TARGET)

graph: $(TARGET)
	python3 scripts/graph.py $(TARGET)

TEST_SUBDIRS := $(wildcard $(TEST)/*)
TEST_TARGETS := $(foreach dir,$(TEST_SUBDIRS),$(OUT)/$(dir)/image.elf)

test: $(TEST_TARGETS)
	@echo "Run testing on binaries..."

-include $(wildcard $(DEPS)/**.d)

.PHONY: all clean run graph debug
