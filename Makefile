all: faust-compile shade-synth-daisy

shade-synth-daisy:

# Project Name
TARGET = shade-synth-daisy

# Sources — faust-dsp.h is a header included by main.cpp, not a separate TU
CPP_SOURCES = src/main.cpp

# Add src/ so headers resolve correctly within the src/ directory
# C_INCLUDES = -I./src

# Library Locations
LIBDAISY_DIR ?= ./lib/libDaisy
DAISYSP_DIR ?= ./lib/DaisySP

# Linker Settings
APP_TYPE ?= BOOT_NONE

# Optimization Level (default: -Os for size optimization)
OPT ?= -Os
C_DEFS += -DSEED

# Core location, and generic Makefile.
SYSTEM_FILES_DIR = $(LIBDAISY_DIR)/core
include $(SYSTEM_FILES_DIR)/Makefile

.PHONY: faust-compile
faust-compile:
	faust -lang cpp -i -a ./src/daisy_arch.cpp ./src/dsp/shade.dsp -o ./src/faust-out.cpp