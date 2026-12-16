
__global__ void skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D_conv_cuda_2D_kernel(char* skepu_output, skepu::PRNG::Placeholder,char *skepu_input, struct skepu::Mat<char> updateRules, 
	const size_t skepu_in_rows, const size_t skepu_in_cols,
	const size_t skepu_out_rows, const size_t skepu_out_cols,
	size_t skepu_overlap_y, size_t skepu_overlap_x,
   size_t skepu_stride_y, size_t skepu_stride_x,
	size_t skepu_in_pitch, size_t skepu_out_pitch,
	const size_t skepu_sharedRows, const size_t skepu_sharedCols,
	int skepu_is_pool, skepu::Edge skepu_edge, char skepu_pad, int skepu_parity
)
{
  extern __shared__ char sdata_skepu_skel_1[];
	size_t skepu_xx = blockIdx.x * blockDim.x * skepu_stride_x;
	size_t skepu_yy = blockIdx.y * blockDim.y * skepu_stride_y;

	size_t skepu_x = skepu_xx/skepu_stride_x + threadIdx.x;
	size_t skepu_y = skepu_yy/skepu_stride_y + threadIdx.y;

    if (skepu_is_pool)
        if ((skepu_overlap_x == 0 || skepu_overlap_x <= skepu_stride_x) &&
            (skepu_overlap_y == 0 || skepu_overlap_y <= skepu_stride_y))
        {
            if (skepu_x < skepu_out_cols && skepu_y < skepu_out_rows)
            {
                
                size_t skepu_global_prng_id = skepu_y * skepu_out_cols + skepu_x;
                auto skepu_res = skepu_userfunction_skepu_skel_1update_automaton2D::CU({(int)skepu_overlap_y, (int)skepu_overlap_x, skepu_sharedCols, &sdata_skepu_skel_1[(threadIdx.y * skepu_stride_y + skepu_overlap_y) * skepu_sharedCols + (threadIdx.x * skepu_stride_x + skepu_overlap_x)]}, updateRules);
        
                size_t skepu_i = skepu_global_prng_id;
                skepu_output[skepu_i] = skepu_res;
            }
            return;
        }
	
	// the centre of an element of the output is at (index + (input - output) / 2) * stride in the input, as on the host backends
	long skepu_offset_x = skepu_is_pool ? 0 : (long)skepu_overlap_x - ((long)skepu_in_cols - (long)skepu_out_cols) / 2 * (long)skepu_stride_x;
	long skepu_offset_y = skepu_is_pool ? 0 : (long)skepu_overlap_y - ((long)skepu_in_rows - (long)skepu_out_rows) / 2 * (long)skepu_stride_y;

	
	// every thread of a block takes part in the tile load; a pool grid may overhang the output. With strides the tile of the last block is larger than the
	// threads that have elements to compute and the halo, so all load.
	if (skepu_is_pool || skepu_stride_x > 1 || skepu_stride_y > 1 || (skepu_x < skepu_out_cols + skepu_overlap_x * 2 && skepu_y < skepu_out_rows + skepu_overlap_y * 2))
	{
		size_t skepu_shared_x = threadIdx.x;
		size_t skepu_shared_y = threadIdx.y;
		while (skepu_shared_y < skepu_sharedRows)
		{
			while (skepu_shared_x < skepu_sharedCols)
			{
				size_t skepu_sharedIdx = skepu_shared_y * skepu_sharedCols + skepu_shared_x;
				int skepu_global_x = (int)((long)skepu_xx + (long)skepu_shared_x - skepu_offset_x);
				int skepu_global_y = (int)((long)skepu_yy + (long)skepu_shared_y - skepu_offset_y);
				
				if ((skepu_global_y >= 0 && skepu_global_y < skepu_in_rows) && (skepu_global_x >= 0 && skepu_global_x < skepu_in_cols))
					sdata_skepu_skel_1[skepu_sharedIdx] = skepu_input[skepu_global_y * skepu_in_cols + skepu_global_x];
				else
				{
					if (skepu_edge == skepu::Edge::Pad)
						sdata_skepu_skel_1[skepu_sharedIdx] = skepu_pad;
					else if (skepu_edge == skepu::Edge::Duplicate)
					{
						sdata_skepu_skel_1[skepu_sharedIdx] = skepu_input[
							skepu::cuda::clamp(skepu_global_y, 0, (int)skepu_in_rows - 1) * skepu_in_cols +
							skepu::cuda::clamp(skepu_global_x, 0, (int)skepu_in_cols - 1)];
					}
					else if (skepu_edge == skepu::Edge::Cyclic)
					{
						sdata_skepu_skel_1[skepu_sharedIdx] = skepu_input[
							((skepu_global_y % (long)skepu_in_rows + (long)skepu_in_rows) % (long)skepu_in_rows) * skepu_in_cols +
							((skepu_global_x % (long)skepu_in_cols + (long)skepu_in_cols) % (long)skepu_in_cols)];
					}
				}
				
				skepu_shared_x += blockDim.x;
			}
			skepu_shared_x  = threadIdx.x;
			skepu_shared_y += blockDim.y;
		}
	}

	__syncthreads();
	
	auto skepu_updateRules_base = updateRules.data;


	// Mirror mode (the edge mode None and an input of the size of the output): only the interior of the output is computed, the
	// elements near the edges keep their values
	const bool skepu_mirror = !skepu_is_pool && skepu_edge == skepu::Edge::None && skepu_out_rows == skepu_in_rows && skepu_out_cols == skepu_in_cols;
	// (update modes: skepu_parity is -1 for all the elements, else the parity of the sum of the indices of the elements to compute)
	if (skepu_x < skepu_out_cols && skepu_y < skepu_out_rows && (skepu_parity < 0 || (int)((skepu_x + skepu_y) & 1) == skepu_parity)
		&& (!skepu_mirror || (skepu_x >= skepu_overlap_x && skepu_x + skepu_overlap_x < skepu_out_cols && skepu_y >= skepu_overlap_y && skepu_y + skepu_overlap_y < skepu_out_rows)))
	{
		size_t skepu_i = skepu_y * skepu_out_cols + skepu_x;
		// (in mirror mode the computed elements are numbered one after the other)
		size_t skepu_global_prng_id = skepu_mirror ? (skepu_y - skepu_overlap_y) * (skepu_out_cols - 2 * skepu_overlap_x) + (skepu_x - skepu_overlap_x) : skepu_i;
		
		
		auto skepu_res = skepu_userfunction_skepu_skel_1update_automaton2D::CU({(int)skepu_overlap_y, (int)skepu_overlap_x, skepu_sharedCols, &sdata_skepu_skel_1[(threadIdx.y * skepu_stride_y + skepu_overlap_y) * skepu_sharedCols + (threadIdx.x * skepu_stride_x + skepu_overlap_x)]}, updateRules);
		skepu_output[skepu_i] = skepu_res;
	}
}
