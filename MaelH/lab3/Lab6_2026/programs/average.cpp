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
	
	skepu::Matrix<Pixel> inputMatrix = ReadPngFileToMatrix(inputFileName, tiles);
	skepu::Matrix<Pixel> outputMatrix(inputMatrix.total_rows(), inputMatrix.total_cols());
	skepu::Matrix<Pixel> tmpMatrix(inputMatrix.total_rows(), inputMatrix.total_cols());
	// more containers...?
	
	// For tracer/visualizer
	inputMatrix.setLabel("inputMatrix");
	outputMatrix.setLabel("outputMatrix");
	
	// Original version
	{
		auto combined = skepu::MapOverlap(average_kernel);
		combined.setOverlap(radius, radius);
		combined.setEdgeMode(skepu::Edge::Duplicate);
	
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			combined(outputMatrix, inputMatrix);
		});
	
		WritePngFileMatrix(outputMatrix, outputFile + "-average.png");
		std::cout << "Time for combined: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	// Separable version
	// use separable.setOverlapMode(skepu::Overlap::[ColWise RowWise]);
	// and separable.setOverlap(<integer>)
	{
		auto separable = skepu::MapOverlap(average_kernel_1d);
        	separable.setEdgeMode(skepu::Edge::Duplicate);
		separable.setOverlap(radius);
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			// your code here
			separable.setOverlapMode(skepu::Overlap::RowWise);
			separable(tmpMatrix, inputMatrix);
			separable.setOverlapMode(skepu::Overlap::ColWise);
			separable(outputMatrix, tmpMatrix);
		});
		
		WritePngFileMatrix(outputMatrix, outputFile + "-separable.png");
		std::cout << "Time for separable: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	// Separable gaussian
	{
		skepu::Vector<float> stencil = sampleGaussian(radius);
		stencil.setLabel("stencil");
		auto gaussian = skepu::MapOverlap(gaussian_kernel);
		gaussian.setEdgeMode(skepu::Edge::Duplicate);
		gaussian.setOverlap(radius);
			
		// skeleton instance "gaussian", etc here (remember to set the edge mode)
	
		auto timeTaken = skepu::benchmark::measureMedian(7, [&]
		{
			// your code here
			gaussian.setOverlapMode(skepu::Overlap::RowWise);
			gaussian(tmpMatrix, inputMatrix, stencil);
			gaussian.setOverlapMode(skepu::Overlap::ColWise);
			gaussian(outputMatrix, tmpMatrix, stencil);
		});
	
		WritePngFileMatrix(outputMatrix, outputFile + "-gaussian.png");
		std::cout << "Time for gaussian: " << (timeTaken.count() / 1e6) << " seconds.\n";
	}
	
	
	
	return 0;
}


