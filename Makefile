APP = App
RTOS = FreeRTOS-Kernel
CONFIG = config
PROFILES = profiles

OUT := output
TARGET_DIR := $(OUT)$(if $(PROFILE),/$(PROFILES)/$(PROFILE))
TARGET := $(TARGET_DIR)/image.elf
TARGET_TRACE := $(TARGET_DIR)/trace.elf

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
CFLAGS += -MMD -MP -MF"$(DEPS)/$(subst /,_,$(call rest,$(@:.o=.d)))" -MT $@
CFLAGS += -I$(CONFIG) -I$(APP) -I$(RTOS)/include -I$(RTOS_PORT)

LDFLAGS += -T $(APP)/linker.ld
LDFLAGS += -Xlinker --gc-sections
LDFLAGS += -nostartfiles

## FreeRTOS, App and profile C files

RTOS_SRC += list.c 
RTOS_SRC += queue.c 
RTOS_SRC += portable/MemMang/heap_4.c 
RTOS_SRC += portable/GCC/ARM_CM3/port.c 

RTOS_OBJ := $(RTOS_SRC:%.c=%.o)

APP_SRC += main.c 
APP_SRC += uart.c 
APP_SRC += printf/printf.c 
APP_SRC += timer.c

APP_OBJ := $(APP_SRC:%.c=%.o) startup.o
APP_OBJ_OUT := $(addprefix $(OUT)/,$(APP_OBJ))

OBJ := $(RTOS_OBJ) tasks.o
OBJ_TRACE := $(RTOS_OBJ) tasks_trace.o

head = $(firstword $(subst /, ,$1))
rest = $(subst $(firstword $(subst /, ,$1))/,,$1)

VPATH = $(APP) $(RTOS)

all: $(TARGET)

.SECONDARY:

.SECONDEXPANSION:

$(OUT)/$(PROFILES)/%.o: $$(call rest,%.c)
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) -I$(PROFILES)/$(call head,$*) $(CFLAGS) -c $< -o $@

$(OUT)/tasks_trace.o: $(RTOS)/tasks.c
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) -include TracingConfig.h $(CFLAGS) -c $< -o $@

$(OUT)/$(PROFILES)/%/tasks_trace.o: $(RTOS)/tasks.c
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) -include TracingConfig.h -I$(PROFILES)/$* $(CFLAGS) -c $< -o $@

$(OUT)/%.o: %.s
	@mkdir -p $(dir $@) $(DEPS)
	$(AS) $(CPU) $(THUMB) $< -o $@

$(OUT)/%.o: %.c
	@mkdir -p $(dir $@) $(DEPS)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT)/image.elf: $(addprefix $(OUT)/, $(OBJ)) $(APP_OBJ_OUT)
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(OUT)/%/image.elf: $(addprefix $(OUT)/%/, $(OBJ)) $(OUT)/%/setup.o $(APP_OBJ_OUT)
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(OUT)/trace.elf: $(addprefix $(OUT)/, $(OBJ_TRACE)) $(APP_OBJ_OUT)
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(OUT)/%/trace.elf: $(addprefix $(OUT)/%/, $(OBJ_TRACE)) $(OUT)/%/setup.o $(APP_OBJ_OUT)
	$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

clean:
	@rm -rf $(OUT)

run: $(TARGET)
	qemu-system-arm -machine mps2-an385 -cpu cortex-m3 -kernel $(TARGET) -monitor none -nographic -serial stdio

debug: $(TARGET)
	python3 scripts/debug.py $(TARGET)

graph: $(TARGET)
	python3 scripts/graph.py $(TARGET)

trace_run: $(TARGET_TRACE)
	qemu-system-arm -machine mps2-an385 -cpu cortex-m3 -kernel $(TARGET_TRACE) -monitor none -nographic -serial stdio

trace: $(TARGET_TRACE)
	python3 scripts/trace.py $(TARGET_TRACE)

TEST_SUBDIRS := $(wildcard $(PROFILES)/*)
TEST_TARGETS := $(foreach dir,$(TEST_SUBDIRS),$(OUT)/$(dir)/trace.elf)

test: $(TEST_TARGETS)
	@echo "Run testing on binaries... $^"

-include $(wildcard $(DEPS)/**.d)

.PHONY: all clean run graph debug
