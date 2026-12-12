
__global__ void skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU(Pixel* skepu_output, skepu::PRNG::Placeholder,struct Pixel *skepu_input, struct skepu::Vec<float> stencil, 
	struct Pixel* wrap, size_t n,
	size_t out_offset, size_t out_numelements,
	skepu::Edge edgeMode, struct Pixel pad, size_t overlap, int skepu_parity, int skepu_mirror
)
{
	extern __shared__ struct Pixel sdata_skepu_skel_2[];
	const size_t skepu_tid = threadIdx.x;

	// The output is cut into tiles of blockDim.x elements. A block loads the elements of its tile and the overlap on both sides, applying the
	// edge mode, then computes the tile. Mirror mode (the edge mode None with an input of the size of the output): the halo is loaded as for
	// Duplicate and only the elements that have the whole overlap in the input are computed. With the edge mode None the output is
	// shorter than the input, by the overlap on each side.
	const bool none = edgeMode == skepu::Edge::None && !skepu_mirror;
	const size_t shift = none ? overlap : 0;
	const size_t shared_size = blockDim.x + 2 * overlap;

	for (size_t skepu_tile = blockIdx.x * blockDim.x; skepu_tile < out_numelements; skepu_tile += (size_t)gridDim.x * blockDim.x)
	{
		const long skepu_base = (long)(skepu_tile + out_offset + shift) - (long)overlap;

		for (size_t k = skepu_tid; k < shared_size; k += blockDim.x)
		{
			long p = skepu_base + (long)k;
			struct Pixel value;
			if (p >= 0 && p < (long)n)
				value = skepu_input[p];
			else if (edgeMode == skepu::Edge::Pad)
				value = pad;
			else if (edgeMode == skepu::Edge::Cyclic)
				value = (p < 0) ? wrap[p + (long)overlap] : (size_t)p - n < overlap ? wrap[overlap + (size_t)p - n] : pad; // (the tile can reach past the wrap array)
			else
				value = skepu_input[(p < 0) ? 0 : n - 1]; // (Duplicate, mirror mode; the edge mode None only outside of the tile that is computed)
			sdata_skepu_skel_2[k] = value;
		}

		__syncthreads();

		const size_t skepu_j = skepu_tile + skepu_tid;
		const size_t skepu_center = skepu_j + out_offset + shift;
		if (skepu_j < out_numelements && (!skepu_mirror || (skepu_center >= overlap && skepu_center + overlap < n))
			&& (skepu_parity < 0 || (int)(skepu_j & 1) == skepu_parity))
		{
			size_t skepu_i = skepu_j;
			// (the number of an element is its position in the output; in mirror mode the computed elements are numbered one after the other)
			const size_t skepu_global_prng_id = skepu_mirror ? skepu_center - overlap : skepu_j;
			
			
			auto skepu_res = skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel::CU({(int)overlap, 1, &sdata_skepu_skel_2[skepu_tid + overlap]}, stencil);
			skepu_output[skepu_i] = skepu_res;
		}

		__syncthreads();
	}
}

__global__ void skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Row(Pixel* skepu_output, skepu::PRNG::Placeholder,struct Pixel *skepu_input, struct skepu::Vec<float> stencil, 
	struct Pixel* wrap, size_t n, size_t out_offset, size_t out_numelements,
	skepu::Edge edgeMode, struct Pixel pad, size_t overlap, size_t blocksPerRow, size_t rowWidth, int skepu_parity, int skepu_mirror
)
{
	extern __shared__ struct Pixel sdata_skepu_skel_2[];
	const size_t skepu_tid = threadIdx.x;

	// Every row is cut into tiles of blockDim.x output elements. A block loads the elements of its tile and the overlap on both sides,
	// applying the edge mode (the wrap array is not needed), then computes the tile. Mirror mode: see the vector kernel.
	const size_t numRows = n / rowWidth;
	const bool none = edgeMode == skepu::Edge::None && !skepu_mirror;
	const size_t out_rowWidth = none ? rowWidth - overlap * 2 : rowWidth;
	const size_t shared_size = blockDim.x + 2 * overlap;

	for (size_t skepu_work = blockIdx.x; skepu_work < numRows * blocksPerRow; skepu_work += gridDim.x)
	{
		const size_t skepu_row = skepu_work / blocksPerRow;
		const size_t skepu_tile = (skepu_work % blocksPerRow) * blockDim.x;
		const long skepu_base = (long)skepu_tile + (none ? (long)overlap : 0L) - (long)overlap;

		for (size_t k = skepu_tid; k < shared_size; k += blockDim.x)
		{
			long p = skepu_base + (long)k;
			if (p < 0 || p >= (long)rowWidth)
			{
				if (edgeMode == skepu::Edge::Cyclic) p = ((p % (long)rowWidth) + (long)rowWidth) % (long)rowWidth;
				else if (edgeMode == skepu::Edge::Pad) p = -1;
				else p = (p < 0) ? 0 : (long)rowWidth - 1; // (Duplicate, mirror mode; the edge mode None only outside of the tile that is computed)
			}
			sdata_skepu_skel_2[k] = (p < 0) ? pad : skepu_input[skepu_row * rowWidth + p];
		}

		__syncthreads();

		const size_t skepu_col = skepu_tile + skepu_tid;
		if (skepu_col < out_rowWidth && (!skepu_mirror || (skepu_col >= overlap && skepu_col + overlap < rowWidth))
			&& (skepu_parity < 0 || (int)(skepu_col & 1) == skepu_parity))
		{
			size_t skepu_i = skepu_col;
			
			
			skepu_i = skepu_row * out_rowWidth + skepu_col;
			const size_t skepu_global_prng_id = skepu_mirror ? skepu_row * (rowWidth - 2 * overlap) + skepu_col - overlap : skepu_i;
			auto skepu_res = skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel::CU({(int)overlap, 1, &sdata_skepu_skel_2[skepu_tid + overlap]}, stencil);
			skepu_output[skepu_i] = skepu_res;
		}

		__syncthreads();
	}
}

