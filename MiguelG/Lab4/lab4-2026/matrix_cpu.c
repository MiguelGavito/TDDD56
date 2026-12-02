// Matrix addition, CPU version
// gcc matrix_cpu.c -o matrix_cpu -std=c99
#include <time.h>
#include <stdio.h>

void add_matrix(float *a, float *b, float *c, int N)
{
	int index;
	
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
		{
			index = i + j*N;
			c[index] = a[index] + b[index];
		} 
}

int main()
{
	const int N = 8192;

	float *a = new float[N*N];
	float *b = new float[N*N];
	float *c = new float[N*N];

	clock_t start, end;
	double cpu_time_used;


	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
		{
			a[i+j*N] = 10 + i;
			b[i+j*N] = (float)j / N;
		}
	
	start = clock();

	add_matrix(a, b, c, N);
	
	end = clock();
	cpu_time_used = ((double) ((end - start)) / CLOCKS_PER_SEC)*1000;

	/*
	for (int i = 0; i < N; i++)
	{
		for (int j = 0; j < N; j++)
		{
			printf("%0.2f ", c[i+j*N]);
		}
		printf("\n");
	} */
	printf("CPU time used: %.3f ms\n", cpu_time_used);
	delete[] a;
	delete[] b;
	delete[] c;
	return 0;
}