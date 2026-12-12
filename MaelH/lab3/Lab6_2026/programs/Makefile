# TDDD56 Lab 3
#
#   make                  # builds all the programs into bin/
#   make bin/median       # builds one program
#   make run/median       # build (if outdated), then run
#
#   make TRACE=1 run/median           # with tracing (generates trace/trace_median.json)
#   make run/median RUN_BACKEND=CPU   # another backend (CPU, OpenMP, OpenCL, CUDA)
#   make run/median ARGS="data/small.png output/median 3 OpenCL 4"   # loads the input image tiled 4x4

PROGS = addone dotproduct average median gameoflife

# Default arguments of make run/<program>
RUN_BACKEND ?= OpenMP
lookup.addone      = 100000 $(RUN_BACKEND)
lookup.dotproduct  = 1000000000 $(RUN_BACKEND)
lookup.average     = data/small.png output/average 3 $(RUN_BACKEND)
lookup.median      = data/test.png output/median 16 $(RUN_BACKEND)
lookup.gameoflife  = 100 100 10

COMMON_SOURCES       = ../extras/lodepng.cpp
USER_INCLUDES        = -I ../extras

include ../skepu.mk

all: $(PTESTS)

clean: clean-skepu
.PHONY: all clean

