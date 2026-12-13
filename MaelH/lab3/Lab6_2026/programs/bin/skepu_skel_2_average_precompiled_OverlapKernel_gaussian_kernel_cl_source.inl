
class CLWrapperClass_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel
{
public:

	enum
	{
		KERNEL_VECTOR = 0,
		KERNEL_MATRIX_ROW,
		KERNEL_MATRIX_COL,
		KERNEL_MATRIX_COL_MULTI,
		KERNEL_COUNT
	};

	static cl_kernel kernels(size_t deviceID, size_t kerneltype, cl_kernel *newkernel = nullptr)
	{
		static cl_kernel arr[8][KERNEL_COUNT]; // Hard-coded maximum
		if (newkernel)
		{
			arr[deviceID][kerneltype] = *newkernel;
			return nullptr;
		}
		else return arr[deviceID][kerneltype];
	}

	static void initialize()
	{
		static bool initialized = false;
		if (initialized)
			return;

		std::string source = skepu::backend::cl_helpers::replaceSizeT(R"###(
#define SKEPU_USING_BACKEND_CL 1

// No fused multiply-add: some OpenCL compilers (NVIDIA) contract a * b + c by default, which gives other results than the host
#pragma OPENCL FP_CONTRACT OFF

typedef struct{
	size_t i;
} index1_t;

typedef struct {
	size_t row;
	size_t col;
} index2_t;

typedef struct {
	size_t i;
	size_t j;
	size_t k;
} index3_t;

typedef struct {
	size_t i;
	size_t j;
	size_t k;
	size_t l;
} index4_t;

static size_t get_device_id()
{
	return SKEPU_INTERNAL_DEVICE_ID;
}

#define VARIANT_OPENCL(block) block
#define VARIANT_CPU(block)
#define VARIANT_OPENMP(block)
#define VARIANT_CUDA(block)

// Size of basic integer types defined in OpenCL standard.
// Emulate stdint.h based on this.
typedef uchar    uint8_t;
typedef ushort   uint16_t;
typedef uint     uint32_t;
typedef ulong    uint64_t;

typedef char     int8_t;
typedef short    int16_t;
typedef int      int32_t;
typedef long     int64_t;

enum {
	SKEPU_EDGE_NONE = 0,
	SKEPU_EDGE_CYCLIC = 1,
	SKEPU_EDGE_DUPLICATE = 2,
	SKEPU_EDGE_PAD = 3,
	SKEPU_EDGE_MIRROR = 4, // (the edge mode None with an input of the size of the output, "mirror mode": the interior of the output is computed; the halo is loaded as for Duplicate)
};

#define SKEPU_BLAS_STRIDE_TYPE_UF int
#define SKEPU_BLAS_SIZE_TYPE_UF size_t



typedef struct {
	float re;
	float im;
} skepu_complex_float;

float complex_float_real(skepu_complex_float z)
{
	return z.re;
}

float complex_float_imag(skepu_complex_float z)
{
	return z.im;
}

// ADD

skepu_complex_float complex_float_add(skepu_complex_float lhs, skepu_complex_float rhs)
{
	skepu_complex_float res = { .re = lhs.re + rhs.re, .im = lhs.im + rhs.im };
	return res;
}

skepu_complex_float complex_float_addr(skepu_complex_float lhs, float rhs)
{
	skepu_complex_float res = { .re = lhs.re + rhs, .im = lhs.im };
	return res;
}

skepu_complex_float complex_float_addr2(float lhs, skepu_complex_float rhs)
{
	skepu_complex_float res = { .re = rhs.re + lhs, .im = rhs.im };
	return res;
}

// SUB

skepu_complex_float complex_float_sub(skepu_complex_float lhs, skepu_complex_float rhs)
{
	skepu_complex_float res = { .re = lhs.re - lhs.re, .im = lhs.im - rhs.im };
	return res;
}

skepu_complex_float complex_float_subr(skepu_complex_float lhs, float rhs)
{
	skepu_complex_float res = { .re = lhs.re - rhs, .im = lhs.im };
	return res;
}

skepu_complex_float complex_float_subr2(float lhs, skepu_complex_float rhs)
{
	skepu_complex_float res = { .re = lhs - rhs.re, .im = -rhs.im };
	return res;
}

// MUL






typedef struct {
	double re;
	double im;
} skepu_complex_double;

double complex_double_real(skepu_complex_double z)
{
	return z.re;
}

double complex_double_imag(skepu_complex_double z)
{
	return z.im;
}

// ADD

skepu_complex_double complex_double_add(skepu_complex_double lhs, skepu_complex_double rhs)
{
	skepu_complex_double res = { .re = lhs.re + rhs.re, .im = lhs.im + rhs.im };
	return res;
}

skepu_complex_double complex_double_addr(skepu_complex_double lhs, double rhs)
{
	skepu_complex_double res = { .re = lhs.re + rhs, .im = lhs.im };
	return res;
}

skepu_complex_double complex_double_addr2(double lhs, skepu_complex_double rhs)
{
	skepu_complex_double res = { .re = rhs.re + lhs, .im = rhs.im };
	return res;
}

// SUB

skepu_complex_double complex_double_sub(skepu_complex_double lhs, skepu_complex_double rhs)
{
	skepu_complex_double res = { .re = lhs.re - lhs.re, .im = lhs.im - rhs.im };
	return res;
}

skepu_complex_double complex_double_subr(skepu_complex_double lhs, double rhs)
{
	skepu_complex_double res = { .re = lhs.re - rhs, .im = lhs.im };
	return res;
}

skepu_complex_double complex_double_subr2(double lhs, skepu_complex_double rhs)
{
	skepu_complex_double res = { .re = lhs - rhs.re, .im = -rhs.im };
	return res;
}

// MUL





typedef struct Pixel { unsigned char r; unsigned char g; unsigned char b; } Pixel;

typedef struct {
	__local Pixel *data;
	int oi;
	size_t stride;
} skepu_region1d_Pixel;

static Pixel skepu_region_access_1d_Pixel(skepu_region1d_Pixel r, int i)
{ return r.data[i * r.stride]; }

typedef struct {
	__global float *data;
	size_t size;
} skepu_vec_proxy_float;
float skepu_vec_proxy_access_float(skepu_vec_proxy_float v, size_t i)
{ return v.data[i]; }
static Pixel gaussian_kernel(skepu_region1d_Pixel m, skepu_vec_proxy_float stencil)
{
	// your code here
	float r = 0, g = 0, b = 0;
	float divby = 0;
	for (int x = -m.oi; x <= m.oi; ++x)
	{
		Pixel p = skepu_region_access_1d_Pixel(m,x);
		float w = stencil.data[x + m.oi];
		r += p.r * w;
		g += p.g * w;
		b += p.b * w;
		divby += w;
	}
	float scaling = 1 / divby;
	Pixel res;
	res.r = r * scaling;
	res.g = g * scaling;
	res.b = b * scaling;
	return res;
}


__kernel void skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_Vector( __global Pixel* skepu_output, __global Pixel* m, __global float *skepu_container_stencil, size_t skepu_size_stencil, 
	__global Pixel* skepu_wrap, size_t skepu_n, size_t skepu_overlap, size_t out_offset,
	size_t out_numelements, int skepu_poly, Pixel skepu_pad, size_t skepu_index_origin, int skepu_parity, __local Pixel* sdata
)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_Vector
	skepu_size_stencil = SKEPU_ARG_3;
	skepu_n = SKEPU_ARG_5;
	skepu_overlap = SKEPU_ARG_6;
	out_offset = SKEPU_ARG_7;
	out_numelements = SKEPU_ARG_8;
	skepu_poly = SKEPU_ARG_9;
	skepu_index_origin = SKEPU_ARG_11;
	skepu_parity = SKEPU_ARG_12;
#endif

	size_t skepu_global_prng_id = get_global_id(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_i = get_group_id(0) * get_local_size(0) + get_local_id(0);
	skepu_vec_proxy_float stencil = { .data = skepu_container_stencil, .size = skepu_size_stencil };
skepu_region1d_Pixel skepu_region = { .data = &sdata[skepu_tid+skepu_overlap], .oi = skepu_overlap, .stride = 1 };

	
	// cyclic element k: from the wrap buffer (the skepu_overlap elements before the input, then those after it), else from the input
#define SKEPU_WRAPPED(k) (skepu_wrap ? skepu_wrap[k] : m[(((long)(k) - (long)skepu_overlap) % (long)skepu_n + (long)skepu_n) % (long)skepu_n])

	// The tile holds the elements [block * size - overlap, block * size + size + overlap) of the input (with the edge mode None, [block * size, block * size + size + 2 * overlap):
	// the region of an output element begins at the element of its index). The threads load the tile in turns, so that the overlap is not limited by the block.
	for (size_t skepu_s = skepu_tid; skepu_s < get_local_size(0) + 2 * skepu_overlap; skepu_s += get_local_size(0))
	{
		if (skepu_poly == SKEPU_EDGE_NONE)
		{
			const size_t skepu_g = get_group_id(0) * get_local_size(0) + skepu_s;
			if (skepu_g < skepu_n)
				sdata[skepu_s] = m[skepu_g];
		}
		else
		{
			const long skepu_g = (long)(get_group_id(0) * get_local_size(0) + skepu_s) - (long)skepu_overlap;
			if (skepu_g >= 0 && skepu_g < (long)skepu_n)
				sdata[skepu_s] = m[skepu_g];
			else if (skepu_poly == SKEPU_EDGE_PAD)
				sdata[skepu_s] = skepu_pad;
			else if (skepu_poly == SKEPU_EDGE_CYCLIC)
			{
				if (skepu_g < 0)
					sdata[skepu_s] = SKEPU_WRAPPED(skepu_g + skepu_overlap);
				else
					sdata[skepu_s] = ((size_t)skepu_g - skepu_n < skepu_overlap) ? SKEPU_WRAPPED(skepu_overlap + (size_t)skepu_g - skepu_n) : skepu_pad;
			}
			else
				sdata[skepu_s] = m[skepu_g < 0 ? 0 : skepu_n - 1];
		}
	}

#undef SKEPU_WRAPPED

	barrier(CLK_LOCAL_MEM_FENCE);

	// (mirror mode: only the elements that have the whole overlap in the input are computed; they are numbered one after the other)
	// (update modes: skepu_parity is -1 for all the elements, else the parity of the index of the elements to compute)
	if (skepu_i >= out_offset && skepu_i < out_offset + out_numelements && (skepu_parity < 0 || (int)((skepu_i - out_offset) & 1) == skepu_parity) && (skepu_poly != SKEPU_EDGE_MIRROR || (skepu_i >= skepu_overlap && skepu_i + skepu_overlap < skepu_n)))
	{
		skepu_i = skepu_i - out_offset;
		// (the number of an element: its position in the part that this launch computes; mirror mode with one device: the computed elements are numbered one after the other)
		skepu_global_prng_id = (skepu_poly == SKEPU_EDGE_MIRROR) ? skepu_i - skepu_overlap : skepu_i;
		const size_t skepu_base = skepu_index_origin;
		
		
#if !0
		skepu_output[skepu_i] = gaussian_kernel(skepu_region, stencil);
#else
		skepu_multiple skepu_out_temp = gaussian_kernel(skepu_region, stencil);
		
#endif
	}
}

__kernel void skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatRowWise( __global Pixel* skepu_output, __global Pixel* m, __global float *skepu_container_stencil, size_t skepu_size_stencil, 
	__global Pixel* skepu_wrap, size_t skepu_n, size_t skepu_overlap, size_t out_offset, size_t out_numelements,
	int skepu_poly, Pixel skepu_pad, size_t blocksPerRow, size_t rowWidth, int skepu_parity, __local Pixel* sdata
)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatRowWise
	skepu_size_stencil = SKEPU_ARG_3;
	skepu_n = SKEPU_ARG_5;
	skepu_overlap = SKEPU_ARG_6;
	out_offset = SKEPU_ARG_7;
	out_numelements = SKEPU_ARG_8;
	skepu_poly = SKEPU_ARG_9;
	blocksPerRow = SKEPU_ARG_11;
	rowWidth = SKEPU_ARG_12;
	skepu_parity = SKEPU_ARG_13;
#endif

	size_t skepu_global_prng_id = get_global_id(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_i = get_group_id(0) * get_local_size(0) + get_local_id(0);
	size_t wrapIndex = 2 * skepu_overlap * (int)(get_group_id(0) / blocksPerRow);
	size_t skepu_tmp  = (get_group_id(0) % blocksPerRow);
	size_t skepu_tmp2 = (get_group_id(0) / blocksPerRow);
	size_t out_rowWidth = skepu_poly == SKEPU_EDGE_NONE ? rowWidth - skepu_overlap * 2 : rowWidth;
	skepu_vec_proxy_float stencil = { .data = skepu_container_stencil, .size = skepu_size_stencil };
skepu_region1d_Pixel skepu_region = { .data = &sdata[skepu_tid+skepu_overlap], .oi = skepu_overlap, .stride = 1 };

	
	// The tile holds the elements [block * size - overlap, block * size + size + overlap) of the line, with the edge handling applied (mirror mode
	// and the edge mode None compute no element whose region leaves the line). The threads load it in turns: the overlap can exceed the block and the
	// line. A cyclic element beyond the line comes from the wrap buffer (the elements before the line, then those after it) if there is one.
	for (size_t skepu_s = skepu_tid; skepu_s < get_local_size(0) + 2 * skepu_overlap; skepu_s += get_local_size(0))
	{
		long skepu_g = (long)(skepu_tmp * get_local_size(0) + skepu_s) - (long)skepu_overlap;
		const bool skepu_inside = skepu_g >= 0 && skepu_g < (long)rowWidth;
		if (!skepu_inside && skepu_poly == SKEPU_EDGE_PAD)
			sdata[skepu_s] = skepu_pad;
		else if (!skepu_inside && skepu_poly == SKEPU_EDGE_CYCLIC && skepu_wrap)
			sdata[skepu_s] = skepu_wrap[wrapIndex + (size_t)(skepu_g < 0 ? skepu_g + (long)skepu_overlap : skepu_g - (long)rowWidth + (long)skepu_overlap)];
		else
		{
			if (!skepu_inside && skepu_poly == SKEPU_EDGE_CYCLIC)
				skepu_g = (skepu_g % (long)rowWidth + (long)rowWidth) % (long)rowWidth;
			else if (!skepu_inside)
				skepu_g = skepu_g < 0 ? 0 : (long)rowWidth - 1;
			sdata[skepu_s] = m[skepu_tmp2 * rowWidth + (size_t)skepu_g];
		}
	}

	barrier(CLK_LOCAL_MEM_FENCE);
	// The column of the input row of this thread (a row can be in several blocks), and of the output row (with the edge
	// mode None the output row is shorter, by the overlap on each side)
	const size_t skepu_col = skepu_tmp * get_local_size(0) + skepu_tid;
	// (mirror mode: like the edge mode None, only the elements that have the whole overlap in the row are computed, but the output row is as long as the input row)
	const size_t skepu_out_col = (skepu_poly == SKEPU_EDGE_NONE) ? skepu_col - skepu_overlap : skepu_col; // (unused if the thread computes nothing)
	// (update modes: the parity of the index in the row)
	if (((skepu_poly != SKEPU_EDGE_NONE && skepu_poly != SKEPU_EDGE_MIRROR) || (skepu_col >= skepu_overlap && skepu_col < rowWidth - skepu_overlap))
		&& (skepu_parity < 0 || (int)(skepu_out_col & 1) == skepu_parity))
	{
		skepu_i = skepu_i - out_offset;
		const size_t skepu_base = 0;
		const size_t saved_skepu_i = skepu_i;
		skepu_i = skepu_out_col;
		
		
		skepu_i = saved_skepu_i/rowWidth*out_rowWidth + skepu_out_col;
		skepu_global_prng_id = skepu_i;   // (the number of the element of the output: its row is shorter than that of the input with the edge mode None)
		if (skepu_poly == SKEPU_EDGE_MIRROR) // (the computed elements are numbered one after the other)
			skepu_global_prng_id = (saved_skepu_i / rowWidth) * (rowWidth - 2 * skepu_overlap) + skepu_col - skepu_overlap;
#if !0
		skepu_output[skepu_i] = gaussian_kernel(skepu_region, stencil);
#else
		skepu_multiple skepu_out_temp = gaussian_kernel(skepu_region, stencil);
		
#endif
	}
}

__kernel void skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWise( __global Pixel* skepu_output, __global Pixel* m, __global float *skepu_container_stencil, size_t skepu_size_stencil, 
	__global Pixel* skepu_wrap, size_t skepu_n, size_t skepu_overlap, size_t out_offset, size_t out_numelements,
	int skepu_poly, Pixel skepu_pad, size_t blocksPerCol, size_t rowWidth, size_t colWidth, size_t skepu_index_origin, int skepu_parity, __local Pixel* sdata
	)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWise
	skepu_size_stencil = SKEPU_ARG_3;
	skepu_n = SKEPU_ARG_5;
	skepu_overlap = SKEPU_ARG_6;
	out_offset = SKEPU_ARG_7;
	out_numelements = SKEPU_ARG_8;
	skepu_poly = SKEPU_ARG_9;
	blocksPerCol = SKEPU_ARG_11;
	rowWidth = SKEPU_ARG_12;
	colWidth = SKEPU_ARG_13;
	skepu_index_origin = SKEPU_ARG_14;
	skepu_parity = SKEPU_ARG_15;
#endif

	size_t skepu_global_prng_id = get_global_id(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_i = get_group_id(0) * get_local_size(0) + get_local_id(0);
	size_t wrapIndex = 2 * skepu_overlap * (int)(get_group_id(0) / blocksPerCol);
	size_t skepu_tmp = (get_group_id(0) % blocksPerCol);
	size_t skepu_tmp2 = (get_group_id(0) / blocksPerCol);
	size_t arrInd = (skepu_tid + skepu_tmp * get_local_size(0)) * rowWidth + skepu_tmp2;
	skepu_vec_proxy_float stencil = { .data = skepu_container_stencil, .size = skepu_size_stencil };
skepu_region1d_Pixel skepu_region = { .data = &sdata[skepu_tid+skepu_overlap], .oi = skepu_overlap, .stride = 1 };

	
	// The tile holds the elements [block * size - overlap, block * size + size + overlap) of the line, with the edge handling applied (mirror mode
	// and the edge mode None compute no element whose region leaves the line). The threads load it in turns: the overlap can exceed the block and the
	// line. A cyclic element beyond the line comes from the wrap buffer (the elements before the line, then those after it) if there is one.
	for (size_t skepu_s = skepu_tid; skepu_s < get_local_size(0) + 2 * skepu_overlap; skepu_s += get_local_size(0))
	{
		long skepu_g = (long)(skepu_tmp * get_local_size(0) + skepu_s) - (long)skepu_overlap;
		const bool skepu_inside = skepu_g >= 0 && skepu_g < (long)colWidth;
		if (!skepu_inside && skepu_poly == SKEPU_EDGE_PAD)
			sdata[skepu_s] = skepu_pad;
		else if (!skepu_inside && skepu_poly == SKEPU_EDGE_CYCLIC && skepu_wrap)
			sdata[skepu_s] = skepu_wrap[wrapIndex + (size_t)(skepu_g < 0 ? skepu_g + (long)skepu_overlap : skepu_g - (long)colWidth + (long)skepu_overlap)];
		else
		{
			if (!skepu_inside && skepu_poly == SKEPU_EDGE_CYCLIC)
				skepu_g = (skepu_g % (long)colWidth + (long)colWidth) % (long)colWidth;
			else if (!skepu_inside)
				skepu_g = skepu_g < 0 ? 0 : (long)colWidth - 1;
			sdata[skepu_s] = m[(size_t)skepu_g * rowWidth + skepu_tmp2];
		}
	}

	barrier(CLK_LOCAL_MEM_FENCE);
	// The row of the input column of this thread (a column can be in several blocks); with the edge mode None the output column
	// is shorter, by the overlap on each side
	const size_t skepu_row = skepu_tmp * get_local_size(0) + skepu_tid;
	const bool skepu_none = (skepu_poly == SKEPU_EDGE_NONE);
	// (mirror mode: like the edge mode None, only the elements that have the whole overlap in the column are computed, but the output column is as long as the input column)
	// (update modes: the parity of the index in the column, that is the row of the output)
	const size_t skepu_out_row = skepu_none ? skepu_row - skepu_overlap : (arrInd >= out_offset ? (arrInd - out_offset) / rowWidth : 0); // (unused if the thread computes nothing)
	if (((skepu_none || skepu_poly == SKEPU_EDGE_MIRROR) ? (skepu_row >= skepu_overlap && skepu_row < colWidth - skepu_overlap) : ((arrInd >= out_offset) && (arrInd < out_offset + out_numelements)))
		&& (skepu_parity < 0 || (int)((skepu_poly == SKEPU_EDGE_MIRROR ? skepu_row : skepu_out_row) & 1) == skepu_parity))
	{
		skepu_i = skepu_none ? (skepu_row - skepu_overlap) * rowWidth + skepu_tmp2 : arrInd - out_offset; // (in mirror mode too: the output column is as long as the input column)
		const size_t skepu_base = skepu_index_origin;
		const size_t saved_skepu_i = skepu_i;
		skepu_i = skepu_i / rowWidth;
		
		
		skepu_i = saved_skepu_i;
		// (the numbers of the elements of the output go down the columns, one column after the other)
		skepu_global_prng_id = (saved_skepu_i % rowWidth) * (skepu_none ? colWidth - 2 * skepu_overlap : colWidth) + saved_skepu_i / rowWidth;
		if (skepu_poly == SKEPU_EDGE_MIRROR) // (the computed elements are numbered one after the other)
			skepu_global_prng_id = (saved_skepu_i % rowWidth) * (colWidth - 2 * skepu_overlap) + saved_skepu_i / rowWidth - skepu_overlap;
#if !0
		skepu_output[skepu_i] = gaussian_kernel(skepu_region, stencil);
#else
		skepu_multiple skepu_out_temp = gaussian_kernel(skepu_region, stencil);
		
#endif
	}
}

__kernel void skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWiseMulti( __global Pixel* skepu_output, __global Pixel* m, __global float *skepu_container_stencil, size_t skepu_size_stencil, 
	__global Pixel* skepu_wrap, size_t skepu_n, size_t skepu_overlap, size_t in_offset, size_t out_numelements,
	int skepu_poly, int deviceType, Pixel skepu_pad, size_t blocksPerCol, size_t rowWidth, size_t colWidth,
	size_t skepu_index_origin, int skepu_parity, __local Pixel* sdata
)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWiseMulti
	skepu_size_stencil = SKEPU_ARG_3;
	skepu_n = SKEPU_ARG_5;
	skepu_overlap = SKEPU_ARG_6;
	in_offset = SKEPU_ARG_7;
	out_numelements = SKEPU_ARG_8;
	skepu_poly = SKEPU_ARG_9;
	deviceType = SKEPU_ARG_10;
	blocksPerCol = SKEPU_ARG_12;
	rowWidth = SKEPU_ARG_13;
	colWidth = SKEPU_ARG_14;
	skepu_index_origin = SKEPU_ARG_15;
	skepu_parity = SKEPU_ARG_16;
#endif

	size_t skepu_global_prng_id = get_global_id(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_i   = get_group_id(0) * get_local_size(0) + get_local_id(0);
	size_t wrapIndex = 2 * skepu_overlap * (int)(get_group_id(0)/blocksPerCol);
	size_t skepu_tmp  = (get_group_id(0) % blocksPerCol);
	size_t skepu_tmp2 = (get_group_id(0) / blocksPerCol);
	size_t arrInd = (skepu_tid + skepu_tmp * get_local_size(0)) * rowWidth + skepu_tmp2;
	skepu_vec_proxy_float stencil = { .data = skepu_container_stencil, .size = skepu_size_stencil };
skepu_region1d_Pixel skepu_region = { .data = &sdata[skepu_tid+skepu_overlap], .oi = skepu_overlap, .stride = 1 };

	

	if (skepu_poly == SKEPU_EDGE_PAD || skepu_poly == SKEPU_EDGE_NONE)
	{
		sdata[skepu_overlap + skepu_tid] = (skepu_i < skepu_n) ? m[arrInd + in_offset] : skepu_pad;
		if (deviceType == -1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = (skepu_tmp == 0) ? skepu_pad : m[(arrInd - (skepu_overlap * rowWidth))];

			if (skepu_tid >= (get_local_size(0)-skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = m[(arrInd + in_offset + (skepu_overlap * rowWidth))];
		}
		else if (deviceType == 0)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= (get_local_size(0) - skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = m[(arrInd + in_offset + (skepu_overlap * rowWidth))];
		}
		else if (deviceType == 1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= (get_local_size(0)-skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = (get_group_id(0) != (get_num_groups(0) - 1) && (arrInd + (skepu_overlap * rowWidth)) < skepu_n && (skepu_tmp != (blocksPerCol - 1)))
					? m[(arrInd + in_offset + (skepu_overlap * rowWidth))] : skepu_pad;
		}
	}
	else if (skepu_poly == SKEPU_EDGE_CYCLIC)
	{
		sdata[skepu_overlap + skepu_tid] = (skepu_i < skepu_n) ? m[arrInd + in_offset] : ((skepu_i-skepu_n < skepu_overlap) ? skepu_wrap[(skepu_i - skepu_n) + (skepu_overlap * skepu_tmp2)] : skepu_pad);
		if (deviceType == -1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = (skepu_tmp == 0) ? skepu_wrap[skepu_tid+(skepu_overlap * skepu_tmp2)] : m[(arrInd - (skepu_overlap * rowWidth))];

			if (skepu_tid >= (get_local_size(0)-skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = m[(arrInd + in_offset + (skepu_overlap * rowWidth))];
		}
		else if (deviceType == 0)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= (get_local_size(0)-skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = m[(arrInd+in_offset+(skepu_overlap*rowWidth))];
		}
		else if (deviceType == 1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= (get_local_size(0) - skepu_overlap))
				sdata[skepu_tid + 2 * skepu_overlap] = (get_group_id(0) != (get_num_groups(0) - 1) && (arrInd + (skepu_overlap * rowWidth)) < skepu_n && (skepu_tmp != (blocksPerCol - 1)))
					? m[(arrInd + in_offset + (skepu_overlap*rowWidth))] : skepu_wrap[(skepu_overlap * skepu_tmp2) + (skepu_tid + skepu_overlap - get_local_size(0))];
		}
	}
	else if (skepu_poly == SKEPU_EDGE_DUPLICATE)
	{
		sdata[skepu_overlap+skepu_tid] = (skepu_i < skepu_n) ? m[arrInd + in_offset] : m[skepu_n + in_offset - 1];
		if (deviceType == -1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = (skepu_tmp == 0) ? m[skepu_tmp2] : m[arrInd - skepu_overlap * rowWidth];

			if (skepu_tid >= get_local_size(0) - skepu_overlap)
				sdata[skepu_tid + 2 * skepu_overlap] = m[arrInd + in_offset + skepu_overlap * rowWidth];
		}
		else if (deviceType == 0)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= get_local_size(0) - skepu_overlap)
				sdata[skepu_tid + 2 * skepu_overlap] = m[arrInd + in_offset + skepu_overlap * rowWidth];
		}
		else if (deviceType == 1)
		{
			if (skepu_tid < skepu_overlap)
				sdata[skepu_tid] = m[arrInd];

			if (skepu_tid >= get_local_size(0) - skepu_overlap)
				sdata[skepu_tid + 2 * skepu_overlap] = (get_group_id(0) != get_num_groups(0) - 1 && (arrInd + skepu_overlap * rowWidth < skepu_n) && (skepu_tmp != blocksPerCol - 1))
					? m[arrInd + in_offset + skepu_overlap * rowWidth] : m[skepu_tmp2 + in_offset + (colWidth - 1) * rowWidth];
		}
	}

	barrier(CLK_LOCAL_MEM_FENCE);
	// (update modes: the parity of the row in the slice of this device, adjusted by the host)
	if (arrInd < out_numelements && (skepu_parity < 0 || (int)((arrInd / rowWidth) & 1) == skepu_parity))
	{
		skepu_i = arrInd;
		const size_t skepu_base = skepu_index_origin;
		const size_t saved_skepu_i = skepu_i;
		skepu_i = skepu_i / rowWidth;
		
		
		skepu_i = saved_skepu_i;
#if !0
		skepu_output[skepu_i] = gaussian_kernel(skepu_region, stencil);
#else
		skepu_multiple skepu_out_temp = gaussian_kernel(skepu_region, stencil);
		
#endif
	}
}
)###");

		// Builds the code and creates kernel for all devices
		size_t counter = 0;
		for (skepu::backend::Device_CL *device : skepu::backend::Environment<int>::getInstance()->m_devices_CL)
		{
			cl_int err;
			cl_program program = skepu::backend::cl_helpers::buildProgram(device, source);
			cl_kernel kernel_vector = clCreateKernel(program, "skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_Vector", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapOverlap 1D vector kernel 'skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel'");

			cl_kernel kernel_matrix_row = clCreateKernel(program, "skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatRowWise", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapOverlap 1D matrix row-wise kernel 'skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel'");

			cl_kernel kernel_matrix_col = clCreateKernel(program, "skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWise", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapOverlap 1D matrix col-wise kernel 'skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel'");

			cl_kernel kernel_matrix_col_multi = clCreateKernel(program, "skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel_MatColWiseMulti", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapOverlap 1D matrix col-wise multi kernel 'skepu_skel_2_average_precompiled_OverlapKernel_gaussian_kernel'");

			kernels(counter, KERNEL_VECTOR,           &kernel_vector);
			kernels(counter, KERNEL_MATRIX_ROW,       &kernel_matrix_row);
			kernels(counter, KERNEL_MATRIX_COL,       &kernel_matrix_col);
			kernels(counter, KERNEL_MATRIX_COL_MULTI, &kernel_matrix_col_multi);
			counter++;
		}

		initialized = true;
	}

	template<typename Ignore>
	static void mapOverlapVector
	(
		size_t deviceID, size_t localSize, size_t globalSize,
		 skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_input, std::tuple<skepu::Vector<float> *, skepu::backend::DeviceMemPointer_CL<float> *> skepu_container_stencil,  Ignore, 
		skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_wrap,
		size_t skepu_n, size_t skepu_overlap, size_t out_offset, size_t out_numelements, int skepu_poly, Pixel skepu_pad,
		size_t skepu_index_origin, int skepu_parity,
		size_t sharedMemSize
	)
	{
		cl_kernel kernel = kernels(deviceID, KERNEL_VECTOR);
		kernel = skepu::backend::cl_helpers::setKernelArgs(kernel,  skepu_output->getDeviceDataPointer(), skepu_input->getDeviceDataPointer(), std::get<1>(skepu_container_stencil)->getDeviceDataPointer(), std::get<0>(skepu_container_stencil)->size(), 
			skepu_wrap ? skepu_wrap->getDeviceDataPointer() : static_cast<cl_mem>(nullptr), skepu_n, skepu_overlap, out_offset, out_numelements, skepu_poly, skepu_pad, skepu_index_origin, skepu_parity);
		clSetKernelArg(kernel, 4 + 9, sharedMemSize, NULL);
		cl_int err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(deviceID)->getQueue(), kernel, 1, NULL, &globalSize, &localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(err, "Error launching MapOverlap 1D vector kernel");
	}

	template<typename Ignore>
	static void mapOverlapMatrixRowWise
	(
		size_t deviceID, size_t localSize, size_t globalSize,
		 skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_input, std::tuple<skepu::Vector<float> *, skepu::backend::DeviceMemPointer_CL<float> *> skepu_container_stencil,  Ignore, 
		skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_wrap,
		size_t skepu_n, size_t skepu_overlap, size_t out_offset, size_t out_numelements, int skepu_poly, Pixel skepu_pad, size_t blocksPerRow, size_t rowWidth, int skepu_parity,
		size_t sharedMemSize
	)
	{
		cl_kernel kernel = kernels(deviceID, KERNEL_MATRIX_ROW);
		kernel = skepu::backend::cl_helpers::setKernelArgs(kernel,  skepu_output->getDeviceDataPointer(), skepu_input->getDeviceDataPointer(), std::get<1>(skepu_container_stencil)->getDeviceDataPointer(), std::get<0>(skepu_container_stencil)->size(), 
			skepu_wrap ? skepu_wrap->getDeviceDataPointer() : static_cast<cl_mem>(nullptr), skepu_n, skepu_overlap, out_offset, out_numelements, skepu_poly, skepu_pad, blocksPerRow, rowWidth, skepu_parity);
		clSetKernelArg(kernel, 4 + 10, sharedMemSize, NULL);
		cl_int err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(deviceID)->getQueue(),
			kernel, 1, NULL, &globalSize, &localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(err, "Error launching MapOverlap 1D matrix row-wise kernel");
	}

	template<typename Ignore>
	static void mapOverlapMatrixColWise
	(
		size_t deviceID, size_t localSize, size_t globalSize,
		 skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_input, std::tuple<skepu::Vector<float> *, skepu::backend::DeviceMemPointer_CL<float> *> skepu_container_stencil,  Ignore, 
		skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_wrap,
		size_t skepu_n, size_t skepu_overlap, size_t out_offset, size_t out_numelements, int skepu_poly, Pixel skepu_pad, size_t blocksPerCol, size_t rowWidth, size_t colWidth,
		size_t skepu_index_origin, int skepu_parity,
		size_t sharedMemSize
	)
	{
		cl_kernel kernel = kernels(deviceID, KERNEL_MATRIX_COL);
		kernel = skepu::backend::cl_helpers::setKernelArgs(kernel,  skepu_output->getDeviceDataPointer(), skepu_input->getDeviceDataPointer(), std::get<1>(skepu_container_stencil)->getDeviceDataPointer(), std::get<0>(skepu_container_stencil)->size(), 
			skepu_wrap ? skepu_wrap->getDeviceDataPointer() : static_cast<cl_mem>(nullptr), skepu_n, skepu_overlap, out_offset, out_numelements, skepu_poly, skepu_pad, blocksPerCol, rowWidth, colWidth, skepu_index_origin, skepu_parity);
		clSetKernelArg(kernel, 4 + 12, sharedMemSize, NULL);
		cl_int err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(deviceID)->getQueue(),
			kernel, 1, NULL, &globalSize, &localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(err, "Error launching MapOverlap 1D matrix col-wise kernel");
	}

	template<typename Ignore>
	static void mapOverlapMatrixColWiseMulti
	(
		size_t deviceID, size_t localSize, size_t globalSize,
		 skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_input, std::tuple<skepu::Vector<float> *, skepu::backend::DeviceMemPointer_CL<float> *> skepu_container_stencil,  Ignore, 
		skepu::backend::DeviceMemPointer_CL<Pixel> *skepu_wrap,
		size_t skepu_n, size_t skepu_overlap, size_t in_offset, size_t out_numelements, int skepu_poly, int deviceType, Pixel skepu_pad, size_t blocksPerCol, size_t rowWidth, size_t colWidth,
		size_t skepu_index_origin, int skepu_parity,
		size_t sharedMemSize
	)
	{
		cl_kernel kernel = kernels(deviceID, KERNEL_MATRIX_COL_MULTI);
		kernel = skepu::backend::cl_helpers::setKernelArgs(kernel,  skepu_output->getDeviceDataPointer(), skepu_input->getDeviceDataPointer(), std::get<1>(skepu_container_stencil)->getDeviceDataPointer(), std::get<0>(skepu_container_stencil)->size(), 
			skepu_wrap ? skepu_wrap->getDeviceDataPointer() : static_cast<cl_mem>(nullptr), skepu_n, skepu_overlap, in_offset, out_numelements, skepu_poly, deviceType, skepu_pad, blocksPerCol, rowWidth, colWidth, skepu_index_origin, skepu_parity);
		clSetKernelArg(kernel, 4 + 13, sharedMemSize, NULL);
		cl_int err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(deviceID)->getQueue(),
			kernel, 1, NULL, &globalSize, &localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(err, "Error launching MapOverlap 1D matrix col-wise multi kernel");
	}
};
