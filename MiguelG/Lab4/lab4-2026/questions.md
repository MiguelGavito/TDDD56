QUESTION: How many cores will simple.cu use, max, as written? How many SMs?
1 sm
at max 16 cores can work

QUESTION: What was the problem and how did you fix it?

the problem was that all threads were doing the add at the same time, we solved it using atomicAdd

How do you calculate the index in the array, using 2-dimensional blocks?
	int xindex = blockIdx.x * blockDim.x + threadIdx.x;
	int yindex = blockIdx.y * blockDim.y + threadIdx.y;

	if (xindex < N && yindex < N)
	{
		int index = xindex + yindex * N;
		c[index] = a[index] + b[index];
	}

What happens if you use too many threads per block?
with too many threads per block i get an error and all the output are 0. with the cudaGetLastError() i get that is an invalid argument.

QUESTION: At what data size is the GPU faster than the CPU?
With input larger than 16 * 16.

QUESTION: What block size seems like a good choice? Compared to what?
For input size 1024 * 1024, the faster computations were with block size 16 * 16 compared to closest power of two: 8 and 32.

QUESTION: Write down your data size, block size and timing data for the best GPU performance you can get.
For data size 8192 * 8192
16 blocksize : 3.33 ms
32 blocksize : 3.15 ms
8 blocksize : 3.17 ms

CPU : 2203 ms

Part c)

For data size 8192 * 8192, we now have calculation times around 5.45 ms compared to the 3.15 ms with good coalescing.


### Part 3

Q1. We made the mandelbrot function run on GPU, processing one pixel by thread. It doesn't return a value to computeFractal but instead process the pixel directly.

Q2. The number of block (grid size) is computed based on the size of the image and the block size (fixed at 8).

Q3. We needed to add the modifier \_\_device__ to every method.

Q4. We could compute at max iteration number in 3us while CPU takes a few seconds. 18773808 us

Q5. The use of double precision made the computation slower than with float precision.

Q6. Load balancing is not a problem here because each thread is processing a single independant pixel .