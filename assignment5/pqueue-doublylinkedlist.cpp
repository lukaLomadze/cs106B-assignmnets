/*************************************************************
 * File: pqueue-doublylinkedlist.cpp
 *
 * Implementation file for the DoublyLinkedListPriorityQueue
 * class.
 */
 
#include "pqueue-doublylinkedlist.h"
#include "error.h"

DoublyLinkedListPriorityQueue::DoublyLinkedListPriorityQueue() {
	sizeOfList = 0;
	first = NULL;
	last = NULL;
}

DoublyLinkedListPriorityQueue::~DoublyLinkedListPriorityQueue() {
	while (first != NULL) {
		Cell* tmp = first->next;
		delete first;
		first = tmp;
	}
}

int DoublyLinkedListPriorityQueue::size() {
	return sizeOfList;
}

bool DoublyLinkedListPriorityQueue::isEmpty() {
	return sizeOfList == 0;
}

void DoublyLinkedListPriorityQueue::enqueue(string value) {
	sizeOfList++;
	Cell* newMember = new Cell(value, NULL, NULL);
	if (first == NULL) {
		first = newMember;
		last = newMember;
		return;
	}
	newMember->next = first;
	first->prev = newMember;

	first = newMember;

}

string DoublyLinkedListPriorityQueue::peek() {
	if (isEmpty()) error("Queue is already empty");
	string tmp = first->value;
	for (Cell* curr = first->next; curr != NULL; curr = curr->next) {
		if (tmp > curr->value) tmp = curr->value;
	}
	return tmp;
}

string DoublyLinkedListPriorityQueue::dequeueMin() {
	if (isEmpty()) error("Queue is already empty");
	sizeOfList--;

	string tmp = first->value;
	Cell* tmpAdress = first;
	for (Cell* curr = first->next; curr != NULL; curr = curr->next) {
		if (tmp > curr->value) {
			tmp = curr->value;
			tmpAdress = curr;
		}
	}


	if (tmpAdress == first && tmpAdress == last ) {
		delete tmpAdress;
		first = NULL;
		last = NULL;
	}
	else if (tmpAdress == first) {
		first = tmpAdress->next;
		(tmpAdress->next)->prev = NULL;
		delete tmpAdress;

	}
	else if (tmpAdress == last) {
		last = tmpAdress->prev;
		(tmpAdress->prev)->next = NULL;
		delete tmpAdress;
	}
	else {
	(tmpAdress->prev)->next = tmpAdress->next;
	(tmpAdress->next)->prev = tmpAdress->prev;
	delete tmpAdress;

	}

	return tmp;
}

