
class CLWrapperClass_skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0
{
public:

	enum
	{
		KERNEL_MAPREDUCE = 0,
		KERNEL_REDUCE,
		KERNEL_PARTIAL,
		KERNEL_COMBINE,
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





static float mult(float a, float b)
{
	return a * b;
}

static float add(float a, float b)
{
	return a + b;
}


__kernel void skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0(
	 __global float* skepu_output, __global float * a, __global float * b, 
	
	int skepu_stride_0, int skepu_stride_1, 
	size_t skepu_n,
	size_t skepu_base,
	__local float* skepu_sdata
)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0
	skepu_stride_0 = SKEPU_ARG_3;
	skepu_stride_1 = SKEPU_ARG_4;
	skepu_n = SKEPU_ARG_5;
	skepu_base = SKEPU_ARG_6;
#endif

	size_t skepu_blockSize = get_local_size(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_global_id = get_group_id(0) * skepu_blockSize + skepu_tid;
	size_t skepu_i = get_group_id(0) * skepu_blockSize + skepu_tid;
	size_t skepu_gridSize = skepu_blockSize * get_num_groups(0);
	float skepu_result;
	
	if (skepu_stride_0 < 0) { a += (-skepu_n + 1) * skepu_stride_0; }
if (skepu_stride_1 < 0) { b += (-skepu_n + 1) * skepu_stride_1; }


	if (skepu_i < skepu_n)
	{
		
		
		
		skepu_result = mult(a[skepu_i * skepu_stride_0], b[skepu_i * skepu_stride_1]);
		skepu_i += skepu_gridSize;
	}

	while (skepu_i < skepu_n)
	{
		
		
		
		float tempMap = mult(a[skepu_i * skepu_stride_0], b[skepu_i * skepu_stride_1]);
		skepu_result = add(skepu_result, tempMap);
		skepu_i += skepu_gridSize;
	}

	skepu_sdata[skepu_tid] = skepu_result;
	barrier(CLK_LOCAL_MEM_FENCE);
	
	if (skepu_blockSize >= 1024) { if (skepu_tid < 512 && skepu_tid + 512 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 512]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  512) { if (skepu_tid < 256 && skepu_tid + 256 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 256]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  256) { if (skepu_tid < 128 && skepu_tid + 128 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 128]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  128) { if (skepu_tid <  64 && skepu_tid +  64 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  64]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   64) { if (skepu_tid <  32 && skepu_tid +  32 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  32]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   32) { if (skepu_tid <  16 && skepu_tid +  16 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  16]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   16) { if (skepu_tid <   8 && skepu_tid +   8 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   8]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    8) { if (skepu_tid <   4 && skepu_tid +   4 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   4]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    4) { if (skepu_tid <   2 && skepu_tid +   2 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   2]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    2) { if (skepu_tid <   1 && skepu_tid +   1 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   1]); } barrier(CLK_LOCAL_MEM_FENCE); }

	if (skepu_tid == 0)
	{
		skepu_output[get_group_id(0)] = skepu_sdata[skepu_tid];
	}
}

__kernel void skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0_ReduceOnly(
//	__global float* skepu_input,
//	__global float* skepu_output,
	 __global float* skepu_output, 
	size_t skepu_n,
	__local float* skepu_sdata
)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0_ReduceOnly
	skepu_n = SKEPU_ARG_1;
