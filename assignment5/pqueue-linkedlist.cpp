/*************************************************************
 * File: pqueue-linkedlist.cpp
 *
 * Implementation file for the LinkedListPriorityQueue
 * class.
 */
 
#include "pqueue-linkedlist.h"
#include "error.h"

LinkedListPriorityQueue::LinkedListPriorityQueue() {
	sizeOfList = 0;
	first = NULL;
}

LinkedListPriorityQueue::~LinkedListPriorityQueue() {
	while (first != NULL) {
		Cell* tmp = first->adress;
		delete first;
		first = tmp;
	}
	


}

int LinkedListPriorityQueue::size() {
	return sizeOfList;
}

bool LinkedListPriorityQueue::isEmpty() {
	return sizeOfList == 0;
}

void LinkedListPriorityQueue::enqueue(string value) {
	Cell* newMember = new Cell(value, NULL);
	sizeOfList++;
	if (first == NULL || value < first->value) {
		newMember->adress = first;
		first = newMember;
	}else {
		Cell* tmp = first;
		for (Cell* curr = first; curr != NULL; curr = curr->adress) {
			if (value < curr->value)break;
			tmp = curr;
		}
		newMember->adress = tmp->adress;
		tmp->adress = newMember;
	}

}

string LinkedListPriorityQueue::peek() {
	if (isEmpty()) error("Queue is already empty");
	return first->value;
}

string LinkedListPriorityQueue::dequeueMin() {
	if (isEmpty()) error("Queue is already empty");
	sizeOfList--;
	Cell* tmp = first;
	first = first->adress;
	string ans = tmp->value;
	delete tmp;
	
	return ans;
}

