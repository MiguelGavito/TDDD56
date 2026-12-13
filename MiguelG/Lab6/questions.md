## 1.

## 2.

## 3.

QUESTION: Should each thread produce one output or two? Why?
We did 3 bitonic.cl for each step, single with only one thread, workgroup with one group and multi using many workgroup, the multi need to make the for loops of k and j outside the kernel and call to them from cpu, each thread  produce 2 output, one is the idx i and the other idx ixj

QUESTION: How many items can you handle in one workgroup?
1024 is the number of threads available fot the workgroup, 

QUESTION: What problem must be solved when you use more than one workgroup? How did you solve it?
principal problem is the sync of different groups, you cant, so with only one group i can use barrier and that solver the problem but with more i neede to get that part on the cpu

QUESTION: What time do you get? Difference to the CPU? What is the break even size? What can you expect for a parallel CPU version? (Your conclusions here may vary between the labs.)
with the 3 versions of bitonic we get i may say that the onegroup is faster with smaller groups (under 1024 number) but the milti one can do biggers numbers, in some cass cand number so higher than 100,000 with a much better velocity, 