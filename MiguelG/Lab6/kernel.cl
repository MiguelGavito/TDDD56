
__kernel void add_index(
    __global int *data,
    const unsigned int length)
{
    // Identify this work-item
    size_t i = get_global_id(0);

    // Make sure this index belongs to the array
    if (i < length) {
        data[i] = data[i] + 1;
    }
}
