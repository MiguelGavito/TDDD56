## Lab 3 answers
Miguel Gavito
Maël Houpline

### Dot product

#### Question 1.1

SkePU has a fused MapReduce in order to manage memory more efficiently than what is possible with seperated Map and Reduce.
For instance, it probably makes possible ping pong memory or other specific implementations (reuse of shared memory etc).
And no need to copy output to the CPU memory etc.

#### Question 1.2

Using separate Map and Reduce may allow multiple Map before the Reduce. For only one Map, tests shows that seperate Map and Reduce tends to be slower (except for CPU for some reason, so separated have a point), so no performance reason to use them separately.

#### Question 1.3
cd .. &&   /home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/bin/dotproduct 100 Cuda
Time Combined: 2.1e-05 seconds.
Time Separate: 2.6e-05 seconds.
Result Combined: 200
Result Separate: 200

cd .. &&   /home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/bin/dotproduct 100 CPU
Time Combined: 0 seconds.
Time Separate: 1e-06 seconds.
Result Combined: 200
Result Separate: 200

cd .. &&   /home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/bin/dotproduct 100 OpenCL
Time Combined: 0.000101 seconds.
Time Separate: 0.00011 seconds.
Result Combined: 200
Result Separate: 200

cd .. &&   /home/maeho187/Documents/TDDD56/TDDD56/MaelH/lab3/Lab6_2026/programs/bin/dotproduct 100 OpenMP
Time Combined: 0.000103 seconds.
Time Separate: 0.000112 seconds.
Result Combined: 200
Result Separate: 200

No better solution overall : CPU is the slowest for large inputs, but the fastest for small inputs.
Backend choice should depend on input size.

#### Question 1.4

In the following, the measurements have been recorded with input size = 1000000000.

CPU : around 1.54 seconds for combined, around 0.83 seconds for separated.
OpenMP : around 0.11 seconds for combined, 0.26 for separated.
OpenCL : 0.03 seconds for combined, 0.062 for separated.
Cuda : Same as OpenCL.

Using median eliminates outlier values so we have a more realistic result. As seen in previous labs, sometimes execution time is way higher than the median.

### Averaging filters

#### Question 2.1

Separable averaging filter : time divided by 3 compared to unified averaging filter.
Similar execution times for separable gaussian filter.
This is faster because it does less computations : let n = (2\*radius+1) the length of the filtering box, unified filtering does n\*\*2 computations while separable does 2\*n computations.

### Median filter

#### Question 3.1

Data parallel skeletons are a really good fit for the median filter. All outputs are processed independantly from other outputs, they depend just on the input window.

#### Question 3.2

In the following, we will analyze the implementation with pixels histogram.
The instructions are :
* Array and len initialization : data independant
* Histogram construction : a little data dependant since array access time depends on the index
* Median computation : highly data dependant because of the while loop
* Output assignment : data independant

The data dependancy of the while loop in the median computation makes automatic vectorization and GPU warp less efficient. Some threads will finish their execution faster than others, leading to idle threads waiting.

### Performance debugging with trace visualization

#### Question 4.1

Since operations are processed in parallel, the output cannot be put inside the input buffer, otherwise it may affect surroundings computations. Therefore it needs an output buffer, that becomes the input buffer for the next iteration after a sync.

#### Question 4.2

The problematic node is the only red node, taking more than 1ms to execute, the first call to countActiveCells on the CPU. The slow time may happen because the output data needs to be copied from GPU to CPU memory for the first time, taking a long time.

#### Question 4.3

This performance issue can be fixed by setting the run backend of the countActiveCells mapReduce to the GPU.
