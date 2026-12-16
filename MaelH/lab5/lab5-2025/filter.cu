

// Compile with a command-line similar to Lab 4:
// nvcc filter.cu -o filter milli.cpp readppm.ccp -lGL -lglut

// 2017-11-27: Early pre-release, dubbed "beta".
// 2017-12-03: First official version! Brand new lab 5 based on the old lab 6.
// Better variable names, better prepared for some lab tasks. More changes may come
// but I call this version 1.0b2.
// 2017-12-04: Two fixes: Added command-lines (above), fixed a bug in computeImages
// that allocated too much memory. b3
// 2017-12-04: More fixes: Tightened up the kernel with edge clamping.
// Less code, nicer result (no borders). Cleaned up some messed up X and Y. b4
// 2022-12-07: A correction for a deprecated function.
// 2025: Cleanup

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#ifdef __APPLE__
  #include <GLUT/glut.h>
  #include <OpenGL/gl.h>
#else
  #include <GL/glut.h>
#endif
#include "readppm.h"
#include "milli.h"

// Use these for setting shared memory size.
#define maxKernelSizeX 10
#define maxKernelSizeY 10

// GPU settings
#ifndef BLOCKSIZE
#define BLOCKSIZE 16
#endif

__device__ int partition(int arr[], int left, int right, int pivotIndex) {
    int pivotValue = arr[pivotIndex];
    int storeIndex = left;
    // Move pivot to end
    int temp = arr[pivotIndex]; arr[pivotIndex] = arr[right]; arr[right] = temp;
    for (int i = left; i < right; i++) {
        if (arr[i] < pivotValue) {
            temp = arr[storeIndex]; arr[storeIndex] = arr[i]; arr[i] = temp;
            storeIndex++;
        }
    }
    // Move pivot to final place
    temp = arr[storeIndex]; arr[storeIndex] = arr[right]; arr[right] = temp;
    return storeIndex;
}

__device__ int quickSelect(int arr[], int left, int right, int k) {
    if (left == right) return arr[left];
    int pivotIndex = left + (right - left) / 2;
    pivotIndex = partition(arr, left, right, pivotIndex);
    if (k == pivotIndex) return arr[k];
    else if (k < pivotIndex) return quickSelect(arr, left, pivotIndex - 1, k);
    else return quickSelect(arr, pivotIndex + 1, right, k);
}

__device__ void insertionSort(unsigned char values[], int n) {
    for (int i = 1; i < n; i++) {
        unsigned char key = values[i];
        int j = i - 1;

        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j--;
        }

        values[j + 1] = key;
    }
}

__global__ void filter(
	unsigned char *image, 
	unsigned char *out, 
	const unsigned int imagesizex, 
	const unsigned int imagesizey, 
	const int kernelsizex, 
	const int kernelsizey
)
{ 
  // map from blockIdx to pixel position
	int x = blockIdx.x * blockDim.x + threadIdx.x;
	int y = blockIdx.y * blockDim.y + threadIdx.y;

  int dy, dx;
  unsigned int sumx, sumy, sumz;

  int divby = (2*kernelsizex+1)*(2*kernelsizey+1); // Works for box filters only!
	
	if (x < imagesizex && y < imagesizey) // If inside image
	{
// Filter kernel (simple box filter)
	sumx=0;sumy=0;sumz=0;
	for(dy=-kernelsizey;dy<=kernelsizey;dy++)
		for(dx=-kernelsizex;dx<=kernelsizex;dx++)	
		{
			// Use max and min to avoid branching!
			int yy = min(max(y+dy, 0), imagesizey-1);
			int xx = min(max(x+dx, 0), imagesizex-1);
			
			sumx += image[((yy)*imagesizex+(xx))*3+0];
			sumy += image[((yy)*imagesizex+(xx))*3+1];
			sumz += image[((yy)*imagesizex+(xx))*3+2];
		}
	out[(y*imagesizex+x)*3+0] = sumx/divby;
	out[(y*imagesizex+x)*3+1] = sumy/divby;
	out[(y*imagesizex+x)*3+2] = sumz/divby;
	}
}

