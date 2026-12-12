
class CLWrapperClass_skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2
{
public:

	static cl_kernel skepu_kernels(size_t deviceID, cl_kernel *newkernel = nullptr)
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





static float mult(float a, float b)
{
	return a * b;
}


__kernel void skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2( __global float* skepu_output, __global float *a, __global float *b,   int skepu_stride_0, int skepu_stride_1, int skepu_stride_2,  size_t skepu_n, size_t skepu_base)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2
	skepu_stride_0 = SKEPU_ARG_3;
	skepu_stride_1 = SKEPU_ARG_4;
	skepu_stride_2 = SKEPU_ARG_5;
	skepu_n = SKEPU_ARG_6;
	skepu_base = SKEPU_ARG_7;
#endif

	size_t skepu_i = get_global_id(0);
	size_t skepu_gridSize = get_local_size(0) * get_num_groups(0);
	
	if (skepu_stride_0 < 0) { skepu_output += (-skepu_n + 1) * skepu_stride_0; }
if (skepu_stride_1 < 0) { a += (-skepu_n + 1) * skepu_stride_1; }
if (skepu_stride_2 < 0) { b += (-skepu_n + 1) * skepu_stride_2; }


	while (skepu_i < skepu_n)
	{
		
		
		
#if !0
		skepu_output[skepu_i * skepu_stride_0] = mult(a[skepu_i * skepu_stride_1], b[skepu_i * skepu_stride_2]);
#else
		skepu_multiple skepu_out_temp = mult(a[skepu_i * skepu_stride_1], b[skepu_i * skepu_stride_2]);
		
#endif
		skepu_i += skepu_gridSize;
	}
}
)###");

		// Builds the code and creates kernel for all devices
		size_t counter = 0;
		for (skepu::backend::Device_CL *device : skepu::backend::Environment<int>::getInstance()->m_devices_CL)
		{
			cl_int err;
			cl_program program = skepu::backend::cl_helpers::buildProgram(device, source);
			cl_kernel kernel = clCreateKernel(program, "skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating map kernel 'skepu_skel_1_dotproduct_precompiled_MapKernel_mult_arity_2'");

			skepu_kernels(counter++, &kernel);
		}

		initialized = true;
	}

	template<typename Ignore>
	static void map
	(
		cl_event *event, size_t skepu_deviceID, size_t skepu_localSize, size_t skepu_globalSize,
		 skepu::backend::DeviceMemPointer_CL<float> *skepu_output, skepu::PRNG::Placeholder,skepu::backend::DeviceMemPointer_CL<float> *a, skepu::backend::DeviceMemPointer_CL<float> *b,  Ignore, 
		size_t skepu_n, size_t skepu_base, skepu::StrideList<3> skepu_strides
	)
	{
		const cl_kernel skepu_kernel = skepu::backend::cl_helpers::setKernelArgs(skepu_kernels(skepu_deviceID),  skepu_output->getDeviceDataPointer(), a->getDeviceDataPointer(), b->getDeviceDataPointer(),   skepu_strides[0], skepu_strides[1], skepu_strides[2],  skepu_n, skepu_base);
		cl_int skepu_err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(skepu_deviceID)->getQueue(), skepu_kernel, 1, NULL, &skepu_globalSize, &skepu_localSize, 0, NULL, event);
		SKEPU_CL_CHECK_ERROR(skepu_err, "Error launching Map kernel");
	}
};
