# Additional DSA operations

All containers must be zero-initialized; pointers and output arguments must be valid. Free singly linked lists with single_free and trees with bst_free.

| Operation | Time | Auxiliary space |
|---|---|---|
| Singly linked head push/pop | O(1) | O(1) per operation |
| BST deletion | O(h) | O(1) |
| BST inorder traversal | O(n) | O(h) |
| Max heap push/pop | O(log n) | O(1) |
| Hash insert/search/delete | O(1) expected, O(capacity) worst | O(1) per operation |
| Euclidean GCD | O(log min(a,b)) for positive inputs | Same recursion stack |
| Longest common subsequence | O(mn) | O(n) |

## Dry runs
- Singly list: push 10, then 20 gives 20 -> 10 -> NULL. Pop returns 20.
- BST deletion: root 5, children 2 and 8, with 6 left of 8. Replace 5 with successor 6, remove old 6. Inorder: 2,6,8.
- Max heap: insert 3,7,5 gives [7,3,5]. Pop 7, move 5 to root: [5,3].
- Hash: keys 1 and 65 collide. Delete 1 using a tombstone; search for 65 must continue past the tombstone.
- GCD: (48,18) -> (18,12) -> (12,6) -> (6,0), result 6.
- LCS: A=ABC, B=AC. DP rows (including empty prefix): [0,0,0], [0,1,1], [0,1,1], [0,1,2]. Answer 2.

## Practice
Implement postorder traversal, a min heap, and reconstruct an LCS string. Heap and hash capacity is 64. LCS returns SIZE_MAX on allocation failure.