__global__ void filterShared(
	unsigned char *image,
	unsigned char *out,
	const unsigned int imagesizex,
	const unsigned int imagesizey,
	const int kernelsizex,
	const int kernelsizey
)
{
	// map from blockIdx to pixel position
	int x = blockIdx.x * blockDim.x + threadIdx.x;
	int y = blockIdx.y * blockDim.y + threadIdx.y;

	int tileWidth = blockDim.x + 2 * kernelsizex;
	int tileHeight = blockDim.y + 2 * kernelsizey;

	extern __shared__ unsigned char tile[];

	int sumx = 0, sumy = 0, sumz = 0;
	int divby = (2 * kernelsizex + 1) * (2 * kernelsizey + 1); // Works for box filters only!

	int tid = threadIdx.y * blockDim.x + threadIdx.x;
	int numThreads = blockDim.x * blockDim.y;

	for (int i = tid; i < tileWidth * tileHeight; i += numThreads){
		int tileX = i % tileWidth;
		int tileY = i / tileWidth;

		int globalX = blockIdx.x * blockDim.x + tileX - kernelsizex;
		int globalY = blockIdx.y * blockDim.y + tileY - kernelsizey;

		globalX = min(max(globalX, 0), (int)imagesizex - 1);
		globalY = min(max(globalY, 0), (int)imagesizey - 1);

		int srcIdx = (globalY * imagesizex + globalX) * 3;
		int dstIdx = (tileY * tileWidth + tileX) * 3;

		tile[dstIdx + 0] = image[srcIdx + 0];
		tile[dstIdx + 1] = image[srcIdx + 1];
		tile[dstIdx + 2] = image[srcIdx + 2];
	}

	__syncthreads();
	if (x < imagesizex && y < imagesizey) // If inside image
	{	
		int localX = threadIdx.x + kernelsizex;
		int localY = threadIdx.y + kernelsizey;

		for (int dy = -kernelsizey; dy <= kernelsizey; dy++)
		{
			int globalY = y + dy;
			if (globalY < 0 || globalY >= imagesizey) continue; // Skip out-of-bounds rows
			for (int dx = -kernelsizex; dx <= kernelsizex; dx++)
			{
				int globalX = x + dx;
				if (globalX < 0 || globalX >= imagesizex) continue; //
				int tileX = localX + dx;
				int tileY = localY + dy;

				int index = (tileY * tileWidth + tileX) * 3;

				sumx += tile[index + 0];
				sumy += tile[index + 1];
				sumz += tile[index + 2];
			}
		}

		out[(y * imagesizex + x) * 3 + 0] = sumx / divby;
		out[(y * imagesizex + x) * 3 + 1] = sumy / divby;
		out[(y * imagesizex + x) * 3 + 2] = sumz / divby;

	}
}

