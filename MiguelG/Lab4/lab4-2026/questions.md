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

QUESTION: What block size seems like a good choice? Compared to what?

QUESTION: Write down your data size, block size and timing data for the best GPU performance you can get.