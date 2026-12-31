#pragma once
// Undirected graph. Its adjacency matrix is symmetric, so only the lower
// triangle is stored, in a Matrix. Vertices are numbered from 1.
#include "../linear/Queue.h"
#include "../linear/Stack.h"
#include "../math/Matrix.h"
#include <iostream>
#include <stdexcept>
#include <vector>

// Sets the graph from the lower triangle of its adjacency matrix, row by row.
inline void setGraph(Matrix* m, const double A[], int vertices)
{
	LowTSet(m, A, vertices);
}

// Reads the lower triangle of the adjacency matrix from standard input.
// Throws std::runtime_error on bad input and leaves the graph unchanged.
inline void setGraph(Matrix* m, int vertices)
{
	checkSize(vertices);
	std::vector<double> A;
	for (int i = 1; i <= vertices; i++)
	{
		for (int j = 1; j <= i; j++)
		{
			double x = 0;
			std::cout << "Vertex A[" << i << "," << j << "] : ";
			if (!(std::cin >> x))
				throw std::runtime_error("setGraph: expected a number");
			A.push_back(x);
		}
	}
	setGraph(m, A.data(), vertices);
}

// Returns the weight of the edge between i and j, 0 if there is none.
inline double GetGraph(const Matrix* m, int i, int j)
{
	return i >= j ? LowTGet(m, i, j) : LowTGet(m, j, i);
}

// Prints the full adjacency matrix.
inline void DisplayGraph(const Matrix* m)
{
	const int vertices = triangleSize(m);
	for (int i = 1; i <= vertices; i++)
	{
		for (int j = 1; j <= vertices; j++)
			std::cout << GetGraph(m, i, j) << " ";
		std::cout << "\n";
	}
}

// Prints the vertices reachable from vertex in breadth-first order, then a newline.
// Throws std::out_of_range if vertex is not in the graph.
inline void BFS(const Matrix* m, int vertex)
{
	const int vertices = triangleSize(m);
	checkIndex(vertex, vertex, vertices);

	std::vector<bool> visited(vertices + 1);
	Queue* Q = nullptr;
	visited[vertex] = true;
	enqueue(Q, vertex);
	while (!isEmpty(Q))
	{
		const int u = static_cast<int>(dequeue(Q));
		std::cout << u << " ";
		for (int v = 1; v <= vertices; v++)
		{
			if (GetGraph(m, u, v) != 0 && !visited[v])
			{
				visited[v] = true;
				enqueue(Q, v);
			}
		}
	}
	std::cout << "\n";
}

// Prints the vertices reachable from vertex in depth-first order, then a newline.
// Throws std::out_of_range if vertex is not in the graph.
inline void DFS(const Matrix* m, int vertex)
{
	const int vertices = triangleSize(m);
	checkIndex(vertex, vertex, vertices);

	std::vector<bool> visited(vertices + 1);
	Stack* stk = nullptr;
	push(stk, vertex);
	while (!isEmpty(stk))
	{
		const int u = static_cast<int>(pop(stk));
		if (visited[u])
			continue;
		visited[u] = true;
		std::cout << u << " ";

		// Push in descending order so that the lowest neighbour is visited first.
		for (int v = vertices; v >= 1; v--)
		{
			if (GetGraph(m, u, v) != 0 && !visited[v])
				push(stk, v);
		}
	}
	std::cout << "\n";
}
