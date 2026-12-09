# Advanced DSA study notes

Initialize containers with {0}. Pass valid non-null output pointers. Release allocated vectors, lists and trees after use. Circular lists are drained using circular_pop. The vector doubles capacity and also acts as a LIFO stack. The doubly linked list can be traversed forward as a singly linked list; a separate singly linked implementation is a future exercise.

| Topic | Time | Auxiliary space |
|---|---|---|
| Vector push | Amortized O(1), worst O(n) | O(n) storage |
| Stack pop / list head insert or remove | O(1) | O(1) per operation |
| Circular list append / remove | O(1) | O(1) per operation |
| Ring queue enqueue / dequeue | O(1) | O(1) per operation |
| BST search / insert | O(h), worst O(n) | O(1) iterative |
| Heap sort | O(n log n) worst | O(1) |
| Quick sort | O(n log n) average, O(n²) worst | O(log n) stack |
| Merge sort | O(n log n) | O(n) |
| Linear probing | O(1) expected at low load, O(capacity) worst | O(capacity) storage |
| BFS / DFS adjacency matrix | O(V²) worst | O(V) excluding matrix |
| Factorial | O(n) | O(n) stack |
| Fibonacci rolling DP | O(n) | O(1) |

## Dry runs
- Vector: push 10, 20, pop returns 20; length becomes 1.
- Doubly linked list: push 10 then 20 gives 20 <-> 10.
- Circular list: append 10 then 20; tail points to 20 and tail.next to 10. Pop returns 10.
- Queue: enqueue 10 then 20; dequeue returns 10.
- BST: insert 5, 2, 8; 2 is left child and 8 is right child.
- Heap sort: [2, 5, 1] becomes max heap [5, 2, 1], then [1, 2, 5], then sorted [1, 2, 5].
- Quick sort: [4, 1, 3] pivot 3, partition gives [1, 3, 4].
- Merge sort: [4, 1, 3, 2] splits into [4, 1] and [3, 2], sorts each, merges to [1, 2, 3, 4].
- Hash: 1 and 65 both hash to slot 1; 65 probes slot 2.
- Graph edges 0->1, 0->2, 1->3: BFS 0,1,2,3; DFS 0,1,3,2.
- Factorial: 4! = 4 * 3 * 2 * 1 = 24.
- Fibonacci: F(0)=0, F(1)=1; rolling values 0,1,1,2,3,5.

## Limits and exercises
Queue and hash capacity 64, graph maximum 32 vertices. Hash deletion is not implemented. BST is unbalanced and recursive cleanup uses O(h) stack. Factorial accepts 0–20; Fibonacci accepts 0–93; larger inputs return 0. Implement a separate singly linked list, BST deletion, heap priority queue, hash deletion with tombstones and adjacency-list traversal as practice.
