
__kernel void bitonic(
    __global unsigned int *data,
    const unsigned int length,
    const unsigned int k,
    const unsigned int j)
{
    unsigned int i = get_global_id(0);
    unsigned int ixj = i ^ j;

    if (i < length && ixj < length && ixj > i){
        unsigned int a = data[i];
        unsigned int b = data[ixj];

        if ((i & k ) == 0 && a > b){
            data[i] = b;
            data[ixj] = a;
        }
        else if ((i & k) != 0 && a < b){
            data[i] = b;
            data[ixj] = a;
        }
    }
}