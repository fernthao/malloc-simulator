#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Free list is implemented as a linked list
typedef struct node{
	int freeat;
	int freesz;
	struct node* next;
} Node;

Node* freelistHead = NULL;

void insertAtStart(int freeat, int freesz) {
	Node* new = malloc(sizeof(Node));
	new->freeat = freeat;
	new->freesz = freesz;
	new->next = freelistHead;
	freelistHead = new;
}
void insertAtEnd(int freeat, int freesz) {
	Node* new = malloc(sizeof(Node));
	new->freeat = freeat;
	new->freesz = freesz;
	new->next = NULL;

	Node* current = freelistHead;
	if (current == NULL) {
		freelistHead = new;
		return;
	}

	while (current->next != NULL) {
		current = current->next;
	}
	current->next = new;
}

// When allocate, update free at and sz, append to free list
void allocateMem(int heap[], int size, int data) {
	Node* current = freelistHead;
	Node* prev = current;

	// Find a free block with sufficient size
	while (current != NULL && current->freesz < size) {
		prev = current;
		current = current->next;
	}
	if (current == NULL && current->freesz < size) {
		printf("Unable to find block of memory with sufficient size.");
		return;
	}

	// Fill data
	int i;
	for (i = current->freeat; i<size; i++) {
		heap[i] = data;
	}

	// Add remaining free memory of block to free list if exists
	if (current->freesz > size) {
		insertAtEnd(i+1, current->freesz - size);
	}

	// Delete allocated block off of free list
	if (prev == current) {
		Node* second = freelistHead->next;
		free(freelistHead);
		freelistHead = second;
	}
	else {
		Node* next = current->next;
		free(current);
		prev->next = next;
	}
}

// TODO: have a allocationList array to keep track of previous allocations
void freeMem(int heap[], int heapsize, int data) {
	int findex;
	for (int i=0; i < heapsize; i++) {
		if (heap[i] == data) {
			findex = i;
		}
	}
	int freeat = findex;
	while (heap[findex] == data) {
		heap[findex] = 0;
		findex++;
	}
	int freesz = findex - freeat;
	insertAtStart(freeat, freesz);
}

int main() {

	// Parameters
	const int MAXE = 20;
	const int MAXR = 9;
	const int HEAPSZ = 100;
	const double PROBF = 0.3;

	int heap[5000];
	int srandSwitch;

	// At start, all memory is free
	insertAtStart(0, HEAPSZ);

	// A switch for srand
	int a;
	printf("Srand switch? 1 for on, 0 for off: ");
	scanf("%d", &a);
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
		int size = ((double)rand()/RAND_MAX) * (MAXR-1) + 1;
		// Random block to free
		int freeData = ((double)rand()/RAND_MAX) * 8 + 1;

		// Allocate
		if(((double) rand()/RAND_MAX) > PROBF) {
			allocateMem(&heap[0], size, t%10);
			printf("t=%d\n*", t);
		}
		// Free
		else {
			freeMem(&heap[0], HEAPSZ, freeData);
			printf("Ft=%d\n*", t);
		}

		// Print heap and free list
		for (int i=1; i<HEAPSZ; i++) {
			if (heap[i] == 0) printf("_");
			else printf("%d", heap[i]);
		}
		printf("\n");

	}

	return 0;
}