__global__ void filterSep(
	unsigned char *image, 
	unsigned char *out, 
	const unsigned int imagesizex, 
	const unsigned int imagesizey, 
	const int kernelsizex, 
	const int kernelsizey
)
{ 
  // map from blockIdx to pixel position
	int x = blockIdx.x * blockDim.x + threadIdx.x;
	int y = blockIdx.y * blockDim.y + threadIdx.y;

	int tileWidth = blockDim.x + 2 * kernelsizex;
	int tileHeight = blockDim.y + 2 * kernelsizey;

	int originalBytes = tileWidth * tileHeight * 3;
	int horizontalOffset = (originalBytes + 3) & ~3; // Align to 4 bytes
	// int horizontalOffset = originalBytes; // Align to 4 bytes

	extern __shared__ unsigned char shared[];

	unsigned char *tileOriginal = shared;
	unsigned int *tileHorizontal = reinterpret_cast<unsigned int *>(shared + horizontalOffset);

	int tid = threadIdx.y * blockDim.x + threadIdx.x;
	int numThreads = blockDim.x * blockDim.y;

	for (int i = tid; i < tileWidth * tileHeight; i += numThreads) {
		int tileX = i % tileWidth;
		int tileY = i / tileWidth;

		int globalX = blockIdx.x * blockDim.x + tileX - kernelsizex;
		int globalY = blockIdx.y * blockDim.y + tileY - kernelsizey;

		globalX = min(max(globalX, 0), (int)imagesizex - 1);
		globalY = min(max(globalY, 0), (int)imagesizey - 1);

		int srcIdx = (globalY * imagesizex + globalX) * 3;
		int dstIdx = (tileY * tileWidth + tileX) * 3;

		tileOriginal[dstIdx + 0] = image[srcIdx + 0];
		tileOriginal[dstIdx + 1] = image[srcIdx + 1];
		tileOriginal[dstIdx + 2] = image[srcIdx + 2];
	}

	__syncthreads();
	int  horizontalWidth = blockDim.x;
	int horizontalElements = horizontalWidth * tileHeight;

	for (int i = tid; i < horizontalElements; i += numThreads) {
		int localX = i % horizontalWidth;
		int localY = i / horizontalWidth;

		int tileX = localX + kernelsizex; 
		int sumR = 0, sumG = 0, sumB = 0;

		for (int dx = -kernelsizex; dx <= kernelsizex; dx++) {
			int index = (localY * tileWidth + tileX + dx) * 3;

			sumR += tileOriginal[index + 0];
			sumG += tileOriginal[index + 1];
			sumB += tileOriginal[index + 2];
		}

		int dst = (localY * horizontalWidth + localX) * 3;

		tileHorizontal[dst + 0] = sumR;
		tileHorizontal[dst + 1] = sumG;
		tileHorizontal[dst + 2] = sumB;
	}

	__syncthreads();
	if (x < imagesizex && y < imagesizey){
        int localY = threadIdx.y + kernelsizey;
        int sumR = 0, sumG = 0, sumB = 0;

        for (int dy = -kernelsizey; dy <= kernelsizey; dy++) {
            int index =
                ((localY + dy) * horizontalWidth + threadIdx.x) * 3;

            sumR += tileHorizontal[index + 0];
            sumG += tileHorizontal[index + 1];
            sumB += tileHorizontal[index + 2];
        }

        int divby = (2 * kernelsizex + 1) *
                    (2 * kernelsizey + 1);

        int dst = (y * imagesizex + x) * 3;

        out[dst + 0] = sumR / divby;
        out[dst + 1] = sumG / divby;
        out[dst + 2] = sumB / divby;
    }

}

