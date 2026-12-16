#define SKEPU_PRECOMPILED 1
#define SKEPU_COMPILE_DIR "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs"
#define SKEPU_OPENMP 1
#define SKEPU_OPENCL 1
#define SKEPU_CUDA 1
#line 1 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp"
/**************************
** TDDD56 Lab 3
***************************
** Author:
** August Ernstsson
**************************/

#include <stdio.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <time.h>
#include <iterator>

#include <skepu>
#include <skepu-lib/io.hpp>

#include "support.h"


		namespace skepu { template<> std::string getDataTypeCL<Pixel>() { return "struct Pixel"; } }
		namespace skepu { template<> std::string getDataTypeDefCL<Pixel>() { return R"~~~(typedef struct Pixel { unsigned char r; unsigned char g; unsigned char b; } Pixel;
)~~~"; } }
		
#line 19 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp"

/*
// Filter with pixels histogram
Pixel median_kernel(skepu::Region2D<Pixel> image) {
	int rVal[256] = {0};
	int gVal[256] = {0};
	int bVal[256] = {0};
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	int r, g, b;
	Pixel res;

	for (size_t c = 0; c < 3; c++) {
		int count = 0;
		int index = 0;

		// Filling histograms
		for (int x = -image.oj; x <= image.oj; x++) {
			for (int y = -image.oi; y <= image.oi; y++) {
				if (c == 0) {
					rVal[image(x, y).r] = rVal[image(x, y).r] + 1;
				} else if (c == 1) {
					gVal[image(x, y).g] = gVal[image(x, y).g] + 1;
				} else {
					bVal[image(x, y).b] = bVal[image(x, y).b] + 1;
				}
			}
		}
		// Finding median
		while (count < lenx * leny / 2) {
			if (c == 0) {
				count += rVal[index];
			} else if (c == 1) {
				count += gVal[index];
			} else {
				count += bVal[index];
			}
			index += 1;
		}
		// Median value will be index - 1 at the end of the loop
		if (c == 0) {
			res.r = index - 1;
		} else if (c == 1) {
			res.g = index - 1;
		} else {
			res.b = index - 1;
		}
	}
	return res;
}*/

// Filter with insertion sort
Pixel median_kernel(skepu::Region2D<Pixel> image) {
	#define MAX_RADIUS 50
	#define LEN (MAX_RADIUS * 2 + 1) * (MAX_RADIUS * 2 + 1)
	int rVal[LEN] = {0};
	int gVal[LEN] = {0};
	int bVal[LEN] = {0};
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	int r, g, b;
	Pixel res;

	for (size_t c = 0; c < 3; c++) {
		// Filling arrays
		for (int x = -image.oj; x <= image.oj; x++) {
			for (int y = -image.oi; y <= image.oi; y++) {
				size_t index = (y + image.oi) * lenx + (x + image.oj);
				if (c == 0) {
					rVal[index] = image(x, y).r;
				} else if (c == 1) {
					gVal[index] = image(x, y).g;
				} else {
					bVal[index] = image(x, y).b;
				}
			}
		}
		for (int i = 1; i < lenx * leny; ++i) {
			if (c == 0) {
        			int key = rVal[i];
        			int j = i - 1;
       				while (j >= 0 && rVal[j] > key) {
            				rVal[j + 1] = rVal[j];
            				j = j - 1;
        			}
       				rVal[j + 1] = key;
			} else if (c == 1) {
        			int key = gVal[i];
        			int j = i - 1;
       				while (j >= 0 && gVal[j] > key) {
            				gVal[j + 1] = gVal[j];
            				j = j - 1;
        			}
       				gVal[j + 1] = key;
			} else {
        			int key = bVal[i];
        			int j = i - 1;
       				while (j >= 0 && bVal[j] > key) {
            				bVal[j + 1] = bVal[j];
            				j = j - 1;
        			}
       				bVal[j + 1] = key;
			} 
    		}
		// Median value will be index - 1 at the end of the loop
		if (c == 0) {
			res.r = rVal[lenx * leny / 2];
		} else if (c == 1) {
			res.g = gVal[lenx * leny / 2];
		} else {
			res.b = bVal[lenx * leny / 2];
		}
	}
	return res;
}



struct skepu_userfunction_skepu_skel_0calculateMedian_median_kernel
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp","line":167,"end_line":167},"function":{"name":"median_kernel","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp","line":71,"end_line":133}})SKEPUDEF";
constexpr static size_t totalArity = 1;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
constexpr static bool isPool = false;
using ElwiseArgs = std::tuple<>;
using ContainerArgs = std::tuple<>;
using UniformArgs = std::tuple<>;
typedef std::tuple<> ProxyTags;
using Ret = Pixel;

constexpr static bool prefersMatrix = 0;

constexpr static bool requiresDouble = 0;

#define SKEPU_USING_BACKEND_CUDA 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ Pixel CU([[maybe_unused]] skepu::Region2D<Pixel> image)
{
	#define MAX_RADIUS 50
	#define LEN (MAX_RADIUS * 2 + 1) * (MAX_RADIUS * 2 + 1)
	int rVal[LEN] = {0};
	int gVal[LEN] = {0};
	int bVal[LEN] = {0};
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	int r, g, b;
	Pixel res;

	for (size_t c = 0; c < 3; c++) {
		// Filling arrays
		for (int x = -image.oj; x <= image.oj; x++) {
			for (int y = -image.oi; y <= image.oi; y++) {
				size_t index = (y + image.oi) * lenx + (x + image.oj);
				if (c == 0) {
					rVal[index] = image(x, y).r;
				} else if (c == 1) {
					gVal[index] = image(x, y).g;
				} else {
					bVal[index] = image(x, y).b;
				}
			}
		}
		for (int i = 1; i < lenx * leny; ++i) {
			if (c == 0) {
        			int key = rVal[i];
        			int j = i - 1;
       				while (j >= 0 && rVal[j] > key) {
            				rVal[j + 1] = rVal[j];
            				j = j - 1;
        			}
       				rVal[j + 1] = key;
			} else if (c == 1) {
        			int key = gVal[i];
        			int j = i - 1;
       				while (j >= 0 && gVal[j] > key) {
            				gVal[j + 1] = gVal[j];
            				j = j - 1;
        			}
       				gVal[j + 1] = key;
			} else {
        			int key = bVal[i];
        			int j = i - 1;
       				while (j >= 0 && bVal[j] > key) {
            				bVal[j + 1] = bVal[j];
            				j = j - 1;
        			}
       				bVal[j + 1] = key;
			} 
    		}
		// Median value will be index - 1 at the end of the loop
		if (c == 0) {
			res.r = rVal[lenx * leny / 2];
		} else if (c == 1) {
			res.g = gVal[lenx * leny / 2];
		} else {
			res.b = bVal[lenx * leny / 2];
		}
	}
	return res;
}
#undef SKEPU_USING_BACKEND_CUDA

#define SKEPU_USING_BACKEND_OMP 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block) block
#define VARIANT_CUDA(block)
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel OMP([[maybe_unused]] skepu::Region2D<Pixel> image)
{
	#define MAX_RADIUS 50
	#define LEN (MAX_RADIUS * 2 + 1) * (MAX_RADIUS * 2 + 1)
	int rVal[LEN] = {0};
	int gVal[LEN] = {0};
	int bVal[LEN] = {0};
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	int r, g, b;
	Pixel res;

	for (size_t c = 0; c < 3; c++) {
		// Filling arrays
		for (int x = -image.oj; x <= image.oj; x++) {
			for (int y = -image.oi; y <= image.oi; y++) {
				size_t index = (y + image.oi) * lenx + (x + image.oj);
				if (c == 0) {
					rVal[index] = image(x, y).r;
				} else if (c == 1) {
					gVal[index] = image(x, y).g;
				} else {
					bVal[index] = image(x, y).b;
				}
			}
		}
		for (int i = 1; i < lenx * leny; ++i) {
			if (c == 0) {
        			int key = rVal[i];
        			int j = i - 1;
       				while (j >= 0 && rVal[j] > key) {
            				rVal[j + 1] = rVal[j];
            				j = j - 1;
        			}
       				rVal[j + 1] = key;
			} else if (c == 1) {
        			int key = gVal[i];
        			int j = i - 1;
       				while (j >= 0 && gVal[j] > key) {
            				gVal[j + 1] = gVal[j];
            				j = j - 1;
        			}
       				gVal[j + 1] = key;
			} else {
        			int key = bVal[i];
        			int j = i - 1;
       				while (j >= 0 && bVal[j] > key) {
            				bVal[j + 1] = bVal[j];
            				j = j - 1;
        			}
       				bVal[j + 1] = key;
			} 
    		}
		// Median value will be index - 1 at the end of the loop
		if (c == 0) {
			res.r = rVal[lenx * leny / 2];
		} else if (c == 1) {
			res.g = gVal[lenx * leny / 2];
		} else {
			res.b = bVal[lenx * leny / 2];
		}
	}
	return res;
}
#undef SKEPU_USING_BACKEND_OMP

#define SKEPU_USING_BACKEND_CPU 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block) block
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel CPU([[maybe_unused]] skepu::Region2D<Pixel> image)
{
	#define MAX_RADIUS 50
	#define LEN (MAX_RADIUS * 2 + 1) * (MAX_RADIUS * 2 + 1)
	int rVal[LEN] = {0};
	int gVal[LEN] = {0};
	int bVal[LEN] = {0};
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	int r, g, b;
	Pixel res;

	for (size_t c = 0; c < 3; c++) {
		// Filling arrays
		for (int x = -image.oj; x <= image.oj; x++) {
			for (int y = -image.oi; y <= image.oi; y++) {
				size_t index = (y + image.oi) * lenx + (x + image.oj);
				if (c == 0) {
					rVal[index] = image(x, y).r;
				} else if (c == 1) {
					gVal[index] = image(x, y).g;
				} else {
					bVal[index] = image(x, y).b;
				}
			}
		}
		for (int i = 1; i < lenx * leny; ++i) {
			if (c == 0) {
        			int key = rVal[i];
        			int j = i - 1;
       				while (j >= 0 && rVal[j] > key) {
            				rVal[j + 1] = rVal[j];
            				j = j - 1;
        			}
       				rVal[j + 1] = key;
			} else if (c == 1) {
        			int key = gVal[i];
        			int j = i - 1;
       				while (j >= 0 && gVal[j] > key) {
            				gVal[j + 1] = gVal[j];
            				j = j - 1;
        			}
       				gVal[j + 1] = key;
			} else {
        			int key = bVal[i];
        			int j = i - 1;
       				while (j >= 0 && bVal[j] > key) {
            				bVal[j + 1] = bVal[j];
            				j = j - 1;
        			}
       				bVal[j + 1] = key;
			} 
    		}
		// Median value will be index - 1 at the end of the loop
		if (c == 0) {
			res.r = rVal[lenx * leny / 2];
		} else if (c == 1) {
			res.g = gVal[lenx * leny / 2];
		} else {
			res.b = bVal[lenx * leny / 2];
		}
	}
	return res;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 136 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp"
#include "skepu_skel_0_median_precompiled_Overlap2DKernel_median_kernel.cu"
#line 136 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp"
#include "skepu_skel_0_median_precompiled_Overlap2DKernel_median_kernel_cl_source.inl"
#line 136 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp"
int main(int argc, char* argv[])
{
	if (argc < 5 || (argc > 5 && atoi(argv[5]) < 1))
	{
		std::cout << "Usage: " << argv[0] << " <input> <output> <radius> <backend> [tiles]\n";
		exit(1);
	}
	
	std::string inputFileName = argv[1];
	std::string outputFileName = argv[2];
	const int radius = atoi(argv[3]);
	auto spec = skepu::BackendSpec{argv[4]};
	spec.setCPUThreads(8);
	skepu::setGlobalBackendSpec(spec);
	const int tiles = (argc > 5) ? atoi(argv[5]) : 1;
	
	// Create the full path for writing the image.
	std::stringstream ss;
	ss << (2 * radius + 1) << "x" << (2 * radius + 1);
	if (tiles > 1)
		ss << "-tiles" << tiles;
	std::string outputFile = outputFileName + ss.str() + "-median.png";
		
	skepu::Matrix<Pixel> inputMatrix = ReadPngFileToMatrix(inputFileName, tiles); skepu::trace_label(inputMatrix, "inputMatrix", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp", 159);
	skepu::Matrix<Pixel> outputMatrix(inputMatrix.total_rows(), inputMatrix.total_cols()); skepu::trace_label(outputMatrix, "outputMatrix", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp", 160);
	
	// For tracer/visualizer
	inputMatrix.setLabel("inputMatrix");
	outputMatrix.setLabel("outputMatrix");
	
	// Skeleton instance
	skepu::backend::MapOverlap2D<skepu_userfunction_skepu_skel_0calculateMedian_median_kernel, decltype(&skepu_skel_0_median_precompiled_Overlap2DKernel_median_kernel_conv_cuda_2D_kernel), CLWrapperClass_skepu_skel_0_median_precompiled_Overlap2DKernel_median_kernel> calculateMedian("calculateMedian", skepu_skel_0_median_precompiled_Overlap2DKernel_median_kernel_conv_cuda_2D_kernel);
	calculateMedian.setOverlap(radius, radius);
	calculateMedian.setEdgeMode(skepu::Edge::Duplicate);
	
	auto timeTaken = skepu::benchmark::measureMedian(3, [&]
	{
		(calculateMedian.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/median.cpp", "aea0bf2d843878afcfa6f848994e570ddfd1c6d9f847418861f400d4426b6617", 173) , calculateMedian(outputMatrix, inputMatrix));
	});

	WritePngFileMatrix(outputMatrix, outputFile);
	std::cout << "Time: " << (timeTaken.count() / 1e6) << " seconds.\n";
	
	return 0;
}


