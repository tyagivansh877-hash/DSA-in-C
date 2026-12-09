#ifndef TOOLKIT_H
#define TOOLKIT_H
#include <stdbool.h>
#include <stddef.h>
#include <limits.h>
#define ROUTE_MAX 32
#define NO_ROUTE LLONG_MAX
typedef struct { size_t n; unsigned weight[ROUTE_MAX][ROUTE_MAX]; } Network;
/* Zero weight denotes no edge. Positive weights only. */
bool shortest_paths(const Network *g,size_t start,long long dist[ROUTE_MAX],size_t parent[ROUTE_MAX]);
bool minimum_tree(const Network *g,long long *total);
bool counting_sort(int *a,size_t n);
typedef void (*Trace)(const int *,size_t,void *);
void trace_insertion(int *a,size_t n,Trace trace,void *ctx);
#endif