// filter Gausian
__global__ void filterGaussian(
	unsigned char *image, 
	unsigned char *out, 
	const unsigned int imagesizex, 
	const unsigned int imagesizey, 
	const int kernelsizex, 
	const int kernelsizey
)
{ 
  // map from blockIdx to pixel position
	int x = blockIdx.x * blockDim.x + threadIdx.x;
	int y = blockIdx.y * blockDim.y + threadIdx.y;

	int tileWidth = blockDim.x + 2 * kernelsizex;
	int tileHeight = blockDim.y + 2 * kernelsizey;
	// int horizontalOffset = originalBytes; // Align to 4 bytes

	extern __shared__ unsigned char shared[];

	int tilePixels = tileWidth * tileHeight;
	int originalBytes = tilePixels * 3;
	int tempBytes = tilePixels * 3 * sizeof(unsigned int);

	int offsetA = (originalBytes + 3) & ~3; // Align to 4 bytes
	int offsetB = offsetA + tempBytes;

	unsigned char *tileOriginal = shared;
	unsigned int *tileA = reinterpret_cast<unsigned int *>(shared + offsetA);
	unsigned int *tileB = reinterpret_cast<unsigned int *>(shared + offsetB);

	int tid = threadIdx.y * blockDim.x + threadIdx.x;
	int numThreads = blockDim.x * blockDim.y;

	for (int i = tid; i < tileWidth * tileHeight; i += numThreads) {
		int tileX = i % tileWidth;
		int tileY = i / tileWidth;

		int globalX = blockIdx.x * blockDim.x + tileX - kernelsizex;
		int globalY = blockIdx.y * blockDim.y + tileY - kernelsizey;

		globalX = min(max(globalX, 0), (int)imagesizex - 1);
		globalY = min(max(globalY, 0), (int)imagesizey - 1);

		int srcIdx = (globalY * imagesizex + globalX) * 3;
		int dstIdx = (tileY * tileWidth + tileX) * 3;

		tileOriginal[dstIdx + 0] = image[srcIdx + 0];
		tileOriginal[dstIdx + 1] = image[srcIdx + 1];
		tileOriginal[dstIdx + 2] = image[srcIdx + 2];
	}

	__syncthreads();
	for (int i = tid; i < tilePixels * 3; i += numThreads){
		tileA[i] = tileOriginal[i];
	}
	__syncthreads();

	int passes = 2 * kernelsizex;

	// repeat the horizontal filter for the size of the kernel
	for (int pass = 0; pass < passes; pass++){
		
		int currentWidth = blockDim.x + (passes - 1 - pass);
		int horizontalElements = currentWidth * tileHeight;

		for (int i = tid; i <  horizontalElements; i += numThreads) {

			int localX = i % currentWidth;
			int localY = i / currentWidth;

			int tileX = localX; 
		
			int sumR = 0, sumG = 0, sumB = 0;

			// 1 x 1 filter gaussian
			for (int dx = 0; dx < 2; dx++) {
				int index = (localY * tileWidth + tileX + dx) * 3;

				sumR += tileA[index + 0];
				sumG += tileA[index + 1];
				sumB += tileA[index + 2];
			}

			int dst = (localY * tileWidth + localX) * 3;

			tileB[dst + 0] = sumR;
			tileB[dst + 1] = sumG;
			tileB[dst + 2] = sumB;


		}
		__syncthreads();

		unsigned int *temp = tileA;
		tileA = tileB;
		tileB = temp;
	}	

	__syncthreads();
	passes = 2 * kernelsizey;

	for (int pass = 0; pass < passes; pass++){
		
		int currentHeight = blockDim.y + (passes - 1 - pass);
		int verticalElements = blockDim.x * currentHeight;

		for (int i = tid; i < verticalElements; i += numThreads) {
			int localX = i % blockDim.x;
			int localY = i / blockDim.x;

			int sumR = 0, sumG = 0, sumB = 0;

			// 1 x 1 filter gaussian
			for (int dy = 0; dy < 2; dy++) {
				int index =
					((localY + dy) * tileWidth + localX) * 3;

				sumR += tileA[index + 0];
				sumG += tileA[index + 1];
				sumB += tileA[index + 2];
			}

			int dst = (localY * tileWidth + localX) * 3;

			tileB[dst + 0] = sumR;
			tileB[dst + 1] = sumG;
			tileB[dst + 2] = sumB;
		}
		__syncthreads();

		unsigned int *temp = tileA;
		tileA = tileB;
		tileB = temp;
	}
	__syncthreads();

	if (x < imagesizex && y < imagesizey){
		int localX = threadIdx.x;
		int localY = threadIdx.y;

		int src = (localY * tileWidth + localX) * 3;
		int dst = (y * imagesizex + x) * 3;

		int passesX = 2 * kernelsizex;
		int passesY = 2 * kernelsizey;

		unsigned int divby = 1 << (passesX + passesY); // 2^(passesX + passesY) 

		out[dst + 0] = tileA[src + 0] / divby;
		out[dst + 1] = tileA[src + 1] / divby;
		out[dst + 2] = tileA[src + 2] / divby;
	}
	// // repeat the vertical filter for the size of the kernel
	// if (x < imagesizex && y < imagesizey){
	// 	int localY = threadIdx.y + kernelsizey;
	// 	int sumR = 0, sumG = 0, sumB = 0;

	// 	for (int dy = -kernelsizey; dy <= kernelsizey; dy++) {
	// 		int index =
	// 			((localY + dy) * horizontalWidth + threadIdx.x) * 3;

	// 		sumR += tileHorizontal[index + 0];
	// 		sumG += tileHorizontal[index + 1];
	// 		sumB += tileHorizontal[index + 2];
	// 	}

	// 	int divby = (2 * kernelsizex + 1) *
	// 				(2 * kernelsizey + 1);

	// 	int dst = (y * imagesizex + x) * 3;

	// 	out[dst + 0] = sumR / divby;
	// 	out[dst + 1] = sumG / divby;
	// 	out[dst + 2] = sumB / divby;
	// }

}

