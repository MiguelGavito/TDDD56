
class CLWrapperClass_skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char_arity_0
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
#define RND_STATE_T ulong
#define RND_NORMALIZED_T float
	
#define SKEPU_RND_MOD ((1LL << 48)-1)
#define SKEPU_RND_EXP 1
#define SKEPU_RND_BASE 0x5deece66d
#define SKEPU_RND_INC 11
#define SKEPU_RND_NORMAL_DIV 2147483648.0f // 1LL << 31 as an exact float literal: Apple's OpenCL compiler crashes on the shift expression and cannot create a pipeline from an integer literal here

typedef struct {
	RND_STATE_T m_state;
} skepu_random;

#define SKEPU_RANDOM_SPACE __private

RND_STATE_T skepu_random_get(SKEPU_RANDOM_SPACE skepu_random *prng)
{
	for (size_t i = 0; i < SKEPU_RND_EXP; ++i)
		prng->m_state = (prng->m_state * SKEPU_RND_BASE + SKEPU_RND_INC) & SKEPU_RND_MOD;
	return prng->m_state >> 17;
}

// The stream by value is private, not global
RND_STATE_T skepu_random_get_value(skepu_random *prng)
{
	for (size_t i = 0; i < SKEPU_RND_EXP; ++i)
		prng->m_state = (prng->m_state * SKEPU_RND_BASE + SKEPU_RND_INC) & SKEPU_RND_MOD;
	return prng->m_state >> 17;
}

RND_NORMALIZED_T skepu_random_get_normalized_value(skepu_random *prng)
{
	RND_NORMALIZED_T r = (RND_NORMALIZED_T)skepu_random_get_value(prng);
	r = r / SKEPU_RND_NORMAL_DIV;
	return r;
}

// A copy of the stream of the work item for an element, which the stream moves on from by its N draws
skepu_random skepu_random_next(SKEPU_RANDOM_SPACE skepu_random *prng, size_t draws)
{
	skepu_random element;
	element.m_state = prng->m_state;
	for (size_t i = 0; i < draws * SKEPU_RND_EXP; ++i)
		prng->m_state = (prng->m_state * SKEPU_RND_BASE + SKEPU_RND_INC) & SKEPU_RND_MOD;
	return element;
}

RND_NORMALIZED_T skepu_random_get_normalized(SKEPU_RANDOM_SPACE skepu_random *prng)
{
	// Two statements: Apple's OpenCL compiler fails to create a pipeline for
	// 'return (float)ulong_expression / constant;' in a helper function
	RND_NORMALIZED_T r = (RND_NORMALIZED_T)skepu_random_get(prng);
	r = r / SKEPU_RND_NORMAL_DIV;
	return r;
}

typedef struct {
	ulong state, per, rest, extra, counting;
} skepu_random_split;

