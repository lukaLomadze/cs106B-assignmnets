/*************************************************************
 * File: pqueue-vector.cpp
 *
 * Implementation file for the VectorPriorityQueue
 * class.
 */

#include "pqueue-vector.h"
#include "error.h"

VectorPriorityQueue::VectorPriorityQueue() {
	queue = Vector<string>();
}

VectorPriorityQueue::~VectorPriorityQueue() {
	
}

int VectorPriorityQueue::size() {
	return queue.size();
}

bool VectorPriorityQueue::isEmpty() {

	return queue.isEmpty();
}

void VectorPriorityQueue::enqueue(string value) {
	queue.add(value);
}

string VectorPriorityQueue::peek() {
	if (queue.isEmpty()) error("Queue is already empty!");
	string	low = queue[0];
	for (int i = 1; i < queue.size(); i++) if (low > queue[i]) low = queue[i];
	return low;
}

string VectorPriorityQueue::dequeueMin() {
	if (queue.isEmpty()) error("Queue is already empty!");
	int index = 0;
	string low = queue[0];
	for (int i = 1; i < queue.size(); i++) {
		if (low > queue[i]) {
			index = i;
			low = queue[i];
		}
	}
	queue.remove(index);

	return low;
}

