#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void allocate(int* heap, int start, int size, int data) {
	for (int i=start; i < start+size; i++) {
		heap[i] = data;
	}
}

// TOASK: is this sufficient, or should i have a allocationList array to keep track of previous allocations
void free(int* heap, int heapsize, int data) {
	int findex;
	for (int i=0; i < heapsize; i++) {
		if (heap[i] == data) {
			findex = i;
		}
	}
	while (heap[findex] == data) {
		heap[findex] = 0;
		findex++;
	}
}

int main() {

	// Parameters
	const int MAXE = 1000;
	const int MAXR = 9;
	const int HEAPSZ = 5000;
	const int PROBF = 0.3;

	int heap[5000];
	int freeatlist[5000];
	int freeszlist[5000];
	int srandSwitch;

	// At start, all memory is free
	freeatlist[0] = 1;
	freeszlist[0] = HEAPSZ;

	// A switch for srand
	int a;
	printf("Srand switch? 1 for on, 0 for off: ");
	scanf("%d", a);
	switch (a) {
		case 0:
			srandSwitch = 0;
			break;
		case 1:
			srandSwitch = 1;
			break;
		default:
			fputs("Invalid input.", stderr);
			exit(-1);
			break;
	}
	if (srandSwitch) srand(time(NULL)); // TOASK: run this once for whole program or once per rand() call

	// Simulator
	for (int t=1; t <= MAXE; t++) {

		// Random memory block size
		int size = (rand()/RAND_MAX)*MAXR;
		// Random block to free
		int freeData = (rand()/RAND_MAX)*9;


		if((rand()/RAND_MAX) > PROBF) {
			// Allocate
			int allocateStart;
			for (int i=0; i<freeszlist; i++) {
				if (freeszlist[i] >= size) {
					allocate(&heap, freeatlist[i]-1, size, t%10);
				}
			}

		}
		else {
			// Free
			free(heap, HEAPSZ, freeData);
		}
	}

	return 0;
}


