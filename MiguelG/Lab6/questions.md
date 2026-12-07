### Part 1
Question: How is the communication between the host and the graphic card handled?

Question: What function executes your kernel?

Question: How does the kernel know what element to work on?

### Part 2
QUESTION: What timing did you get for your GPU reduction? Compare it to the CPU version.

QUESTION: Try larger data size. On what size does the GPU version get faster, or at least comparable, to the CPU?

QUESTION: How can you optimize this further? You should know at least one way.

### Part 3
QUESTION: Should each thread produce one output or two? Why?

QUESTION: How many items can you handle in one workgroup?

QUESTION: What problem must be solved when you use more than one workgroup? How did you solve it?

QUESTION: What time do you get? Difference to the CPU? What is the break even size? What can you expect for a parallel CPU version? (Your conclusions here may vary between the labs.)

#### Step 6
(QUESTION: How can you use local memory to optimize? Did your multiple block solution change?)

(QUESTION: How did your execution time change when using local memory?)

