
class CLWrapperClass_skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D
{
public:

	static cl_kernel kernels(size_t deviceID, cl_kernel *newkernel = nullptr)
	{
		static cl_kernel arr[8]; // Hard-coded maximum
		if (newkernel)
		{
			arr[deviceID] = *newkernel;
			return nullptr;
		}
		else return arr[deviceID];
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






typedef struct {
	__local char *data;
	int oi, oj;
	size_t stride;
} skepu_region2d_char;

static char skepu_region_access_2d_char(skepu_region2d_char r, int i, int j)
{ return r.data[i * r.stride + j]; }

typedef struct {
	__global char *data;
	size_t rows;
	size_t cols;
} skepu_mat_proxy_char;
char skepu_mat_proxy_access_char(skepu_mat_proxy_char m, size_t i, size_t j)
{ return m.data[i * m.cols + j]; }
static char automaton2D(skepu_region2d_char r, skepu_mat_proxy_char updateRules)
{
	float newval = 0;
	for (int i = -r.oi; i <= r.oi; ++i)
		for (int j = -r.oj; j <= r.oj; ++j)
			if (!(i == 0 && j == 0))
				newval += skepu_region_access_2d_char(r,i, j) ? 1 : 0;
	return skepu_mat_proxy_access_char(updateRules,skepu_region_access_2d_char(r,0, 0), newval) ? 1 : 0;
}


__kernel void skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D( __global char* skepu_output, __global char* r, __global char *skepu_container_updateRules, size_t skepu_rows_updateRules, size_t skepu_cols_updateRules, 
	size_t skepu_out_rows, size_t skepu_out_cols,
	size_t skepu_overlap_y, size_t skepu_overlap_x,
	size_t skepu_stride_y, size_t skepu_stride_x,
	size_t skepu_in_rows, size_t skepu_in_cols,
	size_t skepu_sharedRows, size_t skepu_sharedCols,
	int skepu_is_pool, int skepu_edge, char skepu_pad,
	size_t skepu_index_origin, int skepu_parity,
	size_t skepu_row0, size_t skepu_total_out_rows,
	__local char* skepu_sdata)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D
	skepu_rows_updateRules = SKEPU_ARG_3;
	skepu_cols_updateRules = SKEPU_ARG_4;
	skepu_out_rows = SKEPU_ARG_5;
	skepu_out_cols = SKEPU_ARG_6;
	skepu_overlap_y = SKEPU_ARG_7;
	skepu_overlap_x = SKEPU_ARG_8;
	skepu_stride_y = SKEPU_ARG_9;
	skepu_stride_x = SKEPU_ARG_10;
	skepu_in_rows = SKEPU_ARG_11;
	skepu_in_cols = SKEPU_ARG_12;
	skepu_sharedRows = SKEPU_ARG_13;
	skepu_sharedCols = SKEPU_ARG_14;
	skepu_is_pool = SKEPU_ARG_15;
	skepu_edge = SKEPU_ARG_16;
	skepu_index_origin = SKEPU_ARG_18;
	skepu_parity = SKEPU_ARG_19;
	skepu_row0 = SKEPU_ARG_20;
	skepu_total_out_rows = SKEPU_ARG_21;
#endif

	size_t skepu_xx = ((size_t)(get_global_id(0) / get_local_size(0))) * get_local_size(0) * skepu_stride_x;
	size_t skepu_yy = (((size_t)(get_global_id(1) / get_local_size(1))) * get_local_size(1) + skepu_row0) * skepu_stride_y;
	size_t skepu_x = get_global_id(0);
	size_t skepu_y = get_global_id(1);

    if (skepu_is_pool)
        if ((skepu_overlap_x == 0 || skepu_overlap_x <= skepu_stride_x) &&
            (skepu_overlap_y == 0 || skepu_overlap_y <= skepu_stride_y))
        {
            if (skepu_x < skepu_out_cols && skepu_y < skepu_out_rows)
            {
                skepu_mat_proxy_char updateRules = { .data = skepu_container_updateRules, .rows = skepu_rows_updateRules, .cols = skepu_cols_updateRules };
skepu_region2d_char skepu_region = { .data = &skepu_sdata[(get_local_id(1) * skepu_stride_y + skepu_overlap_y) * skepu_sharedCols + (get_local_id(0) * skepu_stride_x + skepu_overlap_x)], .oi = skepu_overlap_y, .oj = skepu_overlap_x, .stride = skepu_sharedCols };

                

                size_t skepu_i = skepu_y * skepu_out_cols + skepu_x;
                size_t skepu_global_prng_id = skepu_i;
                #if !0
                    skepu_output[skepu_i] = automaton2D(skepu_region, updateRules);
                #else
                    skepu_multiple skepu_out_temp = automaton2D(skepu_region, updateRules);
                    
                #endif
            }
            return;
        }
	
	// the centre of an element of the output is at (index + (input - output) / 2) * stride in the input, as on the host backends
	long skepu_offset_x = skepu_is_pool ? 0 : (long)skepu_overlap_x - ((long)skepu_in_cols - (long)skepu_out_cols) / 2 * (long)skepu_stride_x;
	long skepu_offset_y = skepu_is_pool ? 0 : (long)skepu_overlap_y - ((long)skepu_in_rows - (long)skepu_total_out_rows) / 2 * (long)skepu_stride_y;

	skepu_mat_proxy_char updateRules = { .data = skepu_container_updateRules, .rows = skepu_rows_updateRules, .cols = skepu_cols_updateRules };
skepu_region2d_char skepu_region = { .data = &skepu_sdata[(get_local_id(1) * skepu_stride_y + skepu_overlap_y) * skepu_sharedCols + (get_local_id(0) * skepu_stride_x + skepu_overlap_x)], .oi = skepu_overlap_y, .oj = skepu_overlap_x, .stride = skepu_sharedCols };

	

	// every thread of a block takes part in the tile load; a pool grid may overhang the output. With strides the tile of the last block is larger than the
	// threads that have elements to compute and the halo, so all load.
	if (skepu_is_pool || skepu_stride_x > 1 || skepu_stride_y > 1 || (skepu_x < skepu_out_cols + skepu_overlap_x * 2
		&& skepu_y < skepu_out_rows + skepu_overlap_y * 2))
	{
		size_t skepu_shared_x = get_local_id(0);
		size_t skepu_shared_y = get_local_id(1);
		while (skepu_shared_y < skepu_sharedRows)
		{
			while (skepu_shared_x < skepu_sharedCols)
			{
				size_t skepu_sharedIdx = skepu_shared_y * skepu_sharedCols + skepu_shared_x;
				int skepu_global_x = (int)((long)skepu_xx + (long)skepu_shared_x - skepu_offset_x);
				int skepu_global_y = (int)((long)skepu_yy + (long)skepu_shared_y - skepu_offset_y);
				
				if ((skepu_global_y >= 0 && skepu_global_y < skepu_in_rows) && (skepu_global_x >= 0 && skepu_global_x < skepu_in_cols))
					skepu_sdata[skepu_sharedIdx] = r[skepu_global_y * skepu_in_cols + skepu_global_x];
				else
				{
					if (skepu_edge == SKEPU_EDGE_PAD)
						skepu_sdata[skepu_sharedIdx] = skepu_pad;
					else if (skepu_edge == SKEPU_EDGE_DUPLICATE)
					{
						skepu_sdata[skepu_sharedIdx] = r[
							clamp(skepu_global_y, 0, (int)skepu_in_rows - 1) * skepu_in_cols +
							clamp(skepu_global_x, 0, (int)skepu_in_cols - 1)];
					}
					else if (skepu_edge == SKEPU_EDGE_CYCLIC)
					{
						skepu_sdata[skepu_sharedIdx] = r[
							((skepu_global_y % (long)skepu_in_rows + (long)skepu_in_rows) % (long)skepu_in_rows) * skepu_in_cols +
							((skepu_global_x % (long)skepu_in_cols + (long)skepu_in_cols) % (long)skepu_in_cols)];
					}
				}
				
				skepu_shared_x += get_local_size(0);
			}
			skepu_shared_x  = get_local_id(0);
			skepu_shared_y += get_local_size(1);
		}
	}
	
	/*
	barrier(CLK_LOCAL_MEM_FENCE);
	
	if (skepu_x == 0 && skepu_y == 0)
	{
		for (size_t yi = 0; yi < skepu_sharedCols; ++yi)
		{
			for (size_t xi = 0; xi < skepu_sharedRows; ++xi)
			{
				printf("%d\t", skepu_sdata[yi * skepu_sharedCols + xi]);
			}
			printf("\n");
		}
	}
	*/

	barrier(CLK_LOCAL_MEM_FENCE);
	// Mirror mode (the edge mode None and an input of the size of the output): only the interior of the output is computed, the
	// elements near the edges keep their values
	const bool skepu_mirror = !skepu_is_pool && skepu_edge == SKEPU_EDGE_NONE && skepu_total_out_rows == skepu_in_rows && skepu_out_cols == skepu_in_cols;
	// (update modes: skepu_parity is -1 for all the elements, else the parity of the sum of the indices of the elements to compute)
	if (skepu_x < skepu_out_cols && skepu_y < skepu_out_rows && (skepu_parity < 0 || (int)((skepu_x + skepu_y) & 1) == skepu_parity)
		&& (!skepu_mirror || (skepu_x >= skepu_overlap_x && skepu_x + skepu_overlap_x < skepu_out_cols && skepu_y + skepu_row0 >= skepu_overlap_y && skepu_y + skepu_row0 + skepu_overlap_y < skepu_total_out_rows)))
	{
		size_t skepu_i = skepu_y * skepu_out_cols + skepu_x;
		// (in mirror mode the computed elements are numbered one after the other)
		size_t skepu_global_prng_id = skepu_mirror ? (skepu_y + skepu_row0 - skepu_overlap_y - ((skepu_row0 > skepu_overlap_y) ? skepu_row0 - skepu_overlap_y : 0)) * (skepu_out_cols - 2 * skepu_overlap_x) + (skepu_x - skepu_overlap_x) : skepu_i;
		
		
#if !0
		skepu_output[skepu_i] = automaton2D(skepu_region, updateRules);
#else
		skepu_multiple skepu_out_temp = automaton2D(skepu_region, updateRules);
		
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
			cl_kernel kernel = clCreateKernel(program, "skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapOverlap 2D kernel 'skepu_skel_1_gameoflife_precompiled_Overlap2DKernel_automaton2D'");

			kernels(counter++, &kernel);
		}

		initialized = true;
	}

