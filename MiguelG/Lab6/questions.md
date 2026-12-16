## 1.
Question: How is the communication between the host and the graphic card handled?
we identify the graphic card id and context to run and hive information, as well as the thing is going to run. the important stev goes with creating buffer and reading that buffer
each variable need to be send and have a specific space of memory to be, for example the function hello with 4 inputs, and we need before that define what things is readed from the gpu or creaed later or are going to be modified, we have 2 inputs, tthat as inputs are not going to be modified and we mark that with the flags READ ONLY, but we also have the flag USE HOST PTR because the inputs are arrays and an array is a ptr following the first elements of the array, but with output we have WRITE ONLY because that element is not going to be read in any moment bu we are going to write on it so the info que sent is mroe were we are going to write, and the last input is count, that one, is only a variable o value we are modify or using to get a count in the function, the size of the array and set a limit on which thread are going to have work, if a thread have a id over the count is not going to be needed


Question: What function executes your kernel?
clEnqueueNDRangeKernel, that one put the kernel on the queue and put the inputs for running

Question: How does the kernel know what element to work on?
use the get_local_id()

## 2.
QUESTION: What timing did you get for your GPU reduction? Compare it to the CPU version.
cpu 0.000001
gpu 0.000942


QUESTION: Try larger data size. On what size does the GPU version get faster, or at least comparable, to the CPU?

on bigger number gets more close to the time
cpu 0.031071
gpu 0.065957

QUESTION: How can you optimize this further? You should know at least one way.
one posible optimization si to divide work in two kernels runs, firss one get partial maximum, earch workgroup make a part of the array and introduce the partialmax in a new array shared and the after that a second kernel make reduction again in this new array.
For big imput, start the reduction on GPU then when the input is smaller call it on the CPU.

## 3.

QUESTION: Should each thread produce one output or two? Why?
We did 3 bitonic.cl for each step, single with only one thread, workgroup with one group and multi using many workgroup, the multi need to make the for loops of k and j outside the kernel and call to them from cpu, each thread  produce 2 output, one is the idx i and the other idx ixj



QUESTION: How many items can you handle in one workgroup?
1024 is the number of threads available fot the workgroup, 

QUESTION: What problem must be solved when you use more than one workgroup? How did you solve it?
principal problem is the sync of different groups, you cant, so with only one group i can use barrier and that solver the problem but with more i neede to get that part on the cpu

QUESTION: What time do you get? Difference to the CPU? What is the break even size? What can you expect for a parallel CPU version? (Your conclusions here may vary between the labs.)

with the 3 versions of bitonic we get i may say that the onegroup is faster with smaller groups (under 1024 number) but the milti one can do biggers numbers, in some cass cand number so higher than 100,000 with a much better velocity, 

CPU sorting.

CPU 0.021204

GPU sorting.

GPU 0.009064

break even size is 2 ^ 15

Parallel CPU version should be faster than seauential CPU versiopn (thanks captain obvious)
