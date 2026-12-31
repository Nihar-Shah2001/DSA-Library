#pragma once
// Diagonal and triangular matrices that store only their non-zero part, row by
// row, in a 1-D array. Element access is 1-based.
#include <iostream>
#include <stdexcept>

struct Matrix
{
	int n = 0; // number of stored elements, not the dimension
	double* A = nullptr;
};

// Number of elements in a triangle with the given number of rows.
inline int triangleCount(int size)
{
	return size * (size + 1) / 2;
}

// Dimension of the triangular matrix m, the inverse of triangleCount.
inline int triangleSize(const Matrix* m)
{
	int size = 0;
	while (triangleCount(size) < m->n)
		size++;
	return size;
}

// Throws std::out_of_range unless i and j are both in [1, size].
inline void checkIndex(int i, int j, int size)
{
	if (i < 1 || i > size || j < 1 || j > size)
		throw std::out_of_range("matrix index out of range");
}

// Replaces the stored elements with a copy of the first count values of A.
inline void setElements(Matrix* m, const double A[], int count)
{
	double* copy = new double[count];
	for (int i = 0; i < count; i++)
		copy[i] = A[i];
	delete[] m->A;
	m->A = copy;
	m->n = count;
}

// Throws std::invalid_argument if size is negative.
inline void checkSize(int size)
{
	if (size < 0)
		throw std::invalid_argument("matrix size must not be negative");
}

// Sets a size x size diagonal matrix from its diagonal.
inline void DSet(Matrix* m, const double A[], int size)
{
	checkSize(size);
	setElements(m, A, size);
}

inline double DGet(const Matrix* m, int i, int j)
{
	checkIndex(i, j, m->n);
	return i == j ? m->A[i - 1] : 0;
}

inline void DDisplay(const Matrix* m)
{
	for (int i = 1; i <= m->n; i++)
	{
		for (int j = 1; j <= m->n; j++)
			std::cout << DGet(m, i, j) << " ";
		std::cout << "\n";
	}
}

// Sets a size x size lower-triangular matrix from its size * (size + 1) / 2
// elements on and below the diagonal, row by row.
inline void LowTSet(Matrix* m, const double A[], int size)
{
	checkSize(size);
	setElements(m, A, triangleCount(size));
}

inline double LowTGet(const Matrix* m, int i, int j)
{
	checkIndex(i, j, triangleSize(m));
	return i >= j ? m->A[triangleCount(i - 1) + j - 1] : 0;
}

inline void LowTDisplay(const Matrix* m)
{
	const int size = triangleSize(m);
	for (int i = 1; i <= size; i++)
	{
		for (int j = 1; j <= size; j++)
			std::cout << LowTGet(m, i, j) << " ";
		std::cout << "\n";
	}
}

// Sets a size x size upper-triangular matrix from its size * (size + 1) / 2
// elements on and above the diagonal, row by row.
inline void UpTSet(Matrix* m, const double A[], int size)
{
	checkSize(size);
	setElements(m, A, triangleCount(size));
}

inline double UpTGet(const Matrix* m, int i, int j)
{
	const int size = triangleSize(m);
	checkIndex(i, j, size);
	// Rows i to size form a smaller triangle, so row i starts right before it.
	return i <= j ? m->A[m->n - triangleCount(size - i + 1) + j - i] : 0;
}

inline void UpTDisplay(const Matrix* m)
{
	const int size = triangleSize(m);
	for (int i = 1; i <= size; i++)
	{
		for (int j = 1; j <= size; j++)
			std::cout << UpTGet(m, i, j) << " ";
		std::cout << "\n";
	}
}

// Frees a matrix created with new and sets the pointer to null.
inline void destroy(Matrix*& m)
{
	if (m)
		delete[] m->A;
	delete m;
	m = nullptr;
}
