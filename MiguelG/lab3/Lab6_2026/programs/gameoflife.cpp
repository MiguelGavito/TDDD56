/**************************
** TDDD56 Lab 3
***************************
** Author:
** August Ernstsson
**************************/

#include <utility>

#include <skepu>
#include <skepu-lib/io.hpp>
#include <skepu-lib/randomize.hpp>

// User function for cell state update
char automaton2D(skepu::Region2D<char> r, skepu::Mat<char> updateRules)
{
	float newval = 0;
	for (int i = -r.oi; i <= r.oi; ++i)
		for (int j = -r.oj; j <= r.oj; ++j)
			if (!(i == 0 && j == 0))
				newval += r(i, j) ? 1 : 0;
	return updateRules(r(0, 0), newval) ? 1 : 0;
}

// User functions for population counting
int char_to_int(char val) { return val; }
int counter(int lhs, int rhs) { return lhs + rhs; }

// User function for copying a population
char copy_cell(char val) { return val; }


int main(int argc, char *argv[])
{
	if (argc < 4)
	{
		skepu::io::cout << "Usage: " << argv[0] << " height width iterations\n";
		exit(1);
	}
	
	// Parameters
	const int height = atoi(argv[1]);
	const int width = atoi(argv[2]);
	const int iters = atoi(argv[3]);

	// Backend specifications
	auto cpuSpec = skepu::BackendSpec{"OpenMP"};
	auto gpuSpec = skepu::BackendSpec{"OpenCL"};
	
	// Skeleton instance for updating the cell population
	auto update = skepu::MapOverlap(automaton2D);
	update.setOverlap(1, 1);
	update.setEdgeMode(skepu::Edge::Pad);
	update.setPad(0);
	update.setBackend(gpuSpec); // MapOverlaps are fast on the GPU!
	
	// Skeleton instance for counting the number of active cells
	auto countActiveCells = skepu::MapReduce(char_to_int, counter);
	countActiveCells.setBackend(cpuSpec); // Reductions are fast on the CPU!
	
	// Skeleton instance for copying a population to the other buffer
	auto copyDomain = skepu::Map(copy_cell);
	copyDomain.setBackend(gpuSpec);
	
	// Data structures for the cell population domain
	skepu::Matrix<char> domainA(height, width, "Domain A");
	skepu::Matrix<char> domainB(height, width, "Domain B");
	
	// Initialize cell domain
	skepu::randomize::uniform(domainA, 0, 1);
	
	// Snapshot of the state, for SkeVU (nothing, unless the program is built with the flags in the comment)
	SKEPU_TRACE_SNAPSHOT(domainA); // make TRACE=1 TRACE_SNAPSHOTS=1
	int actives = 0;
	
	// The new population is made in domainB and copied back to domainA
	for (size_t i = 0; i < iters; ++i)
	{
		SKEPU_TRACE_SCOPE("Iteration");   // a region in the trace around what one loop iteration does
		
		// The update rules: the new state of a cell from its state (the row) and its number of neighbors (the column)
		skepu::Matrix<char> updateRules(2, 9, "Update rules");
		skepu::external([&] {
			// Each empty cell with three neighbors becomes populated.
			updateRules(0, 3) = true;
			
			// Each populated cell with two or three neighbors survives.
			updateRules(1, 2) = true;
			updateRules(1, 3) = true;
		}, skepu::write(updateRules));
		
		update(domainB, domainA, updateRules);
		copyDomain(domainA, domainB);
		
		actives = countActiveCells(domainA);
		skepu::io::cout << "Active cells after iteration " << (i+1) << " = " << actives << "\n";
		
		SKEPU_TRACE_SNAPSHOT(domainA); // make TRACE=1 TRACE_SNAPSHOTS=1
	}
	
	return 0;
}

