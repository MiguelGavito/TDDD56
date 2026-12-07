# CUDA Image Filtering - Lab 5
#
# This Makefile compiles two versions of the image filtering kernel:
#   - naive:  Uses global memory for all pixel accesses.
#   - shared: Uses CUDA shared memory to reuse neighboring pixels.
#
# Usage:
#   make                  Compile both versions (default BLOCKSIZE=16).
#   make naive            Compile only the naive version.
#   make shared           Compile only the shared memory version.
#   make BLOCKSIZE=32     Compile both versions with 32x32 blocks.
#   make naive BLOCKSIZE=32
#                         Compile naive with 32x32 blocks.
#   make shared BLOCKSIZE=32
#                         Compile shared with 32x32 blocks.
#   make clean            Remove compiled executables.
#
# BLOCKSIZE controls the number of threads per block in each dimension.
# For example, BLOCKSIZE=16 creates blocks with 16x16 = 256 threads.
#
# The shared version also reserves dynamic shared memory for each block,
# depending on the block size and filter radius.
#
# After compilation:
#   ./filter_naive
#   ./filter_shared
#
# Compare their execution times using the same input image and filter size.


NVCC = nvcc
CXXFLAGS = -O2
LIBS = -lGL -lglut
COMMON = milli.cpp readppm.cpp

.PHONY: all naive shared clean

all: naive shared

# Naive
naive:
	$(NVCC) $(CXXFLAGS) -DBLOCKSIZE=16 -DUSE_SHARED=0 filter.cu -o filter_naive $(COMMON) $(LIBS)

# Shared memory
shared:
	$(NVCC) $(CXXFLAGS) -DBLOCKSIZE=16 -DUSE_SHARED=1 filter.cu -o filter_shared $(COMMON) $(LIBS)

# Separable filter
separable:
	$(NVCC) $(CXXFLAGS) -DBLOCKSIZE=16 -DUSE_SEPARABLE=1 filter.cu -o filter_separable $(COMMON) $(LIBS)

# Gaussian filter
gaussian:
	$(NVCC) $(CXXFLAGS) -DBLOCKSIZE=16 -DUSE_GAUSSIAN=1 filter.cu -o filter_gaussian $(COMMON) $(LIBS)

# Median filter
median:
	$(NVCC) $(CXXFLAGS) -DBLOCKSIZE=16 -DUSE_MEDIAN=1 filter.cu -o filter_median $(COMMON) $(LIBS)

clean:
	rm -f filter_naive filter_shared filter_separable filter_gaussian filter_median