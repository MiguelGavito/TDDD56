#define SKEPU_PRECOMPILED 1
#define SKEPU_COMPILE_DIR "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs"
#define SKEPU_OPENMP 1
#define SKEPU_OPENCL 1
#define SKEPU_CUDA 1
#line 1 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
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
		
#line 19 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"

Pixel average_kernel(skepu::Region2D<Pixel> m)
{
	float r = 0, g = 0, b = 0;
	for (int y = -m.oi; y <= m.oi; ++y)
		for (int x = -m.oj; x <= m.oj; ++x)
		{
			Pixel p = m(y, x);
			r += p.r;
			g += p.g;
			b += p.b;
		}
	float scaling = 1.0 / ((m.oj*2+1)*(m.oi*2+1));
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}

Pixel average_kernel_1d(skepu::Region1D<Pixel> m)
{
	// your code here
	float r = 0, g = 0, b = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		r += p.r;
		g += p.g;
		b += p.b;
	}
	float scaling = 1.0 / (m.oi * 2 + 1);
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}



Pixel gaussian_kernel(skepu::Region1D<Pixel> m, const skepu::Vec<float> stencil)
{
	// your code here
	float r = 0, g = 0, b = 0;
	float divby = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		float w = stencil[x + m.oi];
		r += p.r * w;
		g += p.g * w;
		b += p.b * w;
		divby += w;
	}
	float scaling = 1 / divby;
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}