__global__ void skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_Col(Pixel* skepu_output, skepu::PRNG::Placeholder,struct Pixel *skepu_input, struct skepu::Vec<float> stencil, 
	struct Pixel* wrap, size_t n, size_t out_offset, size_t out_numelements,
	skepu::Edge edgeMode, struct Pixel pad, size_t overlap, size_t blocksPerCol, size_t rowWidth, size_t colWidth, int skepu_parity, int skepu_mirror
)
{
	extern __shared__ struct Pixel sdata_skepu_skel_2[];
	const size_t skepu_tid = threadIdx.x;

	// Every column (rowWidth is the number of columns) is cut into tiles of blockDim.x output elements, as in the row-wise kernel.
	const bool none = edgeMode == skepu::Edge::None && !skepu_mirror;
	const size_t out_colWidth = none ? colWidth - overlap * 2 : colWidth;
	const size_t shared_size = blockDim.x + 2 * overlap;

	for (size_t skepu_work = blockIdx.x; skepu_work < rowWidth * blocksPerCol; skepu_work += gridDim.x)
	{
		const size_t skepu_col = skepu_work / blocksPerCol;
		const size_t skepu_tile = (skepu_work % blocksPerCol) * blockDim.x;
		const long skepu_base = (long)skepu_tile + (none ? (long)overlap : 0L) - (long)overlap;

		for (size_t k = skepu_tid; k < shared_size; k += blockDim.x)
		{
			long p = skepu_base + (long)k;
			if (p < 0 || p >= (long)colWidth)
			{
				if (edgeMode == skepu::Edge::Cyclic) p = ((p % (long)colWidth) + (long)colWidth) % (long)colWidth;
				else if (edgeMode == skepu::Edge::Pad) p = -1;
				else p = (p < 0) ? 0 : (long)colWidth - 1; // (Duplicate, mirror mode; the edge mode None only outside of the tile that is computed)
			}
			sdata_skepu_skel_2[k] = (p < 0) ? pad : skepu_input[(size_t)p * rowWidth + skepu_col];
		}

		__syncthreads();

		const size_t skepu_orow = skepu_tile + skepu_tid;
		if (skepu_orow < out_colWidth && (!skepu_mirror || (skepu_orow >= overlap && skepu_orow + overlap < colWidth))
			&& (skepu_parity < 0 || (int)(skepu_orow & 1) == skepu_parity))
		{
			size_t skepu_i = skepu_orow;
			
			
			skepu_i = skepu_orow * rowWidth + skepu_col;
			// (the numbers of the elements of the output go down the columns, one column after the other)
			const size_t skepu_global_prng_id = skepu_mirror ? skepu_col * (colWidth - 2 * overlap) + skepu_orow - overlap : skepu_col * out_colWidth + skepu_orow;
			auto skepu_res = skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel::CU({(int)overlap, 1, &sdata_skepu_skel_2[skepu_tid + overlap]}, stencil);
			skepu_output[skepu_i] = skepu_res;
		}

		__syncthreads();
	}
}

