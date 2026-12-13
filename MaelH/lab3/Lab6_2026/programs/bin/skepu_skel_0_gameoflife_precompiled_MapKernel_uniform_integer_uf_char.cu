
__global__ void skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char(char* skepu_output, skepu::Random<2>* random, char min, unsigned long span,  size_t skepu_w2, size_t skepu_w3, size_t skepu_w4, size_t skepu_n, size_t skepu_base, skepu::StrideList<1> skepu_strides)
{
	size_t skepu_i = blockIdx.x * blockDim.x + threadIdx.x;
	size_t skepu_global_prng_id = skepu_i;
	size_t skepu_gridSize = blockDim.x * gridDim.x;
	
	if (skepu_strides[0] < 0) { skepu_output += (-skepu_n + 1) * skepu_strides[0]; }


	while (skepu_i < skepu_n)
	{
		
		
		auto skepu_res = skepu_userfunction_skepu_skel_0skel_uniform_integer_uf_char::CU(skepu::next_stream(random[skepu_global_prng_id]), min, span);
		skepu_output[skepu_i * skepu_strides[0]] = skepu_res;
		skepu_i += skepu_gridSize;
	}
}
