#include "dsa.h"
#include <assert.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
static void check_sort(void (*sort)(int *, size_t)) {
    int a[] = {5, -1, 5, 0, INT_MIN, INT_MAX};
    int expected[] = {INT_MIN, -1, 0, 5, 5, INT_MAX};
    sort(a, 6);
    assert(memcmp(a, expected, sizeof a) == 0);
    sort(a, 6);
    assert(memcmp(a, expected, sizeof a) == 0);
    int b[] = {3, 2, 1}; sort(b, 3);
    assert(b[0] == 1 && b[1] == 2 && b[2] == 3);
    sort(NULL, 0); sort(b, 1); assert(b[0] == 1);
}
int main(void) {
    check_sort(insertion_sort); check_sort(bubble_sort); check_sort(selection_sort);
    int a[] = {-2, 0, 3, 3, 9}; size_t i = 99;
    assert(linear_search(a, 5, 3, &i) && i == 2);
    assert(binary_search(a, 5, 3, &i) && i == 2);
    assert(binary_search(a, 5, -2, &i) && i == 0);
    assert(binary_search(a, 5, 9, &i) && i == 4);
    assert(!binary_search(a, 5, 4, &i));
    assert(!linear_search(a, 5, 4, &i));
    assert(!binary_search(NULL, 0, 1, &i));
    assert(!linear_search(NULL, 0, 1, &i));
    puts("All DSA tests passed.");
}
