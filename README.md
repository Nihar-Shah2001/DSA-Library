# DSA Library

[![CI](https://github.com/Nihar-Shah2001/DSA-Library/actions/workflows/ci.yml/badge.svg)](https://github.com/Nihar-Shah2001/DSA-Library/actions/workflows/ci.yml)

A header-only C++ library of classic data structures, written from scratch in a procedural style: linked lists, stacks, queues, binary search trees, packed matrices, graphs, polynomials and sparse matrices. I built it in 2022 to understand how each structure works under the hood, rather than reaching for the STL. The original project abstract is in [`docs/abstract.pdf`](docs/abstract.pdf).

## What's inside

| Header | Structure | Operations |
|---|---|---|
| `SinglyLinkedList.h` | Singly linked list | insert at index, delete, search, length, sum, max, reverse, is-sorted, remove duplicates, merge two sorted lists |
| `DoublyLinkedList.h` | Doubly linked list | insert, delete, length, reverse |
| `CircularLL.h` | Circular linked list | insert, delete, length, display |
| `Stack.h` | Stack (linked) | push, pop, peek, is-empty |
| `Queue.h` | Queue (linked) | enqueue, dequeue, peek, is-empty |
| `BinaryTree.h` | Binary search tree | insert, search, preorder / inorder / postorder traversal |
| `Matrix.h` | Packed matrices | diagonal, lower- and upper-triangular storage in a 1-D array |
| `Graphs.h` | Undirected graph | adjacency matrix stored as a packed lower triangle, BFS (using `Queue`), DFS (using `Stack`) |
| `Polynomial.h` | Polynomial | create, add, evaluate |
| `SparseMatrix.h` | Sparse matrix (coordinate list) | create, add, display |

`include/dsa/dsa.h` includes all of them.

## Build and run

Needs CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
./build/demo                                  # walks through every structure
ctest --test-dir build --output-on-failure    # runs the tests
```

To use the library in your own code, add `include/` to your include path:

```cpp
#include "dsa/dsa.h"

int main() {
    BTree* t = NULL;
    for (long double x : {30, 25, 50, 10, 28})
        BTreeInsert(t, x);
    Inorder(t);   // 10 25 28 30 50
}
```

## Example output

```
Binary search tree
  inorder   10 25 28 30 40 50 60
  preorder  30 25 10 28 50 40 60
  contains 28: true, contains 29: false

Graph (adjacency matrix stored as its lower triangle)
0 1 1 0 0
1 0 0 1 0
1 0 0 1 0
0 1 1 0 1
0 0 0 1 0
  BFS from 1: 1 2 3 4 5
  DFS from 1: 1 2 4 3 5
```

## Notes

- Indices follow the conventions of the original code: list insertion uses 0-based positions, deletion and matrix/graph access use 1-based positions.
- The structures manage raw pointers and don't free memory on destruction. This is a learning library, not a replacement for the STL.
- CI builds and tests on Linux and macOS with AddressSanitizer and UndefinedBehaviorSanitizer enabled.
