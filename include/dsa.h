#ifndef DSA_H
#define DSA_H
#include <stddef.h>
#include <stdbool.h>
bool linear_search(const int *a, size_t n, int key, size_t *index);
bool binary_search(const int *a, size_t n, int key, size_t *index);
void insertion_sort(int *a, size_t n);
void bubble_sort(int *a, size_t n);
void selection_sort(int *a, size_t n);
#endif
