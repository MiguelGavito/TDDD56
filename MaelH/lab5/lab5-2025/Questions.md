## Part 1 and 2
QUESTION: How much data did you put in shared memory?
block is 16 x 16 threads
filter size is 7 x 7, 3 in each side
each pixel has 3 bytes (RGB)

we load 22 x 22, each tile has 484 pixels and 1452 bytes because each pixel are 3 bytes.

QUESTION: What was your strategy for copying to shared memory?
we do a for loop writing the pixel and jumping with the number of threads so thread 0 do pixel 0 and then 256 and if we have 255 threads for example.

QUESTION: How much data does each thread copy to shared memory?
some copy 2 pixels and other 1.

4 like a cross

QUESTION: How did you handle the necessary overlap between the blocks?
each block load its own region and neighbors, there are som repeated data between blocks but htey dont comunicate with each other.

QUESTION: If we would like to increase the block size, about how big blocks would be safe to use in this case? Why?
you can do a bigger one but with a biggest blocks there is more repeat infromation between blocks , 32 x 32 works but is not safe to asume more fast than 16 x 16

QUESTION: How much speedup did you get over the naive version? For what filter size?

Filter size 7x7
Little speedup compared to naive

16 block size
1.961856 ms shared
2.334944 ms naive 


QUESTION: Did you use coalescing to improve performance, or some other improvement? What did you do?
yeah, there is a very visibe improve in perfomance, just the correct order

## Part 3 
QUESTION: How much speedup did you get over the non-separated? For what filter size?
a little more fastere than the naive and low pass one
Filter size 7x7
2.2 ms separable
2.4 ms naive

## Part 4
QUESTION: Compare the visual result to that of the box filter. Is the image LP-filtered with the weighted kernel noticeably better?
pretty much, even with a more slim filter the image is well. 

QUESTION: What was the difference in time to a box filter of somewhat equivalent size (7x7)?
similar to separable

QUESTION: If you want to make a weighted kernel customizable by weights from the host, how would you deliver the weights to the GPU?
would allocate some memory to a matrix (array) and that would be a variable of the gpu function,

## Part 5
QUESTION: What kind of algorithm did you implement for finding the median?
Quickselect

QUESTION: What filter size was best for reducing noise?
11x11 is cool
QUESTION (non-mandatory): Compare the result of the separable and full median filters.

QUESTION (non-mandatory): Compare the difference in performance of the separable and full median filters.

./filter_naive img1-noisy.ppm
