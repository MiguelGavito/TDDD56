/*
 * Placeholder OpenCL kernel
 */

__kernel void bitonic(
    __global unsigned int *data, 
    const unsigned int length)
{ 
  unsigned int pos = 0;
  unsigned int val;

  unsigned int i = get_global_id(0);

  //Something should happen here
  if (i < length) {
    data[i] = data[i] * 2;
  }

//   data[get_global_id(0)]=get_global_id(0);
}