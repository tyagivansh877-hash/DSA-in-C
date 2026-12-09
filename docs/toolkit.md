# Toolkit and terminal visualizer

Run make app, then ./build/dsa_toolkit for an interactive menu. The visualizer shows insertion-sort passes using ASCII bars. The route demo models four fictional nodes and uses Dijkstra for shortest routes and Prim for minimum network connection cost. It is not a real geographic routing service.

## Complexity
Dijkstra and Prim use adjacency matrices: O(V²) time, O(V) auxiliary space excluding the matrix. Positive weights only; zero denotes no edge. Prim requires symmetric weights and a connected graph. Maximum 32 nodes.
Counting sort: O(n+k) time and O(k) space; k is the value range, capped at one million. It supports negative integers and rejects excessive ranges without modifying input. The integer-only implementation does not preserve record identity.
Insertion trace: O(n²) algorithm time plus callback/output cost.

## Benchmark methodology
Run ./build/dsa_toolkit benchmark 1000. Seven sorting algorithms receive identical deterministic pseudo-random inputs. Each is timed over three trials using C clock() CPU time, excluding input copying and correctness checks. Every output is compared against qsort. Results are CSV and depend on hardware, compiler and timer resolution; tiny inputs may measure zero. Quadratic sorts are deliberately capped at 20000 elements. No claimed speedups or precomputed numbers.

## Dry run
Route A-C-B-D has weights 1+2+1=4; direct A-B-D costs 5. Prim chooses A-C, C-B, B-D for total 4.
Counting sort [-2,3,0,3] uses offsets from -2; counts for -2,0,3 are 1,1,2. Output [-2,0,3,3].

## Practice
Add a custom input parser, an adjacency-list implementation, AVL rotations and radix sort. Compare benchmark results on sorted and reversed arrays.