// try to implement median filter, need to redo
/*
__global__ void filterMedian(
	unsigned char *image,unsigned char *out,
	const unsigned int imagesizex,const unsigned int imagesizey,
	const int kernelsizex,const int kernelsizey,
	workspace
)
{
	// map from blockIdx to pixel position
	int x = blockIdx.x * blockDim.x + threadIdx.x;
	int y = blockIdx.y * blockDim.y + threadIdx.y;

	int tileWidth = blockDim.x + 2 * kernelsizex;
	int tileHeight = blockDim.y + 2 * kernelsizey;


	extern __shared__ unsigned char tile[];

	// sum is not needed for median filter
	// int sumx = 0, sumy = 0, sumz = 0;

	// we create an array to hold the pixel valies for the median filter
  // each one for one color canal

  // for median this is not needed
	// int divby = (2 * kernelsizex + 1) * (2 * kernelsizey + 1); // Works for box filters only!

	int tid = threadIdx.y * blockDim.x + threadIdx.x;
	int numThreads = blockDim.x * blockDim.y;

	for (int i = tid; i < tileWidth * tileHeight; i += numThreads){
		int tileX = i % tileWidth;
		int tileY = i / tileWidth;

		int globalX = blockIdx.x * blockDim.x + tileX - kernelsizex;
		int globalY = blockIdx.y * blockDim.y + tileY - kernelsizey;

		globalX = min(max(globalX, 0), (int)imagesizex - 1);
		globalY = min(max(globalY, 0), (int)imagesizey - 1);

		int srcIdx = (globalY * imagesizex + globalX) * 3;
		int dstIdx = (tileY * tileWidth + tileX) * 3;

		tile[dstIdx + 0] = image[srcIdx + 0];
		tile[dstIdx + 1] = image[srcIdx + 1];
		tile[dstIdx + 2] = image[srcIdx + 2];
	}

	__syncthreads();
	if (x < imagesizex && y < imagesizey) // If inside image
	{	
		size_t pixelId = (size_t)y * imagesizex + x;

		int filterWidth = 2 * kernelsizex + 1;
		int filterHeight = 2 * kernelsizey + 1;
		int filterSize = filterWidth * filterHeight;
		
		size_t workspaceOffset = pixelId * filterSize * 9;
		unsigned char *rValues = workspace + workspaceOffset;
		unsigned char *gValues = rValues + filterSize;
		unsigned char *bValues = gValues + filterSize;


		int localX = threadIdx.x + kernelsizex;
		int localY = threadIdx.y + kernelsizey;

		for (int dy = -kernelsizey; dy <= kernelsizey; dy++)
    	{
			for (int dx = -kernelsizex; dx <= kernelsizex; dx++)
			{
				// get index in the filter for median
				int filterWidth = 2 * kernelsizex + 1;

				int idxFilter = (dy + kernelsizey) * filterWidth + (dx + kernelsizex);

				int tileX = localX + dx;
				int tileY = localY + dy;

				int index = (tileY * tileWidth + tileX) * 3;

				rValues[idxFilter] = tile[index + 0];
				gValues[idxFilter] = tile[index + 1];
				bValues[idxFilter] = tile[index + 2];
			}
    	}

		// sort the rgb values arrays
		// using insertion sort O(n)
		
		insertionSort(rValues, filterSize);
		insertionSort(gValues, filterSize);
		insertionSort(bValues, filterSize);

		int medianR = rValues[filterSize/2];
		int medianG = gValues[filterSize/2];
		int medianB = bValues[filterSize/2];


		out[(y * imagesizex + x) * 3 + 0] = medianR;
		out[(y * imagesizex + x) * 3 + 1] = medianG;
		out[(y * imagesizex + x) * 3 + 2] = medianB;

	}
}
*/