// entry d of row r: the map of the state (x * state + y, modulo 2^48) for d * 16^r numbers
__constant ulong2 skepu_random_jumps[] = {
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x5deece66dUL, 0xbUL),
	(ulong2)(0xbb20b4600a69UL, 0x40942de6baUL),
	(ulong2)(0xd498bd0ac4b5UL, 0xaa8544e593dUL),
	(ulong2)(0x32eb772c5f11UL, 0x2d3873c4cd04UL),
	(ulong2)(0x6e00fcf9c03dUL, 0x5d5692ace2bfUL),
	(ulong2)(0x45d73749a7f9UL, 0x17617168255eUL),
	(ulong2)(0x37bc7ed23b05UL, 0x17a0d1925d11UL),
	(ulong2)(0x75489f259f21UL, 0x7cba449ae648UL),
	(ulong2)(0xa139e068670dUL, 0x86d91b38bcb3UL),
	(ulong2)(0x121f9f058e89UL, 0x7455bfb52a42UL),
	(ulong2)(0x53bce7b8c655UL, 0x3bb194f24a25UL),
	(ulong2)(0x199c3838d031UL, 0xd4cf89e2cfccUL),
	(ulong2)(0x6be66668aaddUL, 0xee85f453c1e7UL),
	(ulong2)(0x7415cdcf4e19UL, 0x916c5ad31966UL),
	(ulong2)(0xb838e7ab6a5UL, 0x8e5c32bb7479UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x6dc260740241UL, 0xd0352014d90UL),
	(ulong2)(0xfac6caed1481UL, 0x1e4c4c311f20UL),
	(ulong2)(0x8bef0acf36c1UL, 0x7f29273874b0UL),
	(ulong2)(0xab768c7e6901UL, 0xf77b98004e40UL),
	(ulong2)(0x869c9d5eab41UL, 0x64905fb1abd0UL),
	(ulong2)(0xaa5eabd3fd81UL, 0x76fadbb58d60UL),
	(ulong2)(0x634287425fc1UL, 0xde7495b4f2f0UL),
	(ulong2)(0xa430a00dd201UL, 0x6cc0d398dc80UL),
	(ulong2)(0x585e479a5441UL, 0xf894278a4a10UL),
	(ulong2)(0x447f04be681UL, 0x97ffff23ba0UL),
	(ulong2)(0x99bb6d8688c1UL, 0x95e23779b130UL),
	(ulong2)(0x62f233ae3b01UL, 0x5bd8a509aac0UL),
	(ulong2)(0xe8bb9826fd41UL, 0x9e38abcb2850UL),
	(ulong2)(0xb7b71154cf81UL, 0x4e8acb2729e0UL),
	(ulong2)(0xe89e769bb1c1UL, 0xed0a2ec6af70UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x4fa0405fa401UL, 0xa7a83e92b900UL),
	(ulong2)(0x94fba1cf4801UL, 0x9e1922a97200UL),
	(ulong2)(0xf630644eec01UL, 0xd9573c442b00UL),
	(ulong2)(0xba5cc7de9001UL, 0xaba71b62e400UL),
	(ulong2)(0x499f0c7e3401UL, 0xc38d50059d00UL),
	(ulong2)(0x2d15722dd801UL, 0x2bce6a2c5600UL),
	(ulong2)(0xede38ed7c01UL, 0x4b6ef9d70f00UL),
	(ulong2)(0xba17a0bd2001UL, 0xe5b38f05c800UL),
	(ulong2)(0x1adfe99cc401UL, 0x1a20b9b88100UL),
	(ulong2)(0x3e55538c6801UL, 0x647b09ef3a00UL),
	(ulong2)(0x52961e8c0c01UL, 0x9cc70fa9f300UL),
	(ulong2)(0xa6c08a9bb001UL, 0xf7495ae8ac00UL),
	(ulong2)(0xaaf2d7bb5401UL, 0x4867bab6500UL),
	(ulong2)(0xf04b45eaf801UL, 0xb14301f21e00UL),
	(ulong2)(0x28e8152a9c01UL, 0x46837dbcd700UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x27e7857a4001UL, 0x698c7f0b9000UL),
	(ulong2)(0x10b01af48001UL, 0x702e82172000UL),
	(ulong2)(0x9e59c06ec001UL, 0x5ce60922b000UL),
	(ulong2)(0xb4e475e90001UL, 0x78b3142e4000UL),
	(ulong2)(0x38503b634001UL, 0xc95a339d000UL),
	(ulong2)(0xc9d10dd8001UL, 0x618db6456000UL),
	(ulong2)(0x15caf657c001UL, 0xc09b4d50f000UL),
	(ulong2)(0x37d9ebd20001UL, 0x72be685c8000UL),
	(ulong2)(0x56c9f14c4001UL, 0xc0f707681000UL),
	(ulong2)(0x569b06c68001UL, 0xf4452a73a000UL),
	(ulong2)(0x1b4d2c40c001UL, 0x55a8d17f3000UL),
	(ulong2)(0x88e061bb0001UL, 0x2e21fc8ac000UL),
	(ulong2)(0x8354a7354001UL, 0xc6b0ab965000UL),
	(ulong2)(0xeea9fcaf8001UL, 0x6854dea1e000UL),
	(ulong2)(0xaee06229c001UL, 0x5c0e95ad7000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0xa7f7d7a40001UL, 0xeaddd0b90000UL),
	(ulong2)(0x30ffaf480001UL, 0xeb3fa1720000UL),
	(ulong2)(0x9b1786ec0001UL, 0x125722b0000UL),
	(ulong2)(0xe63f5e900001UL, 0x2c8f42e40000UL),
	(ulong2)(0x127736340001UL, 0x6d7d139d0000UL),
	(ulong2)(0x1fbf0dd80001UL, 0xc3eee4560000UL),
	(ulong2)(0xe16e57c0001UL, 0x2fe4b50f0000UL),
	(ulong2)(0xdd7ebd200001UL, 0xb15e85c80000UL),
	(ulong2)(0x8df694c40001UL, 0x485c56810000UL),
	(ulong2)(0x1f7e6c680001UL, 0xf4de273a0000UL),
	(ulong2)(0x9216440c0001UL, 0xb6e3f7f30000UL),
	(ulong2)(0xe5be1bb00001UL, 0x8e6dc8ac0000UL),
	(ulong2)(0x1a75f3540001UL, 0x7b7b99650000UL),
	(ulong2)(0x303dcaf80001UL, 0x7e0d6a1e0000UL),
	(ulong2)(0x2715a29c0001UL, 0x96233ad70000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0xfefd7a400001UL, 0xc3bd0b900000UL),
	(ulong2)(0xdfaf4800001UL, 0xb7a17200000UL),
	(ulong2)(0x2cf86ec00001UL, 0xd73722b00000UL),
	(ulong2)(0x5bf5e9000001UL, 0x26f42e400000UL),
	(ulong2)(0x9af363400001UL, 0xfab139d00000UL),
	(ulong2)(0xe9f0dd800001UL, 0x526e45600000UL),
	(ulong2)(0x48ee57c00001UL, 0x2e2b50f00000UL),
	(ulong2)(0xb7ebd2000001UL, 0x8de85c800000UL),
	(ulong2)(0x36e94c400001UL, 0x71a568100000UL),
	(ulong2)(0xc5e6c6800001UL, 0xd96273a00000UL),
	(ulong2)(0x64e440c00001UL, 0xc51f7f300000UL),
	(ulong2)(0x13e1bb000001UL, 0x34dc8ac00000UL),
	(ulong2)(0xd2df35400001UL, 0x289996500000UL),
	(ulong2)(0xa1dcaf800001UL, 0xa056a1e00000UL),
	(ulong2)(0x80da29c00001UL, 0x9c13ad700000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x6fd7a4000001UL, 0x1bd0b9000000UL),
	(ulong2)(0xdfaf48000001UL, 0x37a172000000UL),
	(ulong2)(0x4f86ec000001UL, 0x53722b000000UL),
	(ulong2)(0xbf5e90000001UL, 0x6f42e4000000UL),
	(ulong2)(0x2f3634000001UL, 0x8b139d000000UL),
	(ulong2)(0x9f0dd8000001UL, 0xa6e456000000UL),
	(ulong2)(0xee57c000001UL, 0xc2b50f000000UL),
	(ulong2)(0x7ebd20000001UL, 0xde85c8000000UL),
	(ulong2)(0xee94c4000001UL, 0xfa5681000000UL),
	(ulong2)(0x5e6c68000001UL, 0x16273a000000UL),
	(ulong2)(0xce440c000001UL, 0x31f7f3000000UL),
	(ulong2)(0x3e1bb0000001UL, 0x4dc8ac000000UL),
	(ulong2)(0xadf354000001UL, 0x699965000000UL),
	(ulong2)(0x1dcaf8000001UL, 0x856a1e000000UL),
	(ulong2)(0x8da29c000001UL, 0xa13ad7000000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0xfd7a40000001UL, 0xbd0b90000000UL),
	(ulong2)(0xfaf480000001UL, 0x7a1720000000UL),
	(ulong2)(0xf86ec0000001UL, 0x3722b0000000UL),
	(ulong2)(0xf5e900000001UL, 0xf42e40000000UL),
	(ulong2)(0xf36340000001UL, 0xb139d0000000UL),
	(ulong2)(0xf0dd80000001UL, 0x6e4560000000UL),
	(ulong2)(0xee57c0000001UL, 0x2b50f0000000UL),
	(ulong2)(0xebd200000001UL, 0xe85c80000000UL),
	(ulong2)(0xe94c40000001UL, 0xa56810000000UL),
	(ulong2)(0xe6c680000001UL, 0x6273a0000000UL),
	(ulong2)(0xe440c0000001UL, 0x1f7f30000000UL),
	(ulong2)(0xe1bb00000001UL, 0xdc8ac0000000UL),
	(ulong2)(0xdf3540000001UL, 0x999650000000UL),
	(ulong2)(0xdcaf80000001UL, 0x56a1e0000000UL),
	(ulong2)(0xda29c0000001UL, 0x13ad70000000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0xd7a400000001UL, 0xd0b900000000UL),
	(ulong2)(0xaf4800000001UL, 0xa17200000000UL),
	(ulong2)(0x86ec00000001UL, 0x722b00000000UL),
	(ulong2)(0x5e9000000001UL, 0x42e400000000UL),
	(ulong2)(0x363400000001UL, 0x139d00000000UL),
	(ulong2)(0xdd800000001UL, 0xe45600000000UL),
	(ulong2)(0xe57c00000001UL, 0xb50f00000000UL),
	(ulong2)(0xbd2000000001UL, 0x85c800000000UL),
	(ulong2)(0x94c400000001UL, 0x568100000000UL),
	(ulong2)(0x6c6800000001UL, 0x273a00000000UL),
	(ulong2)(0x440c00000001UL, 0xf7f300000000UL),
	(ulong2)(0x1bb000000001UL, 0xc8ac00000000UL),
	(ulong2)(0xf35400000001UL, 0x996500000000UL),
	(ulong2)(0xcaf800000001UL, 0x6a1e00000000UL),
	(ulong2)(0xa29c00000001UL, 0x3ad700000000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x7a4000000001UL, 0xb9000000000UL),
	(ulong2)(0xf48000000001UL, 0x172000000000UL),
	(ulong2)(0x6ec000000001UL, 0x22b000000000UL),
	(ulong2)(0xe90000000001UL, 0x2e4000000000UL),
	(ulong2)(0x634000000001UL, 0x39d000000000UL),
	(ulong2)(0xdd8000000001UL, 0x456000000000UL),
	(ulong2)(0x57c000000001UL, 0x50f000000000UL),
	(ulong2)(0xd20000000001UL, 0x5c8000000000UL),
	(ulong2)(0x4c4000000001UL, 0x681000000000UL),
	(ulong2)(0xc68000000001UL, 0x73a000000000UL),
	(ulong2)(0x40c000000001UL, 0x7f3000000000UL),
	(ulong2)(0xbb0000000001UL, 0x8ac000000000UL),
	(ulong2)(0x354000000001UL, 0x965000000000UL),
	(ulong2)(0xaf8000000001UL, 0xa1e000000000UL),
	(ulong2)(0x29c000000001UL, 0xad7000000000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0xa40000000001UL, 0xb90000000000UL),
	(ulong2)(0x480000000001UL, 0x720000000000UL),
	(ulong2)(0xec0000000001UL, 0x2b0000000000UL),
	(ulong2)(0x900000000001UL, 0xe40000000000UL),
	(ulong2)(0x340000000001UL, 0x9d0000000000UL),
	(ulong2)(0xd80000000001UL, 0x560000000000UL),
	(ulong2)(0x7c0000000001UL, 0xf0000000000UL),
	(ulong2)(0x200000000001UL, 0xc80000000000UL),
	(ulong2)(0xc40000000001UL, 0x810000000000UL),
	(ulong2)(0x680000000001UL, 0x3a0000000000UL),
	(ulong2)(0xc0000000001UL, 0xf30000000000UL),
	(ulong2)(0xb00000000001UL, 0xac0000000000UL),
	(ulong2)(0x540000000001UL, 0x650000000000UL),
	(ulong2)(0xf80000000001UL, 0x1e0000000000UL),
	(ulong2)(0x9c0000000001UL, 0xd70000000000UL),
	(ulong2)(0x1UL, 0x0UL),
	(ulong2)(0x400000000001UL, 0x900000000000UL),
	(ulong2)(0x800000000001UL, 0x200000000000UL),
	(ulong2)(0xc00000000001UL, 0xb00000000000UL),
	(ulong2)(0x1UL, 0x400000000000UL),
	(ulong2)(0x400000000001UL, 0xd00000000000UL),
	(ulong2)(0x800000000001UL, 0x600000000000UL),
	(ulong2)(0xc00000000001UL, 0xf00000000000UL),
	(ulong2)(0x1UL, 0x800000000000UL),
	(ulong2)(0x400000000001UL, 0x100000000000UL),
	(ulong2)(0x800000000001UL, 0xa00000000000UL),
	(ulong2)(0xc00000000001UL, 0x300000000000UL),
	(ulong2)(0x1UL, 0xc00000000000UL),
	(ulong2)(0x400000000001UL, 0x500000000000UL),
	(ulong2)(0x800000000001UL, 0xe00000000000UL),
	(ulong2)(0xc00000000001UL, 0x700000000000UL),
};

