/*
 * Placeholder OpenCL kernel 
 */

__kernel void bitonic(
    __global unsigned int *data, 
    const unsigned int length)
{
    unsigned int i = get_global_id(0);

    for (unsigned int k = 2; k <= length; k *= 2){
        for (unsigned int j = k >> 1; j > 0; j >>= 1) {
            unsigned int ixj = i ^ j;

            if (ixj > i && ixj < length){
                if ((i & k) == 0){
                    if(data[i] > data[ixj]){
                        unsigned int temp = data[i];
                        data[i] = data[ixj];
                        data[ixj] = temp;
                    }
                }
                else{
                    if(data[i] < data[ixj]){
                        unsigned int temp = data[i];
                        data[i] = data[ixj];
                        data[ixj] = temp;
                    }
                }
            }
            barrier(CLK_GLOBAL_MEM_FENCE);
        }
    }
}

// __kernel void bitonic_with_c(
//     __global unsigned int *data, 
//     const unsigned int length,
//     const unsigned int k,
//     const unsigned int j)
// {
//     unsigned int i = get_global_id(0);

//     if (i < length)
//     {
//         unsigned int ixj = i ^ j;

//         // Process each pair only once
//         if (ixj > i && ixj < length)
//         {
//             // Ascending sequence
//             if ((i & k) == 0)
//             {
//                 if (data[i] > data[ixj])
//                 {
//                     unsigned int temp = data[i];
//                     data[i] = data[ixj];
//                     data[ixj] = temp;
//                 }
//             }
//             // Descending sequence
//             else
//             {
//                 if (data[i] < data[ixj])
//                 {
//                     unsigned int temp = data[i];
//                     data[i] = data[ixj];
//                     data[ixj] = temp;
//                 }
//             }
//         }
//     }
// }