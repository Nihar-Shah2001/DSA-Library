#pragma once
// Doubly linked list. An empty list is a null pointer.
#include <iostream>
#include <stdexcept>

struct DoublyLL
{
	DoublyLL* prev = nullptr;
	long double data = 0;
	DoublyLL* next = nullptr;
};

// Prints the elements in order, followed by a newline.
inline void Display(const DoublyLL* p)
{
	for (; p; p = p->next)
		std::cout << p->data << " ";
	std::cout << "\n";
}

// Returns the number of nodes.
inline int Length(const DoublyLL* p)
{
	int len = 0;
	for (; p; p = p->next)
		len++;
	return len;
}

// Inserts x at the 0-based index, so index == Length(Head) appends.
// Throws std::out_of_range if index is not in [0, Length].
inline void Insert(DoublyLL*& Head, int index, long double x)
{
	if (index < 0 || index > Length(Head))
		throw std::out_of_range("Insert: index out of range");

	DoublyLL* prev = nullptr;
	DoublyLL* next = Head;
	for (int i = 0; i < index; i++)
	{
		prev = next;
		next = next->next;
	}

	DoublyLL* t = new DoublyLL{prev, x, next};
	if (next)
		next->prev = t;
	if (prev)
		prev->next = t;
	else
		Head = t;
}

// Deletes the node at the 1-based index and returns its value.
// Throws std::out_of_range if index is not in [1, Length].
inline long double Delete(DoublyLL*& Head, int index)
{
	if (index < 1 || index > Length(Head))
		throw std::out_of_range("Delete: index out of range");

	DoublyLL* p = Head;
	for (int i = 1; i < index; i++)
		p = p->next;

	if (p->prev)
		p->prev->next = p->next;
	else
		Head = p->next;
	if (p->next)
		p->next->prev = p->prev;

	const long double x = p->data;
	delete p;
	return x;
}

// Reverses the list in place and updates the head.
inline void Reverse(DoublyLL*& Head)
{
	DoublyLL* p = Head;
	while (p)
	{
		DoublyLL* next = p->next;
		p->next = p->prev;
		p->prev = next;
		Head = p;
		p = next;
	}
}

// Frees every node and sets the head to null.
inline void destroy(DoublyLL*& Head)
{
	while (Head)
	{
		DoublyLL* next = Head->next;
		delete Head;
		Head = next;
	}
}
