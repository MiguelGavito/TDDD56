#define SKEPU_PRECOMPILED 1
#define SKEPU_COMPILE_DIR "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs"
#define SKEPU_OPENMP 1
#define SKEPU_OPENCL 1
#define SKEPU_CUDA 1
#line 1 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
/**************************
** TDDD56 Lab 3
***************************
** Author:
** August Ernstsson
**************************/

#include <iostream>

#include <skepu>
#include <skepu-lib/io.hpp>

/* SkePU user functions */


float mult(float a, float b)
{
	return a * b;
}

float add(float a, float b)
{
	return a + b;
}



struct skepu_userfunction_skepu_skel_0dotMapReduce_mult
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":42,"end_line":42},"function":{"name":"mult","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":16,"end_line":19}})SKEPUDEF";
constexpr static size_t totalArity = 2;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
using ElwiseArgs = std::tuple<float, float>;
using ContainerArgs = std::tuple<>;
using UniformArgs = std::tuple<>;
typedef std::tuple<> ProxyTags;
using Ret = float;

constexpr static bool prefersMatrix = 0;

constexpr static bool requiresDouble = 0;

#define SKEPU_USING_BACKEND_CUDA 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ float CU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_CUDA

#define SKEPU_USING_BACKEND_OMP 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block) block
#define VARIANT_CUDA(block)
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float OMP([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_OMP

#define SKEPU_USING_BACKEND_CPU 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block) block
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float CPU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"

struct skepu_userfunction_skepu_skel_0dotMapReduce_add
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":42,"end_line":42},"function":{"name":"add","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":21,"end_line":24}})SKEPUDEF";
constexpr static size_t totalArity = 2;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
using ElwiseArgs = std::tuple<float, float>;
using ContainerArgs = std::tuple<>;
using UniformArgs = std::tuple<>;
typedef std::tuple<> ProxyTags;
using Ret = float;

constexpr static bool prefersMatrix = 0;

constexpr static bool requiresDouble = 0;

#define SKEPU_USING_BACKEND_CUDA 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ float CU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_CUDA

#define SKEPU_USING_BACKEND_OMP 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block) block
#define VARIANT_CUDA(block)
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float OMP([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_OMP

#define SKEPU_USING_BACKEND_CPU 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block) block
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float CPU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add.cu"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0_cl_source.inl"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"

struct skepu_userfunction_skepu_skel_1dotMap_mult
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":43,"end_line":43},"function":{"name":"mult","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":16,"end_line":19}})SKEPUDEF";
constexpr static size_t totalArity = 2;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
using ElwiseArgs = std::tuple<float, float>;
using ContainerArgs = std::tuple<>;
using UniformArgs = std::tuple<>;
typedef std::tuple<> ProxyTags;
using Ret = float;

constexpr static bool prefersMatrix = 0;

constexpr static bool requiresDouble = 0;

#define SKEPU_USING_BACKEND_CUDA 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ float CU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_CUDA

#define SKEPU_USING_BACKEND_OMP 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block) block
#define VARIANT_CUDA(block)
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float OMP([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_OMP

#define SKEPU_USING_BACKEND_CPU 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block) block
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float CPU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a * b;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_1_dotproduct_precompiled_MapKernel_mult.cu"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2_cl_source.inl"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"

struct skepu_userfunction_skepu_skel_2dotReduce_add
{
static constexpr const char *definition = R"SKEPUDEF({"instance":{"file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":44,"end_line":44},"function":{"name":"add","kind":"function","file":"/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp","line":21,"end_line":24}})SKEPUDEF";
constexpr static size_t totalArity = 2;
constexpr static size_t outArity = 1;
constexpr static bool indexed = 0;
constexpr static bool usesPRNG = 0;
constexpr static size_t randomCount = SKEPU_NO_RANDOM;
using IndexType = void;
using ElwiseArgs = std::tuple<>;
using ContainerArgs = std::tuple<>;
using UniformArgs = std::tuple<float, float>;
typedef std::tuple<> ProxyTags;
using Ret = float;

constexpr static bool prefersMatrix = 0;

constexpr static bool requiresDouble = 0;

#define SKEPU_USING_BACKEND_CUDA 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE __device__ float CU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_CUDA

#define SKEPU_USING_BACKEND_OMP 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block) block
#define VARIANT_CUDA(block)
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float OMP([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_OMP

#define SKEPU_USING_BACKEND_CPU 1
#undef VARIANT_CPU
#undef VARIANT_OPENMP
#undef VARIANT_CUDA
#define VARIANT_CPU(block) block
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block) block
static inline SKEPU_ATTRIBUTE_FORCE_INLINE float CPU([[maybe_unused]] float a, [[maybe_unused]] float b)
{
	return a + b;
}
#undef SKEPU_USING_BACKEND_CPU
};

#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_2_dotproduct_precompiled_ReduceKernel_add.cu"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
#include "skepu_skel_2_dotproduct_precompiled_ReduceKernel_add_cl_source.inl"
#line 27 "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp"
int main(int argc, const char* argv[])
{
	if (argc < 3)
	{
		std::cout << "Usage: " << argv[0] << " <input size> <backend>\n";
		exit(1);
	}
	
	const size_t size = std::stoul(argv[1]);
	auto spec = skepu::BackendSpec{argv[2]};
	spec.setCPUThreads(8); // You may change this
	skepu::setGlobalBackendSpec(spec);
	
	
	/* Skeleton instances */
	skepu::backend::MapReduce<2, skepu_userfunction_skepu_skel_0dotMapReduce_mult, skepu_userfunction_skepu_skel_0dotMapReduce_add, decltype(&skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add), decltype(&skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_ReduceOnly), bool, CLWrapperClass_skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0> dotMapReduce("dotMapReduce", skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add, skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_ReduceOnly, false);
	skepu::backend::Map<2, skepu_userfunction_skepu_skel_1dotMap_mult, decltype(&skepu_skel_1_dotproduct_precompiled_MapKernel_mult), CLWrapperClass_skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2> dotMap("dotMap", skepu_skel_1_dotproduct_precompiled_MapKernel_mult);
	skepu::backend::Reduce1D<skepu_userfunction_skepu_skel_2dotReduce_add, decltype(&skepu_skel_2_dotproduct_precompiled_ReduceKernel_add), CLWrapperClass_skepu_skel_2_dotproduct_precompiled_ReduceKernel_add> dotReduce("dotReduce", skepu_skel_2_dotproduct_precompiled_ReduceKernel_add);
	
	/* SkePU containers */
	skepu::Vector<float> v1(size, 1.0f), v2(size, 2.0f); skepu::trace_label(v1, "v1", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", 47); skepu::trace_label(v2, "v2", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", 47);
	skepu::Vector<float> tmp(size, "Tmp"); skepu::trace_label(tmp, "tmp", "/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", 48);
	
	/* Compute and measure time */
	float resComb = 0, resSep = 0;
	
	auto timeComb = skepu::benchmark::measureMedian(3, [&]
	{
		resComb = (dotMapReduce.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", "06787e813aec14fd46cd1968ce71405e7808534fbe3b98241afd15d3ca16dcbb", 55) , dotMapReduce(v1, v2));
	});
	
	auto timeSep = skepu::benchmark::measureMedian(3, [&]
	{
		(dotMap.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", "06787e813aec14fd46cd1968ce71405e7808534fbe3b98241afd15d3ca16dcbb", 60) , dotMap(tmp, v1, v2));
		resSep = (dotReduce.setSourceLoc("/home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/dotproduct.cpp", "06787e813aec14fd46cd1968ce71405e7808534fbe3b98241afd15d3ca16dcbb", 61) , dotReduce(tmp));
	});
	
	skepu::io::cout << "Time Combined: " << (timeComb.count() / 1e6) << " seconds.\n";
	skepu::io::cout << "Time Separate: " << (timeSep.count() / 1e6) << " seconds.\n";
	
	
	skepu::io::cout << "Result Combined: " << resComb << "\n";
	skepu::io::cout << "Result Separate: " << resSep  << "\n";
	
	return 0;
}

