/*
__kernel void find_max(__global unsigned int *data,
                       const unsigned int length,
                       __local unsigned int *localData)
{
    size_t lid = get_local_id(0);
    size_t localSize = get_local_size(0);
    unsigned int threadMax = 0u;

    // Each work-item scans a strided portion of the input.
    for (size_t i = lid; i < (size_t)length; i += localSize)
        threadMax = max(threadMax, data[i]);

    localData[lid] = threadMax;
    barrier(CLK_LOCAL_MEM_FENCE);

    for (size_t stride = localSize / 2; stride > 0; stride >>= 1)
    {
        if (lid < stride)
            localData[lid] =
                max(localData[lid],
                    localData[lid + stride]);

        barrier(CLK_LOCAL_MEM_FENCE);
    } 

    if (lid == 0)
        data[0] = localData[0];
}*/

__kernel void find_max(__global unsigned int *data,
                       const unsigned int length)
{
    size_t id = get_global_id(0) * 2;

    if (id < length) {
        data[get_global_id(0)] = max(data[id], data[id + 1]);
    }
}