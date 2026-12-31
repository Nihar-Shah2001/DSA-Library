#pragma once
// Singly linked list. An empty list is a null pointer.
#include <iostream>
#include <stdexcept>

struct LList
{
	long double data = 0;
	LList* next = nullptr;
};

// Returns the number of nodes.
inline int length(const LList* p)
{
	int l = 0;
	for (; p; p = p->next)
		l++;
	return l;
}

// Inserts x at the 0-based index, so index == length(first) appends.
// Throws std::out_of_range if index is not in [0, length].
inline void LLInsert(LList*& first, long double x, int index = 0)
{
	if (index < 0 || index > length(first))
		throw std::out_of_range("LLInsert: index out of range");

	LList** link = &first;
	for (int i = 0; i < index; i++)
		link = &(*link)->next;
	*link = new LList{x, *link};
}

// Prints the elements in order, each followed by a space.
inline void LLDisplay(const LList* p)
{
	for (; p; p = p->next)
		std::cout << p->data << " ";
}

// Returns the sum of the elements, 0 for an empty list.
inline long double sum(const LList* p)
{
	long double s = 0;
	for (; p; p = p->next)
		s += p->data;
	return s;
}

// Returns the largest element. Throws std::out_of_range if the list is empty.
inline long double Max(const LList* p)
{
	if (!p)
		throw std::out_of_range("Max: list is empty");

	long double max = p->data;
	for (p = p->next; p; p = p->next)
	{
		if (p->data > max)
			max = p->data;
	}
	return max;
}

// Returns true if key is in the list.
inline bool LLSearch(const LList* p, long double key)
{
	for (; p; p = p->next)
	{
		if (p->data == key)
			return true;
	}
	return false;
}

// Deletes the node at the 1-based index and returns its value.
// Throws std::out_of_range if index is not in [1, length].
inline long double LLDelete(LList*& root, int index)
{
	if (index < 1 || index > length(root))
		throw std::out_of_range("LLDelete: index out of range");

	LList** link = &root;
	for (int i = 1; i < index; i++)
		link = &(*link)->next;
	LList* node = *link;
	const long double x = node->data;
	*link = node->next;
	delete node;
	return x;
}

// Returns true if the elements are in ascending order. An empty list is sorted.
inline bool LLisSorted(const LList* p)
{
	for (; p && p->next; p = p->next)
	{
		if (p->next->data < p->data)
			return false;
	}
	return true;
}

// Removes adjacent duplicates, so a sorted list ends up with unique elements.
inline void LLRemoveDuplicate(LList* p)
{
	while (p && p->next)
	{
		LList* q = p->next;
		if (p->data == q->data)
		{
			p->next = q->next;
			delete q;
		}
		else
		{
			p = q;
		}
	}
}

// Reverses the list in place and updates the head.
inline void ReverseLL(LList*& head)
{
	LList* reversed = nullptr;
	while (head)
	{
		LList* next = head->next;
		head->next = reversed;
		reversed = head;
		head = next;
	}
	head = reversed;
}

// Merges two sorted lists and returns the head of the result. The nodes are
// reused, not copied: keep only the returned pointer, not p or q.
inline LList* MergeLL(LList* p, LList* q)
{
	LList* merged = nullptr;
	LList** tail = &merged;
	while (p && q)
	{
		LList*& smaller = q->data < p->data ? q : p;
		*tail = smaller;
		tail = &smaller->next;
		smaller = smaller->next;
	}
	*tail = p ? p : q;
	return merged;
}

// Frees every node and sets the head to null.
inline void destroy(LList*& head)
{
	while (head)
	{
		LList* next = head->next;
		delete head;
		head = next;
	}
}
