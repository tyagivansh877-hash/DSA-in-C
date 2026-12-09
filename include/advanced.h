#ifndef ADVANCED_H
#define ADVANCED_H
#include <stdbool.h>
#include <stddef.h>
typedef struct { int *data; size_t len, cap; } Vector;
bool vector_push(Vector *v, int x);
bool vector_pop(Vector *v, int *out);
void vector_free(Vector *v);
typedef struct Node { int value; struct Node *next, *prev; } Node;
bool list_push(Node **head, int x);
bool list_pop(Node **head, int *out);
void list_free(Node **head);
bool circular_push(Node **tail, int x);
bool circular_pop(Node **tail, int *out);
typedef struct { int data[64]; size_t head, len; } Queue;
bool enqueue(Queue *q, int x);
bool dequeue(Queue *q, int *out);
typedef struct Tree { int key; struct Tree *left, *right; } Tree;
bool bst_insert(Tree **root, int key);
bool bst_contains(const Tree *root, int key);
void bst_free(Tree *root);
void heap_sort(int *a, size_t n);
void quick_sort(int *a, size_t n);
bool merge_sort(int *a, size_t n);
typedef struct { int keys[64]; bool used[64]; } Hash;
bool hash_insert(Hash *h, int key);
bool hash_contains(const Hash *h, int key);
typedef struct { bool edge[32][32]; size_t n; } Graph;
size_t bfs(const Graph *g, size_t start, size_t out[32]);
size_t dfs(const Graph *g, size_t start, size_t out[32]);
unsigned long long factorial(unsigned n);
unsigned long long fibonacci(unsigned n);
#endif
