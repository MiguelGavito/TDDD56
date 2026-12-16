#define SKEPU_PRECOMPILED 1
#define SKEPU_COMPILE_DIR "/home/miguelagg/Dev/uni/LiU/TDDD56/MiguelG/lab3/Lab6_2026/programs"
#define SKEPU_OPENMP 1
#define SKEPU_OPENCL 1
#define SKEPU_CUDA 1
#line 1 "/home/miguelagg/Dev/uni/LiU/TDDD56/MiguelG/lab3/Lab6_2026/programs/addone.cpp"
/**************************
** TDDD56 Lab 3
***************************
** Author:
** August Ernstsson
**************************/

#include <iostream>

#include <skepu>
#include <skepu-lib/io.hpp>
#include <skepu-lib/randomize.hpp>

float addOneFunc(float a)
{
	return a+1;
}


int main(int argc, const char* argv[])
{
	/* Program parameters */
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
	auto addOneMap = skepu::Map(addOneFunc);
	
	/* SkePU containers */
	skepu::Vector<float> input(size, "Input"), res(size, "Result");
	skepu::randomize::uniform(input, 0.f, 9.f);
	
	
	// This is how to measure execution times with SkePU: the median of three runs
	auto dur = skepu::benchmark::measureMedian(3, [&]
	{
		// Code to be measured here
		addOneMap(res, input);
	});
	
	/* This is how to print the time */
	skepu::io::cout << "Time: " << (dur.count() / 1e6) << " seconds.\n";
	
	
	/* Print vector for debugging */
	skepu::io::cout << "Input:  " << input << "\n";
	skepu::io::cout << "Result: " << res << "\n";
	
	
	return 0;
}