struct skepu_userfunction_skepu_skel_0combined_average_kernel
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":119,"end_line":119},"function":{"name":"average_kernel","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":20,"end_line":37}})SKEPUDEF";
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ Pixel CU([[maybe_unused]] skepu::Region2D<Pixel> m)
{
	float r = 0, g = 0, b = 0;
	for (int y = -m.oi; y <= m.oi; ++y)
		for (int x = -m.oj; x <= m.oj; ++x)
		{
			Pixel p = m(y, x);
			r += p.r;
			g += p.g;
			b += p.b;
		}
	float scaling = 1.0 / ((m.oj*2+1)*(m.oi*2+1));
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel OMP([[maybe_unused]] skepu::Region2D<Pixel> m)
{
	float r = 0, g = 0, b = 0;
	for (int y = -m.oi; y <= m.oi; ++y)
		for (int x = -m.oj; x <= m.oj; ++x)
		{
			Pixel p = m(y, x);
			r += p.r;
			g += p.g;
			b += p.b;
		}
	float scaling = 1.0 / ((m.oj*2+1)*(m.oi*2+1));
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel CPU([[maybe_unused]] skepu::Region2D<Pixel> m)
{
	float r = 0, g = 0, b = 0;
	for (int y = -m.oi; y <= m.oi; ++y)
		for (int x = -m.oj; x <= m.oj; ++x)
		{
			Pixel p = m(y, x);
			r += p.r;
			g += p.g;
			b += p.b;
		}
	float scaling = 1.0 / ((m.oj*2+1)*(m.oi*2+1));
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_0_average_precompiled_Overlap2DKernel_average_kernel.cu"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_0_average_precompiled_Overlap2DKernel_average_kernel_cl_source.inl"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"

struct skepu_userfunction_skepu_skel_1separable_average_kernel_1d
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":137,"end_line":137},"function":{"name":"average_kernel_1d","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":39,"end_line":56}})SKEPUDEF";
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ Pixel CU([[maybe_unused]] skepu::Region1D<Pixel> m)
{
	// your code here
	float r = 0, g = 0, b = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		r += p.r;
		g += p.g;
		b += p.b;
	}
	float scaling = 1.0 / (m.oi * 2 + 1);
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel OMP([[maybe_unused]] skepu::Region1D<Pixel> m)
{
	// your code here
	float r = 0, g = 0, b = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		r += p.r;
		g += p.g;
		b += p.b;
	}
	float scaling = 1.0 / (m.oi * 2 + 1);
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel CPU([[maybe_unused]] skepu::Region1D<Pixel> m)
{
	// your code here
	float r = 0, g = 0, b = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		r += p.r;
		g += p.g;
		b += p.b;
	}
	float scaling = 1.0 / (m.oi * 2 + 1);
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d.cu"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_1_average_precompiled_OverlapKernel_average_kernel_1d_cl_source.inl"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"

struct skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":158,"end_line":158},"function":{"name":"gaussian_kernel","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp","line":60,"end_line":80}})SKEPUDEF";
constexpr static size_t totalArity = 2;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
constexpr static bool isPool = false;
using ElwiseArgs = std::tuple<>;
using ContainerArgs = std::tuple<const skepu::Vec<float>>;
using UniformArgs = std::tuple<>;
typedef std::tuple<skepu::ProxyTag::Default> ProxyTags;
constexpr static skepu::AccessMode anyAccessMode[] = {
skepu::AccessMode::Read, };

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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ Pixel CU([[maybe_unused]] skepu::Region1D<Pixel> m, [[maybe_unused]] const skepu::Vec<float> stencil)
{
	// your code here
	float r = 0, g = 0, b = 0;
	float divby = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		float w = stencil.data[x + m.oi];
		r += p.r * w;
		g += p.g * w;
		b += p.b * w;
		divby += w;
	}
	float scaling = 1 / divby;
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel OMP([[maybe_unused]] skepu::Region1D<Pixel> m, [[maybe_unused]] const skepu::Vec<float> stencil)
{
	// your code here
	float r = 0, g = 0, b = 0;
	float divby = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		float w = stencil.data[x + m.oi];
		r += p.r * w;
		g += p.g * w;
		b += p.b * w;
		divby += w;
	}
	float scaling = 1 / divby;
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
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
static inline SKEPU_ATTRIBUTE_FORCE_INLINE Pixel CPU([[maybe_unused]] skepu::Region1D<Pixel> m, [[maybe_unused]] const skepu::Vec<float> stencil)
{
	// your code here
	float r = 0, g = 0, b = 0;
	float divby = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = m(x);
		float w = stencil.data[x + m.oi];
		r += p.r * w;
		g += p.g * w;
		b += p.b * w;
		divby += w;
	}
	float scaling = 1 / divby;
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel.cu"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
#include "skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_cl_source.inl"
#line 85 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp"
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
	std::string outputFile = outputFileName + ss.str();
	
	skepu::Matrix<Pixel> inputMatrix = ReadPngFileToMatrix(inputFileName, tiles); skepu::trace_label(inputMatrix, "inputMatrix", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", 108);
	skepu::Matrix<Pixel> outputMatrix(inputMatrix.total_rows(), inputMatrix.total_cols()); skepu::trace_label(outputMatrix, "outputMatrix", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", 109);
	skepu::Matrix<Pixel> tmpMatrix(inputMatrix.total_rows(), inputMatrix.total_cols()); skepu::trace_label(tmpMatrix, "tmpMatrix", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", 110);
	// more containers...?
	
	// For tracer/visualizer
	inputMatrix.setLabel("inputMatrix");
	outputMatrix.setLabel("outputMatrix");
	
	// Original version
	{
		skepu::backend::MapOverlap2D<skepu_userfunction_skepu_skel_0combined_average_kernel, decltype(&skepu_skel_0_average_precompiled_Overlap2DKernel_average_kernel_conv_cuda_2D_kernel), CLWrapperClass_skepu_skel_0_average_precompiled_Overlap2DKernel_average_kernel> combined("combined", skepu_skel_0_average_precompiled_Overlap2DKernel_average_kernel_conv_cuda_2D_kernel);
		combined.setOverlap(radius, radius);
		combined.setEdgeMode(skepu::Edge::Duplicate);
	
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			(combined.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", "20b95378960f518a89848ea45a568320d9412ba3d061d252ed1994a6005605d6", 125) , combined(outputMatrix, inputMatrix));
		});
	
		WritePngFileMatrix(outputMatrix, outputFile + "-average.png");
		std::cout << "Time for combined: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	// Separable version
	// use separable.setOverlapMode(skepu::Overlap::[ColWise RowWise]);
	// and separable.setOverlap(<integer>)
	{
		skepu::backend::MapOverlap1D<skepu_userfunction_skepu_skel_1separable_average_kernel_1d, decltype(&skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU), decltype(&skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_Row), decltype(&skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_Col), decltype(&skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_ColMulti), CLWrapperClass_skepu_skel_1_average_precompiled_OverlapKernel_average_kernel_1d> separable("separable", skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU, skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_Row, skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_Col, skepu_skel_1_average_precompiled_Overlap1DKernel_average_kernel_1d_MapOverlapKernel_CU_Matrix_ColMulti);
        	separable.setEdgeMode(skepu::Edge::Duplicate);
		separable.setOverlap(radius);
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			// your code here
			separable.setOverlapMode(skepu::Overlap::RowWise);
			(separable.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", "20b95378960f518a89848ea45a568320d9412ba3d061d252ed1994a6005605d6", 144) , separable(tmpMatrix, inputMatrix));
			separable.setOverlapMode(skepu::Overlap::ColWise);
			(separable.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", "20b95378960f518a89848ea45a568320d9412ba3d061d252ed1994a6005605d6", 146) , separable(outputMatrix, tmpMatrix));
		});
		
		WritePngFileMatrix(outputMatrix, outputFile + "-separable.png");
		std::cout << "Time for separable: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	// Separable gaussian
	{
		skepu::Vector<float> stencil = sampleGaussian(radius); skepu::trace_label(stencil, "stencil", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", 156);
		stencil.setLabel("stencil");
		skepu::backend::MapOverlap1D<skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel, decltype(&skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU), decltype(&skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Row), decltype(&skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Col), decltype(&skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_ColMulti), CLWrapperClass_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel> gaussian("gaussian", skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU, skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Row, skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Col, skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_ColMulti);
		gaussian.setEdgeMode(skepu::Edge::Duplicate);
		gaussian.setOverlap(radius);
			
		// skeleton instance "gaussian", etc here (remember to set the edge mode)
	
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			// your code here
			gaussian.setOverlapMode(skepu::Overlap::RowWise);
			(gaussian.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", "20b95378960f518a89848ea45a568320d9412ba3d061d252ed1994a6005605d6", 168) , gaussian(tmpMatrix, inputMatrix, stencil));
			gaussian.setOverlapMode(skepu::Overlap::ColWise);
			(gaussian.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/average.cpp", "20b95378960f518a89848ea45a568320d9412ba3d061d252ed1994a6005605d6", 170) , gaussian(outputMatrix, tmpMatrix, stencil));
		});
	
		WritePngFileMatrix(outputMatrix, outputFile + "-gaussian.png");
		std::cout << "Time for gaussian: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	
	return 0;
}