#endif

	size_t skepu_blockSize = get_local_size(0);
	size_t skepu_tid = get_local_id(0);
	size_t skepu_i = get_group_id(0) * skepu_blockSize + get_local_id(0);
	size_t skepu_gridSize = skepu_blockSize * get_num_groups(0);
	float skepu_result;

	if (skepu_i < skepu_n)
	{
		skepu_result = skepu_output[skepu_i];
		skepu_i += skepu_gridSize;
	}

	while (skepu_i < skepu_n)
	{
		skepu_result = add(skepu_result, skepu_output[skepu_i]);
		skepu_i += skepu_gridSize;
	}

	skepu_sdata[skepu_tid] = skepu_result;
	barrier(CLK_LOCAL_MEM_FENCE);
	
	if (skepu_blockSize >= 1024) { if (skepu_tid < 512 && skepu_tid + 512 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 512]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  512) { if (skepu_tid < 256 && skepu_tid + 256 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 256]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  256) { if (skepu_tid < 128 && skepu_tid + 128 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid + 128]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=  128) { if (skepu_tid <  64 && skepu_tid +  64 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  64]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   64) { if (skepu_tid <  32 && skepu_tid +  32 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  32]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   32) { if (skepu_tid <  16 && skepu_tid +  16 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +  16]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=   16) { if (skepu_tid <   8 && skepu_tid +   8 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   8]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    8) { if (skepu_tid <   4 && skepu_tid +   4 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   4]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    4) { if (skepu_tid <   2 && skepu_tid +   2 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   2]); } barrier(CLK_LOCAL_MEM_FENCE); }
	if (skepu_blockSize >=    2) { if (skepu_tid <   1 && skepu_tid +   1 < skepu_n) { skepu_sdata[skepu_tid] = add(skepu_sdata[skepu_tid], skepu_sdata[skepu_tid +   1]); } barrier(CLK_LOCAL_MEM_FENCE); }

	if (skepu_tid == 0)
	{
		skepu_output[get_group_id(0)] = skepu_sdata[skepu_tid];
	}
}
)###");

		// Builds the code and creates kernel for all devices
		size_t counter = 0;
		for (skepu::backend::Device_CL *device : skepu::backend::Environment<int>::getInstance()->m_devices_CL)
		{
			cl_int err;
			cl_program program = skepu::backend::cl_helpers::buildProgram(device, source);
			cl_kernel kernel_mapreduce = clCreateKernel(program, "skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapReduce kernel 'skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0'");

			cl_kernel kernel_reduce = clCreateKernel(program, "skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0_ReduceOnly", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating MapReduce kernel 'skepu_skel_0_dotproduct_precompiled_MapReduceKernel_mult_add_arity_2uid_0'");

			kernels(counter, KERNEL_MAPREDUCE, &kernel_mapreduce);
			kernels(counter, KERNEL_REDUCE,    &kernel_reduce);
			
			counter++;
		}

		initialized = true;
	}

	template<typename Ignore>
	static void mapReduce
	(
		size_t skepu_deviceID, size_t skepu_localSize, size_t skepu_globalSize,
		 skepu::backend::DeviceMemPointer_CL<float> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<const float> * a, skepu::backend::DeviceMemPointer_CL<const float> * b, 
		Ignore,  size_t skepu_n, size_t skepu_base, skepu::StrideList<2> skepu_strides,
		size_t skepu_sharedMemSize
	)
	{
		cl_kernel skepu_kernel = kernels(skepu_deviceID, KERNEL_MAPREDUCE);
		skepu_kernel = skepu::backend::cl_helpers::setKernelArgs(skepu_kernel,  skepu_output->getDeviceDataPointer(), a->getDeviceDataPointer(), b->getDeviceDataPointer(),   skepu_strides[0], skepu_strides[1],  skepu_n, skepu_base);
		clSetKernelArg(skepu_kernel, 7, skepu_sharedMemSize, NULL);
		cl_int skepu_err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(skepu_deviceID)->getQueue(), skepu_kernel, 1, NULL, &skepu_globalSize, &skepu_localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(skepu_err, "Error launching MapReduce kernel");
	}

	static void reduceOnly
	(
		size_t skepu_deviceID, size_t skepu_localSize, size_t skepu_globalSize,
	//	skepu::backend::DeviceMemPointer_CL<float> *skepu_input, skepu::backend::DeviceMemPointer_CL<float> *skepu_output,
		 skepu::backend::DeviceMemPointer_CL<float> *skepu_output, 
		size_t skepu_n, size_t skepu_sharedMemSize
	)
	{
		cl_kernel skepu_kernel = kernels(skepu_deviceID, KERNEL_REDUCE);
		skepu_kernel = skepu::backend::cl_helpers::setKernelArgs(skepu_kernel,
		//	skepu_input->getDeviceDataPointer(), skepu_output->getDeviceDataPointer(),
			 skepu_output->getDeviceDataPointer(),  skepu_n);
		clSetKernelArg(skepu_kernel, 2, skepu_sharedMemSize, NULL);
		cl_int skepu_err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(skepu_deviceID)->getQueue(), skepu_kernel, 1, NULL, &skepu_globalSize, &skepu_localSize, 0, NULL, NULL);
		SKEPU_CL_CHECK_ERROR(skepu_err, "Error launching MapReduce reduce-only kernel");
	}

	
};
