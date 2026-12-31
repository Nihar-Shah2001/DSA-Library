# DSA Library

[![CI](https://github.com/Nihar-Shah2001/DSA-Library/actions/workflows/ci.yml/badge.svg)](https://github.com/Nihar-Shah2001/DSA-Library/actions/workflows/ci.yml)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A header-only C++ library of classic data structures, written from scratch in a procedural style: linked lists, stacks, queues, binary search trees, packed matrices, graphs, polynomials and sparse matrices. I built it in 2022 to understand how each structure works under the hood, rather than reaching for the STL. The original project abstract is in [`docs/abstract.pdf`](docs/abstract.pdf).

## What's inside

| Header | Structure | Operations |
|---|---|---|
| `linear/SinglyLinkedList.h` | Singly linked list | insert at index, delete, search, length, sum, max, reverse, is-sorted, remove duplicates, merge two sorted lists |
| `linear/DoublyLinkedList.h` | Doubly linked list | insert, delete, length, reverse, display |
| `linear/CircularLinkedList.h` | Circular linked list | insert, delete, length, display |
| `linear/Stack.h` | Stack (linked) | push, pop, peek, is-empty, display |
| `linear/Queue.h` | Queue (linked) | enqueue, dequeue, peek, is-empty, display |
| `nonlinear/BinarySearchTree.h` | Binary search tree | insert, search, preorder / inorder / postorder traversal |
| `math/Matrix.h` | Packed matrices | diagonal, lower- and upper-triangular storage in a 1-D array |
| `nonlinear/Graph.h` | Undirected graph | adjacency matrix stored as a packed lower triangle, BFS (using `Queue`), DFS (using `Stack`) |
| `math/Polynomial.h` | Polynomial | create, add, evaluate, display |
| `math/SparseMatrix.h` | Sparse matrix (coordinate list) | create, add, display |

Paths are relative to `include/dsa/`. `dsa.h` includes all of them, or include just the one you need, e.g. `#include "dsa/linear/Stack.h"`.

## Project layout

```
include/dsa/
  dsa.h         includes everything
  linear/       linked lists, stack, queue
  nonlinear/    binary search tree, graph
  math/         packed and sparse matrices, polynomials
examples/       demo program
tests/          one test per header, mirroring include/dsa/
scripts/        linting
docs/           original project abstract
```

## Build and run

Needs CMake 3.16+ and a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build
./build/examples/demo                         # walks through every structure
ctest --test-dir build --output-on-failure    # runs the tests
```

To use the library in your own code, add `include/` to your include path, or use CMake:

```cmake
add_subdirectory(DSA-Library)
target_link_libraries(your_target PRIVATE dsa::dsa)
```

After `cmake --install build`, `find_package(dsa)` works in place of `add_subdirectory`.

Then:

```cpp
#include "dsa/dsa.h"

int main() {
    BTree* t = nullptr;
    for (long double x : {30, 25, 50, 10, 28})
        BTreeInsert(t, x);
    Inorder(t);   // 10 25 28 30 50
    destroy(t);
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

## Errors and memory

Invalid calls throw a standard exception:

| Exception | Thrown for |
|---|---|
| `std::out_of_range` | an index or vertex that doesn't exist, or `pop`, `dequeue`, `peek` or `Max` on an empty structure |
| `std::invalid_argument` | negative sizes, mismatched dimensions, or terms and elements entered out of order |
| `std::runtime_error` | keyboard input that isn't a number |

The structures are raw pointers, so nothing is freed automatically. Call `destroy(x)` when you're done with one: it frees the memory and sets the pointer to null.

## Notes

- List insertion uses 0-based positions. List deletion, packed matrices and graphs use 1-based positions. Sparse matrices are 0-based.
- This is a learning library, not a replacement for the STL.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md) for setup, conventions and how to add a data structure. Changes are listed in [CHANGELOG.md](CHANGELOG.md).

## License

[MIT](LICENSE)
