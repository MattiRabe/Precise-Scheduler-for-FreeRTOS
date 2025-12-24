APP = App
RTOS = FreeRTOS-Kernel
PROFILES = profiles

OUT = output
OUT_PROFILE = $(OUT)$(if $(PROFILE),/$(PROFILES)/$(PROFILE))

CC = arm-none-eabi-gcc
LD = arm-none-eabi-gcc
AS = arm-none-eabi-as

CPU = -mcpu=cortex-m3
THUMB = -mthumb

TARGET = $(OUT_PROFILE)/image.elf

RTOS_PORT = $(RTOS)/portable/GCC/ARM_CM3

CFLAGS += -ffreestanding $(CPU) $(THUMB)
CFLAGS += -Wall -Wextra -Wshadow
CFLAGS += -Wcast-qual -Wcast-align -Wincompatible-pointer-types
CFLAGS += -MMD -MP -MF"$(@:%.o=%.d)" -MT $@
CFLAGS += -g3 -Os -ffunction-sections -fdata-sections
CFLAGS += $(INCLUDE_DIRS)

INCLUDE_DIRS += -I$(PROFILES)/$(PROFILE) -I$(APP) 
INCLUDE_DIRS += -I$(RTOS)/include -I$(RTOS_PORT)

LDFLAGS += -T $(APP)/linker.ld
LDFLAGS += -Xlinker --gc-sections
LDFLAGS += -nostartfiles

## FreeRTOS, App and profile C files

RTOS_SRC += $(RTOS)/tasks.c
RTOS_SRC += $(RTOS)/list.c
RTOS_SRC += $(RTOS)/queue.c
RTOS_SRC += $(RTOS)/portable/MemMang/heap_4.c
RTOS_SRC += $(RTOS)/portable/GCC/ARM_CM3/port.c
RTOS_OBJ := $(RTOS_SRC:%.c=%.o)

APP_SRC += $(APP)/main.c
APP_SRC += $(APP)/uart.c
APP_SRC += $(APP)/printf/printf.c
APP_OBJ := $(APP_SRC:%.c=%.o)

PROFILE_SRC := $(if $(PROFILE),$(wildcard $(PROFILES)/$(PROFILE)/*.c))
PROFILE_OBJ := $(PROFILE_SRC:$(PROFILES)/$(PROFILE)/%.c=%.o)

OBJECTS := $(notdir $(RTOS_OBJ) $(APP_OBJ)) $(PROFILE_OBJ)
OBJECTS_OUT := $(OBJECTS:%=$(OUT_PROFILE)/%) $(OUT)/startup.o
DEPENDENCIES_OUT := $(OBJECTS_OUT:%.o=%.d)

VPATH = $(dir $(RTOS_SRC)) $(dir $(APP_SRC))

all: $(TARGET)

$(OUT)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(CPU) $(THUMB) $< -o $@

$(OUT)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_PROFILE)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJECTS_OUT)
	$(LD) $(CFLAGS) $(LDFLAGS) $(OBJECTS_OUT) -o $(TARGET)

$(DEPENDENCIES_OUT):
include $(wildcard $(DEPENDENCIES_OUT))

clean:
	@rm -rf $(OUT)

run: $(TARGET)
	qemu-system-arm -machine mps2-an385 -cpu cortex-m3 -kernel $(TARGET) -monitor none -nographic -serial stdio

debug: $(TARGET)
	python3 scripts/debug.py $(TARGET)

graph: $(TARGET)
	python3 scripts/graph.py $(TARGET)

preprocessed_tasks:
	$(CC) $(INCLUDE_DIRS) -E -P $(RTOS)/tasks.c > $(OUT)/tasks.c

.PHONY: all clean run graph debug