	template<typename Ignore>
	static void mapOverlap2D
	(
		size_t deviceID, size_t localSize[2], size_t globalSize[2],
		 skepu::backend::DeviceMemPointer_CL<char> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<char> *skepu_input, std::tuple<skepu::Matrix<char> *, skepu::backend::DeviceMemPointer_CL<char> *> skepu_container_updateRules,  Ignore, 
		size_t out_rows, size_t out_cols, size_t skepu_overlap_y, size_t skepu_overlap_x,
		size_t skepu_stride_y, size_t skepu_stride_x,
		size_t in_rows, size_t in_cols, size_t sharedRows, size_t sharedCols,
		int skepu_is_pool, int skepu_edge, char skepu_pad,
		size_t skepu_index_origin, int skepu_parity,
		size_t skepu_row0, size_t skepu_total_out_rows,
		size_t sharedMemSize
	)
	{
		const cl_kernel skepu_kernel = skepu::backend::cl_helpers::setKernelArgs(kernels(deviceID),  skepu_output->getDeviceDataPointer(), skepu_input->getDeviceDataPointer(), std::get<1>(skepu_container_updateRules)->getDeviceDataPointer(), std::get<0>(skepu_container_updateRules)->total_rows(), std::get<0>(skepu_container_updateRules)->total_cols(), 
			out_rows, out_cols, skepu_overlap_y, skepu_overlap_x, skepu_stride_y, skepu_stride_x,
			in_rows, in_cols, sharedRows, sharedCols,
			skepu_is_pool, skepu_edge, skepu_pad, skepu_index_origin, skepu_parity,
			skepu_row0, skepu_total_out_rows);
		clSetKernelArg(skepu_kernel, 5 + 17, sharedMemSize, NULL);
		cl_int err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(deviceID)->getQueue(),
			skepu_kernel, 2, NULL, globalSize, localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(err, "Error launching MapOverlap 2D kernel");
	}
};
