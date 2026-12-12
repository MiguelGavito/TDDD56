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
	auto dotMapReduce = skepu::MapReduce<2>(mult, add);
	auto dotMap = skepu::Map<2>(mult);
	auto dotReduce = skepu::Reduce(add);
	
	/* SkePU containers */
	skepu::Vector<float> v1(size, 1.0f), v2(size, 2.0f);
	skepu::Vector<float> tmp(size, "Tmp");
	
	/* Compute and measure time */
	float resComb = 0, resSep = 0;
	
	auto timeComb = skepu::benchmark::measureMedian(3, [&]
	{
		resComb = dotMapReduce(v1, v2);
	});
	
	auto timeSep = skepu::benchmark::measureMedian(3, [&]
	{
		dotMap(tmp, v1, v2);
		resSep = dotReduce(tmp);
	});
	
	skepu::io::cout << "Time Combined: " << (timeComb.count() / 1e6) << " seconds.\n";
	skepu::io::cout << "Time Separate: " << (timeSep.count() / 1e6) << " seconds.\n";
	
	
	skepu::io::cout << "Result Combined: " << resComb << "\n";
	skepu::io::cout << "Result Separate: " << resSep  << "\n";
	
	return 0;
}

