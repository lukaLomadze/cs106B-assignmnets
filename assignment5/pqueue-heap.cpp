/*************************************************************
 * File: pqueue-heap.cpp
 *
 * Implementation file for the HeapPriorityQueue
 * class.
 */
 
#include "pqueue-heap.h"
#include "error.h"
#include <iostream>

HeapPriorityQueue::HeapPriorityQueue() {
	sizeOfArray = 31;
	numberOfElems = 0;
	first = new string[sizeOfArray];
	for (int i = 0; i < sizeOfArray; i++) {
		first[i] = "";
	}
}
HeapPriorityQueue::~HeapPriorityQueue() {
	delete[] first;
}
int HeapPriorityQueue::size() {
	return numberOfElems;
}
bool HeapPriorityQueue::isEmpty() {
	return numberOfElems == 0;
}
// This bubble-up method swaps two memeber 
void HeapPriorityQueue::up(string value) {
int tmp = numberOfElems;
	while (true) {
		int parent = (tmp - 1) / 2;
		if (parent>=0 &&value >= first[parent]) {
			break;
		}
		else {
			swap(first[parent], first[tmp]);
		}
		tmp = parent;
	}
}
void HeapPriorityQueue::enqueue(string value) {
	if (sizeOfArray == numberOfElems) {
		growArray(2 * sizeOfArray);
	}
	first[numberOfElems] = value;
	up(value);
	numberOfElems++;
}

// growArray - this method resizes our array.
void HeapPriorityQueue::growArray(int size) {
	string* newArray = new string[size];
	for (int i = 0; i < min(sizeOfArray, size) ; i++) newArray[i] = first[i];
	for (int i = min(sizeOfArray, size); i < size ; i++) newArray[i] = "";
	delete[] first;
	sizeOfArray = size;
	first = newArray;
}
string HeapPriorityQueue::peek() {
	if (isEmpty()) error("Queue is empty");
	return first[0];
}
string HeapPriorityQueue::dequeueMin() {
	if (isEmpty()) error("Queue is empty"); 
	swap(first[0], first[numberOfElems - 1]);
	string ans = first[numberOfElems - 1];
	first[numberOfElems - 1] = "";
	numberOfElems--;
	down();
	return ans;
}
// This bubble-dpwn method swaps two memeber 
void HeapPriorityQueue::down() {
	int tmp = 0;
	while (true) {
		int child = getMinChild(tmp);
		if (first[child] >= first[tmp]) {
			break;
		}
		else {
			swap(first[child], first[tmp]);
		}
		tmp = child;
	}
	if (sizeOfArray > 31 && numberOfElems < sizeOfArray / 2) growArray(sizeOfArray / 2);
}

// this method return lexicographly min child
int HeapPriorityQueue::getMinChild(int& tmp) {
	if (2 * tmp + 2 > numberOfElems  ) return tmp;
	else if (2 * tmp + 2 == numberOfElems  ) return 2 * tmp + 1;
	else if (first[2 * tmp + 1] < first[2 * tmp + 2]) {
		return 2 * tmp + 1;
	}
	else return 2 * tmp + 2;

}