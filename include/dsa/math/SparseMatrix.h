#pragma once
// Sparse matrix as a coordinate list of its non-zero elements. The elements
// must be in row-major order (by row, then by column). Indices are 0-based.
#include <iostream>
#include <stdexcept>

struct Element
{
	int i = 0; // row
	int j = 0; // column
	int x = 0; // value
};

struct Sparse
{
	int m = 0;   // rows
	int n = 0;   // columns
	int num = 0; // number of non-zero elements
	Element* ele = nullptr;
};

// Returns true if a comes before b in row-major order.
inline bool comesBefore(const Element& a, const Element& b)
{
	return a.i != b.i ? a.i < b.i : a.j < b.j;
}

// Reads a matrix from standard input into s. Any elements s already had are
// not freed. Throws std::runtime_error if the input is not a number, or
// std::invalid_argument if it does not describe a valid matrix; s is then
// left unchanged.
inline void create(Sparse* s)
{
	Sparse in;
	std::cout << "Enter dimensions: ";
	std::cin >> in.m >> in.n;
	std::cout << "Number of non-zero elements: ";
	if (!(std::cin >> in.num))
		throw std::runtime_error("create: expected a number");
	if (in.m < 0 || in.n < 0 || in.num < 0)
		throw std::invalid_argument("create: sizes must not be negative");

	std::cout << "Enter non-zero elements (row column value): ";
	in.ele = new Element[in.num];
	for (int k = 0; k < in.num; k++)
	{
		Element& e = in.ele[k];
		if (!(std::cin >> e.i >> e.j >> e.x))
		{
			delete[] in.ele;
			throw std::runtime_error("create: expected a number");
		}
		const bool inside = e.i >= 0 && e.i < in.m && e.j >= 0 && e.j < in.n;
		if (!inside || (k > 0 && !comesBefore(in.ele[k - 1], e)))
		{
			delete[] in.ele;
			throw std::invalid_argument("create: elements must be inside the matrix, "
			                            "in row-major order and without duplicates");
		}
	}
	*s = in;
}

// Prints the full matrix, zeros included.
inline void display(const Sparse& s)
{
	int k = 0;
	for (int i = 0; i < s.m; i++)
	{
		for (int j = 0; j < s.n; j++)
		{
			if (k < s.num && s.ele[k].i == i && s.ele[k].j == j)
				std::cout << s.ele[k++].x << " ";
			else
				std::cout << "0 ";
		}
		std::cout << "\n";
	}
}

// Returns the sum as a new matrix, which the caller frees with destroy().
// Throws std::invalid_argument if the dimensions differ.
inline Sparse* add(const Sparse* s1, const Sparse* s2)
{
	if (s1->m != s2->m || s1->n != s2->n)
		throw std::invalid_argument("add: matrix dimensions differ");

	Element* ele = new Element[s1->num + s2->num];
	int i = 0, j = 0, k = 0;
	while (i < s1->num && j < s2->num)
	{
		if (comesBefore(s1->ele[i], s2->ele[j]))
			ele[k++] = s1->ele[i++];
		else if (comesBefore(s2->ele[j], s1->ele[i]))
			ele[k++] = s2->ele[j++];
		else
		{
			ele[k] = s1->ele[i++];
			ele[k++].x += s2->ele[j++].x;
		}
	}
	while (i < s1->num)
		ele[k++] = s1->ele[i++];
	while (j < s2->num)
		ele[k++] = s2->ele[j++];
	return new Sparse{s1->m, s1->n, k, ele};
}

// Frees a matrix created with new, such as the result of add(), and sets the
// pointer to null.
inline void destroy(Sparse*& s)
{
	if (s)
		delete[] s->ele;
	delete s;
	s = nullptr;
}
