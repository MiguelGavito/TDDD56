// Reading and writing images. Everything is in this header: SkePU generates the OpenCL type of Pixel only for a file that has a skeleton which uses it.
#pragma once

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <sys/stat.h>
#include <vector>

#include <skepu>

#include "lodepng.h"

// One pixel of an RGB image
struct Pixel
{
	unsigned char r, g, b;
};

// Larger images are not written: raise the limit to write them
static const size_t maxWritePixels = 5000000;

// The directories of a path that is to be written to (output/result.png) are made if they are not there: the programs do not fail on a directory that is missing
inline void makeDirectoriesOf(const std::string &filePath)
{
	for (size_t slash = filePath.find('/', 1); slash != std::string::npos; slash = filePath.find('/', slash + 1))
		mkdir(filePath.substr(0, slash).c_str(), 0777);   // (it exists already, or is made: the write tells if it did not work)
}

// The image is repeated tiles x tiles times, for larger inputs to measure with
inline skepu::Matrix<Pixel> ReadPngFileToMatrix(std::string filePath, int tiles = 1)
{
	SKEPU_TRACE_SCOPE("Read Matrix from PNG");
	std::vector<unsigned char> image;
	unsigned width, height;
	unsigned error = lodepng::decode(image, width, height, filePath, LCT_RGB);
	if (error)
	{
		std::cerr << "decoder error " << error << ": " << lodepng_error_text(error) << std::endl;
		std::exit(EXIT_FAILURE);
	}
	
	skepu::Matrix<Pixel> inputMatrix(height * tiles, width * tiles);
	
	skepu::external([&]
	{
		for (size_t i = 0; i < inputMatrix.total_rows(); i++)
			for (size_t j = 0; j < inputMatrix.total_cols(); j++)
			{
				const unsigned char *p = &image[3 * ((i % height) * width + (j % width))];
				inputMatrix(i, j) = Pixel{p[0], p[1], p[2]};
			}
	}, skepu::write(inputMatrix));
	
	return inputMatrix;
}

inline void WritePngFileMatrix(skepu::Matrix<Pixel> &imageData, std::string filePath)
{
	SKEPU_TRACE_SCOPE("Write Matrix to PNG");
	const size_t rows = imageData.total_rows(), cols = imageData.total_cols();
	if (rows * cols > maxWritePixels)
	{
		std::cerr << "Warning: " << filePath << " not written: " << rows * cols << " pixels, limit " << maxWritePixels
			<< " (maxWritePixels in support.h)" << std::endl;
		return;
	}
	makeDirectoriesOf(filePath);
	std::vector<unsigned char> bytes;
	skepu::external(skepu::read(imageData), [&]
	{
		for (size_t i = 0; i < rows; i++)
			for (size_t j = 0; j < cols; j++)
			{
				const Pixel p = imageData(i, j);
				bytes.insert(bytes.end(), {p.r, p.g, p.b});
			}
	});
	
	std::vector<unsigned char> png;
	unsigned error = lodepng::encode(png, bytes, cols, rows, LCT_RGB);
	if (error)
	{
		std::cerr << "encoder error " << error << ": " << lodepng_error_text(error) << std::endl;
		std::exit(EXIT_FAILURE);
	}
	
	// not lodepng's writing to a file, which does not report a failure
	std::ofstream file(filePath, std::ios::binary);
	file.write(reinterpret_cast<const char *>(png.data()), png.size());
	file.close();
	if (!file)
	{
		std::cerr << "cannot write " << filePath << std::endl;
		std::exit(EXIT_FAILURE);
	}
}

inline skepu::Vector<float> sampleGaussian(int radius)
{
	skepu::Vector<float> vals(radius * 2 + 1);
	float s = radius / 3.0;
	for (int i = -radius; i <= radius; ++i)
	{
		double x = (float)i;
		vals[i+radius] = exp(-x*x / (2*s*s)) / sqrt(2*s*s*M_PI);
	}
	return vals;
}