skepu_random skepu_random_of(skepu_random_split split, ulong item)
{
	ulong state = split.state;
	ulong steps = item * split.per + min(item, split.rest) * split.extra;
	if (split.counting)
		state += steps;
	else
		for (size_t row = 0; steps > 0; steps >>= 4, row += 16)
		{
			const ulong2 jump = skepu_random_jumps[row + (steps & 15)];
			state = jump.x * state + jump.y;
		}
	skepu_random random = { state & SKEPU_RND_MOD };
	return random;
}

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





static char uniform_integer_uf_char(skepu_random random, char min, unsigned long span)
{typedef char T;

			unsigned long long high = skepu_random_get_value(&random);
			unsigned long long low = skepu_random_get_value(&random);
			unsigned long long bits = (high << 31) | low;
			return (T)((unsigned long long)min + bits % span);
	
}


__kernel void skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char_arity_0( __global char* skepu_output, skepu_random_split skepu_split, char min, unsigned long span,   int skepu_stride_0,  size_t skepu_n, size_t skepu_base)
{
#ifdef SKEPU_SPECIALIZE_skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char_arity_0
	skepu_stride_0 = SKEPU_ARG_4;
	skepu_n = SKEPU_ARG_5;
	skepu_base = SKEPU_ARG_6;
#endif

	size_t skepu_i = get_global_id(0);
	size_t skepu_gridSize = get_local_size(0) * get_num_groups(0);
	
	if (skepu_stride_0 < 0) { skepu_output += (-skepu_n + 1) * skepu_stride_0; }


	while (skepu_i < skepu_n)
	{
		size_t skepu_global_prng_id = skepu_i; skepu_random skepu_item_random = skepu_random_of(skepu_split, skepu_global_prng_id);
		
		
#if !0
		skepu_output[skepu_i * skepu_stride_0] = uniform_integer_uf_char(skepu_random_next(&skepu_item_random, 2), min, span);
#else
		skepu_multiple skepu_out_temp = uniform_integer_uf_char(skepu_random_next(&skepu_item_random, 2), min, span);
		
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
			cl_kernel kernel = clCreateKernel(program, "skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char_arity_0", &err);
			SKEPU_CL_CHECK_ERROR(err, "Error creating map kernel 'skepu_skel_0_gameoflife_precompiled_MapKernel_uniform_integer_uf_char_arity_0'");

			skepu_kernels(counter++, &kernel);
		}

		initialized = true;
	}

	template<typename Ignore>
	static void map
	(
		cl_event *event, size_t skepu_deviceID, size_t skepu_localSize, size_t skepu_globalSize,
		 skepu::backend::DeviceMemPointer_CL<char> *skepu_output, skepu::RandomSplitCL const &skepu_split, char min, unsigned long span,  Ignore, 
		size_t skepu_n, size_t skepu_base, skepu::StrideList<1> skepu_strides
	)
	{
		const cl_kernel skepu_kernel = skepu::backend::cl_helpers::setKernelArgs(skepu_kernels(skepu_deviceID),  skepu_output->getDeviceDataPointer(), skepu_split, min, span,   skepu_strides[0],  skepu_n, skepu_base);
		cl_int skepu_err = skepu::backend::enqueueNDRangeKernel(skepu::backend::Environment<int>::getInstance()->m_devices_CL.at(skepu_deviceID)->getQueue(), skepu_kernel, 1, NULL, &skepu_globalSize, &skepu_localSize, 0, NULL, event);
		SKEPU_CL_CHECK_ERROR(skepu_err, "Error launching Map kernel");
	}
};
