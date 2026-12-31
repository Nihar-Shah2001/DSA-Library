# Changelog

## 1.0.0 (unreleased)

### Breaking changes

- Headers are grouped into `linear/`, `nonlinear/` and `math/`, and three are renamed: `CircularLL.h` to `CircularLinkedList.h`, `BinaryTree.h` to `BinarySearchTree.h` and `Graphs.h` to `Graph.h`. `dsa/dsa.h` still includes everything.
- Errors now throw instead of returning `-1`, `0` or `NULL`, printing a message or being ignored. The README lists the exceptions.
- The headers no longer contain `using namespace std`. Add it to your own code if you relied on it.
- `MergeLL` returns the head of the merged list. Use that instead of the pointers you passed in.
- `ReverseLL` and the circular list's `Delete` take the head by reference and update it.
- `Delete` no longer has a default index. The default was never valid.
- `DisplayPoly` prints `3x^2 + 1x^0` instead of `3x2+1x0+`.
- `DFS` ends its output with a newline, like `BFS`.

### Added

- `destroy()` for every structure.
- `cmake --install` and `find_package(dsa)` support.
- Tests for every header, linting, and CI on Windows.

### Fixed

- The library did not compile with GCC.
- Deleting the head of a circular list left the caller with a dangling pointer, and nodes made with `new` were released with `free`.
- `UpTGet` read the wrong elements.
- `MergeLL` could lose the start of the merged list, and crashed on an empty list.
- `LLisSorted` returned false for sorted lists that start with a negative number.
- `enqueue` cut decimals off and leaked a node on every call.
- `BTreeInsert` leaked a node when given a duplicate, and `BFS` and `DFS` leaked their visited arrays.
- `ReverseLL` and the doubly linked list's `Delete` lost precision, and `ReverseLL` leaked memory.
- Displaying a sparse matrix read past the end of its elements and left out the space after non-zero values.
- Adding sparse matrices was allowed when only one of the two dimensions matched.
- `LLRemoveDuplicate` and the circular list's `Display` crashed on an empty list.
