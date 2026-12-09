# Searching and sorting

Search functions return true on success and write the first matching index to a non-null output pointer. On failure the index is unchanged. Binary search requires ascending sorted input. Arrays must contain at least n valid elements; NULL is permitted only when n is zero.

| Algorithm | Best time | Worst time | Auxiliary space |
|---|---|---|---|
| Linear search | O(1) | O(n) | O(1) |
| Binary search (first match) | O(log n) | O(log n) | O(1) |
| Insertion sort | O(n) | O(n²) | O(1) |
| Bubble sort (early exit) | O(n) | O(n²) | O(1) |
| Selection sort | O(n²) | O(n²) | O(1) |

## Dry run: insertion sort
Input: [5, 2, 4]
- Insert 2 before 5: [2, 5, 4]
- Insert 4 between 2 and 5: [2, 4, 5]

## Practice
1. Trace binary search for 7 in [1, 3, 5, 7, 9].
2. Explain why binary search requires sorted input.
3. Add tests for an array containing only duplicate values.
4. Explain why insertion sort and bubble sort are stable but selection sort generally is not.
