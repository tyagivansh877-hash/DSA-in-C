#include "dsa.h"
bool linear_search(const int *a, size_t n, int key, size_t *index) {
    for (size_t i = 0; i < n; ++i) {
        if (a[i] == key) { *index = i; return true; }
    }
    return false;
}
bool binary_search(const int *a, size_t n, int key, size_t *index) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;
        else hi = mid;
    }
    if (lo < n && a[lo] == key) { *index = lo; return true; }
    return false;
}
void insertion_sort(int *a, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        int key = a[i]; size_t j = i;
        while (j > 0 && a[j-1] > key) { a[j] = a[j-1]; --j; }
        a[j] = key;
    }
}
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
void bubble_sort(int *a, size_t n) {
    for (size_t end = n; end > 1; --end) {
        bool changed = false;
        for (size_t j = 1; j < end; ++j)
            if (a[j-1] > a[j]) { swap(&a[j-1], &a[j]); changed = true; }
        if (!changed) break;
    }
}
void selection_sort(int *a, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        size_t min = i;
        for (size_t j = i+1; j < n; ++j) if (a[j] < a[min]) min = j;
        swap(&a[i], &a[min]);
    }
}
