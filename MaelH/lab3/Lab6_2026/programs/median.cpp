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
		while (count <= lenx * leny / 2) {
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
}

/*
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
	*/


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


