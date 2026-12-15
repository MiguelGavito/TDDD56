
__kernel void bitonic(
    __global unsigned int *data,
    const unsigned int length)
{
    unsigned int i = get_global_id(0);
    unsigned int j, k;

    for (k = 2; k <= length; k *= 2)
    {
        for (j = k >> 1; j > 0; j >>= 1)
        {
            for (i = 0; i < length; i++)
            {
                unsigned int ixj = i ^ j;

                if (ixj > i)
                {
                    unsigned int a = data[i];
                    unsigned int b = data[ixj];

                    if ((i & k) == 0 && a > b)
                    {
                        data[i] = b;
                        data[ixj] = a;
                    }
                    else if ((i & k) != 0 && a < b)
                    {
                        data[i] = b;
                        data[ixj] = a;
                    }
                }

                barrier(CLK_GLOBAL_MEM_FENCE);
            }
        }
    }
}
