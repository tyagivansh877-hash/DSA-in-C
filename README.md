# DSA Toolkit & Algorithm Visualizer (C11)

[![C tests](https://github.com/tyagivansh877-hash/DSA-in-C/actions/workflows/ci.yml/badge.svg)](https://github.com/tyagivansh877-hash/DSA-in-C/actions/workflows/ci.yml)

Beginner-friendly C11 algorithms and data structures with tests, complexity analysis and dry runs.

## Toolkit features
- Interactive terminal menu and ASCII insertion-sort visualization
- Reproducible seven-algorithm CPU-time benchmark with correctness checks and CSV output
- Dijkstra shortest paths and Prim minimum spanning tree with a fictional route-planning demo
- Counting sort with bounded range and negative integer support
- AddressSanitizer and UndefinedBehaviorSanitizer target

```sh
make app
./build/dsa_toolkit
./build/dsa_toolkit visualize
./build/dsa_toolkit benchmark 1000
./build/dsa_toolkit route
make sanitize CC=clang
```

[Toolkit guide, complexity and benchmark methodology](docs/toolkit.md)

## Implemented
- Linear and binary search; insertion, bubble and selection sort
- Dynamic vector and LIFO stack; doubly and circular linked lists; ring queue
- Merge sort, quicksort and heap sort
- Binary search tree insertion and search
- Linear probing hash table; adjacency-matrix BFS and DFS
- Recursive factorial and rolling dynamic programming Fibonacci

## Run locally
```sh
git clone https://github.com/tyagivansh877-hash/DSA-in-C.git
cd DSA-in-C
make test
```
GitHub Actions runs all four test suites and CLI smoke tests with GCC and Clang on pushes and pull requests, plus a Clang sanitizer job.

## Study notes
- [Searching and sorting](docs/searching-and-sorting.md)
- [Advanced data structures and algorithms](docs/advanced.md)

## Layout
`include/` interfaces, `src/` implementations, `tests/` assertions, `docs/` learning notes, `app/` terminal application.

## Nine learning phases
1. Searching and basic sorting
2. Arrays, pointers and dynamic memory (dynamic vector)
3. Singly, doubly and circular linked lists
4. Stack and ring queue
5. Merge, quick and heap sort
6. BST insertion, search, deletion, inorder traversal and max heap priority queue
7. Linear probing with tombstone deletion
8. Graph BFS and DFS (adjacency matrix)
9. Recursion and dynamic programming (factorial, GCD, Fibonacci, LCS)

[Extension notes and dry runs](docs/extensions.md)

Further exercises: adjacency lists, balanced trees, additional traversals and dynamic programming problems.

This is an AI-assisted learning project. Review, run and understand the code before presenting it as your own work.
