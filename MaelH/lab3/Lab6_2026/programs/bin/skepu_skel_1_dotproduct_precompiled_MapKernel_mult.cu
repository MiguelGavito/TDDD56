
__global__ void skepu_skel_1_dotproduct_precompiled_MapKernel_mult(float* skepu_output, skepu::PRNG::Placeholder,float *a, float *b,  size_t skepu_w2, size_t skepu_w3, size_t skepu_w4, size_t skepu_n, size_t skepu_base, skepu::StrideList<3> skepu_strides)
{
	size_t skepu_i = blockIdx.x * blockDim.x + threadIdx.x;
	size_t skepu_global_prng_id = skepu_i;
	size_t skepu_gridSize = blockDim.x * gridDim.x;
	
	if (skepu_strides[0] < 0) { skepu_output += (-skepu_n + 1) * skepu_strides[0]; }
if (skepu_strides[1] < 0) { a += (-skepu_n + 1) * skepu_strides[1]; }
if (skepu_strides[2] < 0) { b += (-skepu_n + 1) * skepu_strides[2]; }


	while (skepu_i < skepu_n)
	{
		
		
		auto skepu_res = skepu_userfunction_skepu_skel_1dotMap_mult::CU(a[skepu_i * skepu_strides[1]], b[skepu_i * skepu_strides[2]]);
		skepu_output[skepu_i * skepu_strides[0]] = skepu_res;
		skepu_i += skepu_gridSize;
	}
}
