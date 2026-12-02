// Matrix addition , GPU version
// nvcc matrix_gpu.cu -L /usr/local/cuda/lib -lcudart -o matrix_gpu

#include <stdio.h>

const int N = 8192; 
const int blocksize = 32;

__global__
void add_matrix(float *a, float *b, float *c, int N)
{
	int xindex = blockIdx.x * blockDim.x + threadIdx.x;
	int yindex = blockIdx.y * blockDim.y + threadIdx.y;
	if (xindex < N && yindex < N)
	{
		int index = xindex * N + yindex;
		c[index] = a[index] + b[index];
	}
}

__global__
void create_matrix(float *a, float *b, int N)
{
	int xindex = blockIdx.x * blockDim.x + threadIdx.x;
	int yindex = blockIdx.y * blockDim.y + threadIdx.y;

	if (xindex < N && yindex < N)
	{
		int index = xindex + yindex * N;
		a[index] = 10 + xindex;
		b[index] = (float)yindex / N;
	}
}

int main()
{
	// Allocate memory on cpu
	float *a = new float[N*N]; 
	float *b = new float[N*N]; 
	float *c = new float[N*N]; 

	// Allocate memory on gpu
	float * ga;
	float * gb;
	float * gc;

	cudaMalloc((void**)&ga, N*N*sizeof(float));
	cudaMalloc((void**)&gb, N*N*sizeof(float));
	cudaMalloc((void**)&gc, N*N*sizeof(float));

	// Create events to measure time
	float theTime;
	cudaEvent_t myEvent;
	cudaEvent_t laterEvent;

	cudaEventCreate(&myEvent);
	cudaEventCreate(&laterEvent);

	dim3 dimBlock( blocksize, blocksize );
	dim3 dimGrid(
		(N + blocksize - 1) / blocksize, 
		(N + blocksize - 1) / blocksize
	); 

	// Create matrices on gpu
	create_matrix<<<dimGrid, dimBlock>>>(ga, gb, N);
	// Copy matrices from gpu to cpu
	cudaMemcpy(a, ga, N*N*sizeof(float), cudaMemcpyDeviceToHost);
	cudaMemcpy(b, gb, N*N*sizeof(float), cudaMemcpyDeviceToHost);

	// for (int i = 0; i < N; i++)
	// 	for (int j = 0; j < N; j++)
	// 	{
	// 		a[i+j*N] = 10 + i;
	// 		b[i+j*N] = (float)j / N;
	// 	}

	// Copy matrices from cpu to gpu
	cudaMemcpy(ga, a, N*N*sizeof(float), cudaMemcpyHostToDevice);
	cudaMemcpy(gb, b, N*N*sizeof(float), cudaMemcpyHostToDevice);

// Start measuring time
	cudaEventRecord(myEvent, 0);
	
    add_matrix<<<dimGrid, dimBlock>>>(ga,gb,gc,N);

	cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess)
        printf("Error: %s\n", cudaGetErrorString(err));

	cudaEventRecord(laterEvent, 0);

	cudaEventSynchronize(laterEvent);
	// Copy result from gpu to cpu on array c
	cudaMemcpy(c, gc, N*N*sizeof(float), cudaMemcpyDeviceToHost);
	cudaFree(gc);
	cudaFree(ga);
	cudaFree(gb);

	cudaEventElapsedTime(&theTime, myEvent, laterEvent);

	/*
    for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			printf("%0.3f ", c[i+j*N]);
		}
		printf("\n");
	} */
	delete[] a;
	delete[] b;
	delete[] c;

	printf("%0.5f ms\n", theTime);
	cudaEventDestroy(myEvent);
	cudaEventDestroy(laterEvent);
    
	cudaError_t error = cudaGetLastError();
	if (error != cudaSuccess)
	{
		printf("CUDA error: %s\n", cudaGetErrorString(error));
		return EXIT_FAILURE;
	}
	error = cudaDeviceSynchronize();
	if (error != cudaSuccess)
	{
		printf("CUDA error: %s\n", cudaGetErrorString(error));
		return EXIT_FAILURE;
	}
    return EXIT_SUCCESS;
}