__global__ void filterMedian(
	unsigned char *image,unsigned char *out,
	const unsigned int imagesizex,const unsigned int imagesizey,
	const int kernelsizex,const int kernelsizey
)
{
	int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    int tileHeight = blockDim.y + 2 * kernelsizey;

    extern __shared__ unsigned char tileHorizontal[];

    int tid = threadIdx.y * blockDim.x + threadIdx.x;
    int numThreads = blockDim.x * blockDim.y;

    int width = 2 * kernelsizex + 1;

    // PASS 1: Calculate horizontal medians.
    // Include halo rows for the vertical pass.

    for (int i = tid; i < blockDim.x * tileHeight;
         i += numThreads)
    {
        int localX = i % blockDim.x;
        int localY = i / blockDim.x;

        int globalX = blockIdx.x * blockDim.x + localX;
        int globalY = blockIdx.y * blockDim.y
                      + localY - kernelsizey;

        globalY = min(max(globalY, 0), (int)imagesizey - 1);

        for (int c = 0; c < 3; c++)
        {
            unsigned char values[2 * maxKernelSizeX + 1];

            for (int dx = -kernelsizex;
                 dx <= kernelsizex; dx++)
            {
                int xx = min(max(globalX + dx, 0),
                             (int)imagesizex - 1);

                values[dx + kernelsizex] =
                    image[(globalY * imagesizex + xx) * 3 + c];
            }

            insertionSort(values, width);

            int index = (localY * blockDim.x + localX) * 3 + c;

            tileHorizontal[index] = values[kernelsizex];
        }
    }

    // Make sure all horizontal medians are ready.
    __syncthreads();

    // PASS 2: Calculate vertical median.
    if (x < imagesizex && y < imagesizey)
    {
        int localY = threadIdx.y + kernelsizey;

        for (int c = 0; c < 3; c++)
        {
            unsigned char values[2 * maxKernelSizeY + 1];

            for (int dy = -kernelsizey;
                 dy <= kernelsizey; dy++)
            {
                int index =
                    ((localY + dy) * blockDim.x + threadIdx.x) * 3 + c;

                values[dy + kernelsizey] = tileHorizontal[index];
            }

			// quickSelect(values, 0, 2 * kernelsizey, kernelsizey);
            insertionSort(values, 2 * kernelsizey + 1);

            out[(y * imagesizex + x) * 3 + c] =
                values[kernelsizey];
        }
    }
}

// Global variables for image data

unsigned char *image, *pixels, *dev_bitmap, *dev_input;
unsigned int imagesizey, imagesizex; // Image size

