#pragma once
// Linked queue. The pointer is the front; an empty queue is a null pointer.
#include <iostream>
#include <stdexcept>

struct Queue
{
	long double data = 0;
	Queue* next = nullptr;
};

inline bool isEmpty(const Queue* q)
{
	return q == nullptr;
}

// Returns the last node of the queue, or r if the queue is empty.
inline Queue* rear(Queue* q, Queue* r = nullptr)
{
	for (; q; q = q->next)
		r = q;
	return r;
}

// Adds x at the rear. Takes linear time, because only the front is stored.
inline void enqueue(Queue*& q, long double x)
{
	Queue* t = new Queue{x, nullptr};
	if (isEmpty(q))
		q = t;
	else
		rear(q)->next = t;
}

// Removes the front element and returns it. Throws std::out_of_range if empty.
inline long double dequeue(Queue*& q)
{
	if (isEmpty(q))
		throw std::out_of_range("dequeue: queue is empty");

	Queue* t = q;
	const long double x = t->data;
	q = t->next;
	delete t;
	return x;
}

// Returns the front element without removing it. Throws std::out_of_range if empty.
inline long double peek(const Queue* q)
{
	if (isEmpty(q))
		throw std::out_of_range("peek: queue is empty");
	return q->data;
}

// Prints the elements from front to rear, each followed by a space.
inline void Display(const Queue* q)
{
	for (; q; q = q->next)
		std::cout << q->data << " ";
}

// Frees every node and leaves the queue empty.
inline void destroy(Queue*& q)
{
	while (!isEmpty(q))
		dequeue(q);
}