__global__ void skepu_skel_2_average_precompiled_Overlap1DKernel_gaussian_kernel_MapOverlapKernel_CU_Matrix_ColMulti(Pixel* skepu_output, skepu::PRNG::Placeholder,struct Pixel *skepu_input, struct skepu::Vec<float> stencil, 
	struct Pixel* wrap, size_t n, size_t in_offset, size_t out_numelements,
	skepu::Edge edgeMode, int deviceType, struct Pixel pad, size_t overlap, size_t blocksPerCol, size_t rowWidth, size_t colWidth
)
{
   extern __shared__ struct Pixel sdata_skepu_skel_2[];

   size_t skepu_tid = threadIdx.x;
   size_t skepu_i = blockIdx.x * blockDim.x + skepu_tid;
 	 size_t skepu_global_prng_id = blockIdx.x * blockDim.x + threadIdx.x;

   size_t tmp= (blockIdx.x % blocksPerCol);
   size_t tmp2= (blockIdx.x / blocksPerCol);

   size_t arrInd = (threadIdx.x + tmp*blockDim.x)*rowWidth + tmp2; //((blockIdx.x)/blocksPerCol);

   if (edgeMode == skepu::Edge::Pad || edgeMode == skepu::Edge::None)
   {
      sdata_skepu_skel_2[overlap+skepu_tid] = (skepu_i < n) ? skepu_input[arrInd+in_offset] : pad; // in_offset

      if (deviceType == -1) // first device, i.e. in_offset=0
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = (tmp==0) ? pad : skepu_input[(arrInd-(overlap*rowWidth))];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 0) // middle device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 1) // last device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = (blockIdx.x != gridDim.x-1 && (arrInd+in_offset+(overlap*rowWidth)) < n && (tmp!=(blocksPerCol-1))) ? skepu_input[(arrInd+in_offset+(overlap*rowWidth))] : pad;
         }
      }
   }
   else if (edgeMode == skepu::Edge::Cyclic)
   {
      sdata_skepu_skel_2[overlap+skepu_tid] = (skepu_i < n) ? skepu_input[arrInd+in_offset] : ((skepu_i-n < overlap) ? wrap[(skepu_i-n)+ (overlap * tmp2)] : pad);

      if (deviceType == -1) // first device, i.e. in_offset=0
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = (tmp==0) ? wrap[skepu_tid+(overlap * tmp2)] : skepu_input[(arrInd-(overlap*rowWidth))];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 0) // middle device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 1) // last device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = (blockIdx.x != gridDim.x-1 && (arrInd+(overlap*rowWidth)) < n && (tmp!=(blocksPerCol-1))) ? skepu_input[(arrInd+in_offset+(overlap*rowWidth))] : wrap[(overlap * tmp2)+(skepu_tid+overlap-blockDim.x)];
         }
      }
   }
   else if (edgeMode == skepu::Edge::Duplicate)
   {
      sdata_skepu_skel_2[overlap+skepu_tid] = (skepu_i < n) ? skepu_input[arrInd+in_offset] : skepu_input[n+in_offset-1];

      if (deviceType == -1) // first device, i.e. in_offset=0
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = (tmp==0) ? skepu_input[tmp2] : skepu_input[(arrInd-(overlap*rowWidth))];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 0) // middle device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = skepu_input[(arrInd+in_offset+(overlap*rowWidth))];
         }
      }
      else if (deviceType == 1) // last device
      {
         if (skepu_tid < overlap)
         {
            sdata_skepu_skel_2[skepu_tid] = skepu_input[arrInd];
         }

         if (skepu_tid >= (blockDim.x-overlap))
         {
            sdata_skepu_skel_2[skepu_tid+2*overlap] = (blockIdx.x != gridDim.x-1 && (arrInd+in_offset+(overlap*rowWidth)) < n && (tmp!=(blocksPerCol-1))) ? skepu_input[(arrInd+in_offset+(overlap*rowWidth))] : skepu_input[tmp2+in_offset+(colWidth-1)*rowWidth];
         }
      }
   }

   __syncthreads();

	// Compute and store data
	if ( arrInd < out_numelements )
	{
        //	skepu_output[arrInd] = skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel::CU({(int)overlap, 1, &sdata_skepu_skel_2[skepu_tid + overlap]}, stencil);
		size_t skepu_i = arrInd;
		const size_t saved_skepu_i = skepu_i;
		skepu_i = skepu_i / rowWidth;
        
		
		skepu_i = saved_skepu_i;
		auto skepu_res = skepu_userfunction_skepu_skel_2gaussian_gaussian_kernel::CU({(int)overlap, 1, &sdata_skepu_skel_2[skepu_tid + overlap]}, stencil);
		skepu_output[skepu_i] = skepu_res;
	}
}