////////////////////////////////////////////////////////////////////////////////
// main computation function
////////////////////////////////////////////////////////////////////////////////
void computeImages(int kernelsizex, int kernelsizey)
{
	cudaEvent_t start, stop;
	float milliseconds = 0;

	cudaEventCreate(&start);
	cudaEventCreate(&stop);

	if (kernelsizex > maxKernelSizeX || kernelsizey > maxKernelSizeY)
	{
		printf("Kernel size out of bounds!\n");
		return;
	}

	pixels = (unsigned char *) malloc(imagesizex*imagesizey*3);
	cudaMalloc( (void**)&dev_input, imagesizex*imagesizey*3);
	cudaMemcpy( dev_input, image, imagesizey*imagesizex*3, cudaMemcpyHostToDevice );
	cudaMalloc( (void**)&dev_bitmap, imagesizex*imagesizey*3);
	dim3 dimBlock(BLOCKSIZE, BLOCKSIZE);
	dim3 grid((imagesizex + BLOCKSIZE - 1) / BLOCKSIZE,(imagesizey + BLOCKSIZE - 1) / BLOCKSIZE);
	
	int tileWidth = BLOCKSIZE + 2*kernelsizex;
	int tileHeight = BLOCKSIZE + 2*kernelsizey;

	int tilePixels = tileWidth * tileHeight;

	int originalBytes = tilePixels * 3;
	int tempBytes = tilePixels * 3 * sizeof(unsigned int);

	int horizontalOffset = (originalBytes + 3) & ~3; // Align to 4 bytes

	int sharedBytes = horizontalOffset + 2 * tempBytes; // Total shared memory size);

	cudaEventRecord(start);

#if USE_MEDIAN
	filterMedian<<<grid,dimBlock,sharedBytes>>>(
		dev_input, 
		dev_bitmap, 
		imagesizex, 
		imagesizey, 
		kernelsizex, 
		kernelsizey
	); // Median filter
	cudaError_t error = cudaGetLastError();
	printf("Error after first kernel: %s\n", cudaGetErrorString(error));
	
#elif USE_GAUSSIAN
	filterGaussian<<<grid,dimBlock,sharedBytes>>>(
		dev_input, 
		dev_bitmap, 
		imagesizex, 
		imagesizey, 
		kernelsizex, 
		kernelsizey
	); // Gaussian filter
	cudaError_t error = cudaGetLastError();
	printf("Error after first kernel: %s\n", cudaGetErrorString(error));
#elif USE_SEPARABLE
	filterSep<<<grid,dimBlock,sharedBytes>>>(
		dev_input, 
		dev_bitmap, 
		imagesizex, 
		imagesizey, 
		kernelsizex, 
		kernelsizey
	); 
	cudaError_t error = cudaGetLastError();
	printf("Error after first kernel: %s\n", cudaGetErrorString(error));


#elif USE_SHARED
	filterShared<<<grid,dimBlock,sharedBytes>>>(
		dev_input, 
		dev_bitmap, 
		imagesizex, 
		imagesizey, 
		kernelsizex, 
		kernelsizey
	); // Shared memory version
#else
	filter<<<grid,dimBlock>>>(
		dev_input, 
		dev_bitmap, 
		imagesizex, 
		imagesizey, 
		kernelsizex, 
		kernelsizey
	); // Awful load balance
#endif	
	cudaEventRecord(stop);
	cudaEventSynchronize(stop);
	cudaDeviceSynchronize();

	cudaEventElapsedTime(&milliseconds, start, stop);
	printf("Time for kernel execution: %f ms\n", milliseconds);
//	Check for errors!
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("Error: %s\n", cudaGetErrorString(err));
	cudaMemcpy( pixels, dev_bitmap, imagesizey*imagesizex*3, cudaMemcpyDeviceToHost );
	cudaFree( dev_bitmap );
	cudaFree( dev_input );
	// cudaFree( workspace );
}

// Display images
void Draw()
{
// Dump the whole picture onto the screen.	
	glClearColor( 0.0, 0.0, 0.0, 1.0 );
	glClear( GL_COLOR_BUFFER_BIT );

	if (imagesizey >= imagesizex)
	{ // Not wide - probably square. Original left, result right.
		glRasterPos2f(-1, -1);
		glDrawPixels( imagesizex, imagesizey, GL_RGB, GL_UNSIGNED_BYTE, image );
		glRasterPos2i(0, -1);
		glDrawPixels( imagesizex, imagesizey, GL_RGB, GL_UNSIGNED_BYTE,  pixels);
	}
	else
	{ // Wide image! Original on top, result below.
		glRasterPos2f(-1, -1);
		glDrawPixels( imagesizex, imagesizey, GL_RGB, GL_UNSIGNED_BYTE, pixels );
		glRasterPos2i(-1, 0);
		glDrawPixels( imagesizex, imagesizey, GL_RGB, GL_UNSIGNED_BYTE, image );
	}
	glFlush();
}

// Main program, inits
int main( int argc, char** argv) 
{
	glutInit(&argc, argv);
	glutInitDisplayMode( GLUT_SINGLE | GLUT_RGBA );

	if (argc > 1)
		image = readppm(argv[1], (int *)&imagesizex, (int *)&imagesizey);
	else
		image = readppm((char *)"maskros512.ppm", (int *)&imagesizex, (int *)&imagesizey);

	if (imagesizey >= imagesizex)
		glutInitWindowSize( imagesizex*2, imagesizey );
	else
		glutInitWindowSize( imagesizex, imagesizey*2 );
	glutCreateWindow("Lab 5");
	glutDisplayFunc(Draw);

	ResetMilli();

	computeImages(4,4); // Kernel size 7x7

// You can save the result to a file like this:
//	writeppm("out.ppm", imagesizey, imagesizex, pixels);

	glutMainLoop();
	return 0;
}
