#  This file is licensed under the GNU General Public License version 3.
#  See the LICENSE file for details.
# 
#  Copyright (C) 2026 Norbert Balbierer <norbert.balbierer@oth-regensburg.de>

# Define OS specific commands depending on platform
ifdef USE_WINDOWS_CALLS
# Windows
	RM = rmdir /Q /S $(subst /,\,$1)
	CP = copy
	ConvertPath = $(subst /,\,$1)
	MKDIR = mkdir $(subst /,\,$1) > nul 2>&1 || (exit 0)
else
# *NIX
    	RM = rm -rf $1
	CP = cp
	ConvertPath = $1
	MKDIR = mkdir $1
endif

# Define project, SDK and build directories
SDKDIR= ../..
ifndef SDKDIR
$(error Path to SDK root (SDKDIR) not set.)
endif
BUILDDIR= build

# Project sources and includes
INCPATH=  -I./src
INCPATH+= -I$(SDKDIR)/include/
SRCDIRS= src
VPATH= $(SRCDIRS)
SRCS= $(wildcard $(addsuffix /*.c, $(SRCDIRS)))
ASRCS= $(wildcard $(addsuffix /*.s, $(SRCDIRS)))

# Common sources and includes
INCPATH+= -I$(SDKDIR)/common
SRCS+= $(wildcard $(addsuffix /*.c, $(SDKDIR)/common))
VPATH+= $(SDKDIR)/common

# FreeRTOS kernel sources and includes
ifeq ($(USE_FREERTOS), 1)
KERNELDIR= $(SDKDIR)/freertos
VPATH+=$(KERNELDIR) $(KERNELDIR)/portable/MemMang \
       $(KERNELDIR)/portable/GCC/ARM_CM4F
INCPATH+= -I$(KERNELDIR)/include
INCPATH+= -I$(KERNELDIR)/portable/GCC/ARM_CM4F
KERNELSRC= $(KERNELDIR)/list.c \
	   $(KERNELDIR)/tasks.c \
	   $(KERNELDIR)/queue.c \
	   $(KERNELDIR)/event_groups.c \
	   $(KERNELDIR)/timers.c \
	   $(KERNELDIR)/portable/GCC/ARM_CM4F/port.c \
	   $(KERNELDIR)/portable/MemMang/heap_3.c
SRCS+= $(KERNELSRC)
endif

# Create list of object files from SRCS and ASRCS
OBJS= $(patsubst %.c, $(BUILDDIR)/%.o, $(notdir $(SRCS)))
OBJS+= $(patsubst %.s, $(BUILDDIR)/%.o, $(notdir $(ASRCS)))

# Compiler options
CFLAGS= -ggdb3 -O0 -mthumb -mcpu=cortex-m0plus -fomit-frame-pointer \
	-mfloat-abi=soft \
	-Dgcc

# Assembler options
AFLAGS= -g -mthumb -mcpu=cortex-m0plus

# Linker options
LDFLAGS= --specs=nosys.specs -mcpu=cortex-m0plus \
	 -mfloat-abi=soft -Wl,--gc-sections \
	 -T $(SDKDIR)/mspm0g.ld


# The output file
TARGET= $(BUILDDIR)/boot.elf

.SILENT:

all: $(TARGET)

$(TARGET): $(OBJS) | $(BUILDDIR)
	$(info Linking $@)
	arm-none-eabi-gcc $(LDFLAGS) $(OBJS) -o $@

$(BUILDDIR)/%.o : %.s | $(BUILDDIR)
	$(info Building $<)
	arm-none-eabi-as $(AFLAGS) -o $@ $<

$(BUILDDIR)/%.o : %.c | $(BUILDDIR)
	$(info Building $<)
	arm-none-eabi-gcc -c $(CFLAGS) $(INCPATH) -o $@ $<


$(BUILDDIR):
	@$(call MKDIR, $(BUILDDIR))

flash: all
	gdb\
		-ex "target remote :3333"\
		-ex "monitor reset halt"\
		-ex "load"\
		-ex "monitor reset halt"\
		-ex "detach"\
		-ex "quit"\
		$(TARGET)

.PHONY: clean rebuild test

test:
	$(info SRCS is $(SRCS))
	$(info OBJS is $(OBJS))


rebuild: clean all

clean:
	$(call RM, $(BUILDDIR)) 
