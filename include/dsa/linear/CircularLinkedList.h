#pragma once
// Circular singly linked list: the last node points back to the head.
// An empty list is a null pointer.
#include <iostream>
#include <stdexcept>

struct CircularLL
{
	long double data = 0;
	CircularLL* next = nullptr;
};

// Prints the elements once around, starting at the head, followed by a newline.
inline void Display(const CircularLL* Head)
{
	if (Head)
	{
		const CircularLL* p = Head;
		do
		{
			std::cout << p->data << " ";
			p = p->next;
		} while (p != Head);
	}
	std::cout << "\n";
}

// Returns the number of nodes.
inline int Length(const CircularLL* Head)
{
	if (!Head)
		return 0;

	int len = 0;
	const CircularLL* p = Head;
	do
	{
		len++;
		p = p->next;
	} while (p != Head);
	return len;
}

// Inserts x at the 0-based index, so index == Length(Head) appends.
// Throws std::out_of_range if index is not in [0, Length].
inline void CircularLLInsert(CircularLL*& Head, long double x, int index)
{
	const int len = Length(Head);
	if (index < 0 || index > len)
		throw std::out_of_range("CircularLLInsert: index out of range");

	if (!Head)
	{
		Head = new CircularLL{x, nullptr};
		Head->next = Head;
		return;
	}

	// The node before index 0 is the last one, len - 1 steps from the head.
	const int steps = index == 0 ? len - 1 : index - 1;
	CircularLL* prev = Head;
	for (int i = 0; i < steps; i++)
		prev = prev->next;
	prev->next = new CircularLL{x, prev->next};
	if (index == 0)
		Head = prev->next;
}

// Deletes the node at the 1-based index and returns its value.
// Throws std::out_of_range if index is not in [1, Length].
inline long double Delete(CircularLL*& Head, int index)
{
	const int len = Length(Head);
	if (index < 1 || index > len)
		throw std::out_of_range("Delete: index out of range");

	// The node before the head is the last one, len - 1 steps from the head.
	const int steps = index == 1 ? len - 1 : index - 2;
	CircularLL* prev = Head;
	for (int i = 0; i < steps; i++)
		prev = prev->next;

	CircularLL* node = prev->next;
	const long double x = node->data;
	prev->next = node->next;
	if (len == 1)
		Head = nullptr;
	else if (index == 1)
		Head = node->next;
	delete node;
	return x;
}

// Frees every node and sets the head to null.
inline void destroy(CircularLL*& Head)
{
	if (!Head)
		return;

	CircularLL* p = Head->next;
	while (p != Head)
	{
		CircularLL* next = p->next;
		delete p;
		p = next;
	}
	delete Head;
	Head = nullptr;
}
