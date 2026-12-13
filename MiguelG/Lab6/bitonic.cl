
__kernel void bitonic(
    __global unsigned int *data,
    const unsigned int length)
{
    unsigned int i, j, k;

    for (k = 2; k <= length; k *= 2)
    {
        for (j = k >> 1; j > 0; j >>= 1)
        {
            for (i = 0; i < length; i++)
            {
                unsigned int ixj = i ^ j;

                if (ixj > i)
                {
                    if ((i & k) == 0 && data[i] > data[ixj])
                    {
                        unsigned int temp = data[i];
                        data[i] = data[ixj];
                        data[ixj] = temp;
                    }

                    if ((i & k) != 0 && data[i] < data[ixj])
                    {
                        unsigned int temp = data[i];
                        data[i] = data[ixj];
                        data[ixj] = temp;
                    }
                }
            }
        }
    }
}
