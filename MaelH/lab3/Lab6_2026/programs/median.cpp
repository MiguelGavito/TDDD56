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



Pixel median_kernel(skepu::Region2D<Pixel> image)
{
	// your code here
	#define MAX_RADIUS 50
	Pixel pixels[(MAX_RADIUS * 2 + 1) * (MAX_RADIUS * 2 + 1)];
	size_t lenx = image.oi * 2 + 1;
	size_t leny = image.oj * 2 + 1;
	// Sorting every rows by the sum of the pixels
	for (int x = -image.oj; x <= image.oj; x++) {
		// Insertion sort : in place, iterative, no need for additional function calls
		// Adapted from Geeks for Geeks insertion sort algortihm
		for (int y = -image.oi + 1; y <= image.oi; y++) {
			size_t index = (x + image.oj) * lenx + y + image.oi;
			pixels[index] = image(x, y);
		}
	}
	// Now, every row are sorted so the median element of each row is in the middle column
	// We can now sort the middle column to have the median in the middle of the matrix
	for (int i = 1; i <= lenx * leny; i++) {
		Pixel tmp;
		Pixel basePixel = pixels[i];
		int key = basePixel.r + basePixel.g + basePixel.b;
		int j = i - 1;
		Pixel curr = pixels[j];
		int sumC = curr.r + curr.g + curr.b;
		while (j >= 0 && sumC > key) {
			// Swap pixels
			pixels[j + 1] = pixels[j];
			j = j - 1;
		}
		pixels[j + 1] = basePixel;
	}
	Pixel res;
	size_t index = lenx * leny / 2;
	res.r = pixels[index].r;
	res.g = pixels[index].g;
	res.b = pixels[index].b;
	return res;
}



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
		
	skepu::Matrix<Pixel> inputMatrix = ReadPngFileToMatrix(inputFileName, tiles);
	skepu::Matrix<Pixel> outputMatrix(inputMatrix.total_rows(), inputMatrix.total_cols());
	
	// For tracer/visualizer
	inputMatrix.setLabel("inputMatrix");
	outputMatrix.setLabel("outputMatrix");
	
	// Skeleton instance
	auto calculateMedian = skepu::MapOverlap(median_kernel);
	calculateMedian.setOverlap(radius, radius);
	calculateMedian.setEdgeMode(skepu::Edge::Duplicate);
	
	auto timeTaken = skepu::benchmark::measureMedian(3, [&]
	{
		calculateMedian(outputMatrix, inputMatrix);
	});

	WritePngFileMatrix(outputMatrix, outputFile);
	std::cout << "Time: " << (timeTaken.count() / 1e6) << " seconds.\n";
	
	return 0;
}


