#pragma once
// Linked stack. An empty stack is a null pointer.
#include <iostream>
#include <stdexcept>

struct Stack
{
	long double data = 0;
	Stack* next = nullptr;
};

inline bool isEmpty(const Stack* st)
{
	return st == nullptr;
}

// Pushes x onto the top of the stack.
inline void push(Stack*& st, long double x)
{
	st = new Stack{x, st};
}

// Removes the top element and returns it. Throws std::out_of_range if empty.
inline long double pop(Stack*& st)
{
	if (isEmpty(st))
		throw std::out_of_range("pop: stack is empty");

	Stack* t = st;
	const long double x = t->data;
	st = t->next;
	delete t;
	return x;
}

// Returns the top element without removing it. Throws std::out_of_range if empty.
inline long double peek(const Stack* st)
{
	if (isEmpty(st))
		throw std::out_of_range("peek: stack is empty");
	return st->data;
}

// Prints the elements from top to bottom, each followed by a space.
inline void Display(const Stack* st)
{
	for (; st; st = st->next)
		std::cout << st->data << " ";
}

// Frees every node and leaves the stack empty.
inline void destroy(Stack*& st)
{
	while (!isEmpty(st))
		pop(st);
}
