#include "toolkit.h"
#include <stdint.h>
#include <stdlib.h>
bool shortest_paths(const Network *g,size_t start,long long dist[ROUTE_MAX],size_t parent[ROUTE_MAX]) {
    if(g->n>ROUTE_MAX || start>=g->n) return false;
    bool seen[ROUTE_MAX]={0};
    for(size_t i=0;i<g->n;++i) { dist[i]=NO_ROUTE; parent[i]=ROUTE_MAX; }
    dist[start]=0;
    for(size_t i=0;i<g->n;++i) {
        size_t u=ROUTE_MAX;
        for(size_t j=0;j<g->n;++j) if(!seen[j] && dist[j]!=NO_ROUTE && (u==ROUTE_MAX || dist[j]<dist[u])) u=j;
        if(u==ROUTE_MAX) break;
        seen[u]=true;
        for(size_t v=0;v<g->n;++v) {
            unsigned w=g->weight[u][v];
            if(w && !seen[v] && dist[u]<=LLONG_MAX-w && dist[u]+w<dist[v]) {
                dist[v]=dist[u]+w; parent[v]=u;
            }
        }
    }
    return true;
}
bool minimum_tree(const Network *g,long long *total) {
    if(!g->n || g->n>ROUTE_MAX) return false;
    for(size_t i=0;i<g->n;++i) for(size_t j=0;j<g->n;++j)
        if(g->weight[i][j]!=g->weight[j][i]) return false;
    bool seen[ROUTE_MAX]={0}; long long key[ROUTE_MAX],sum=0;
    for(size_t i=0;i<g->n;++i) key[i]=NO_ROUTE;
    key[0]=0;
    for(size_t i=0;i<g->n;++i) {
        size_t u=ROUTE_MAX;
        for(size_t j=0;j<g->n;++j) if(!seen[j] && key[j]!=NO_ROUTE && (u==ROUTE_MAX || key[j]<key[u])) u=j;
        if(u==ROUTE_MAX || sum>LLONG_MAX-key[u]) return false;
        seen[u]=true; sum+=key[u];
        for(size_t v=0;v<g->n;++v) if(!seen[v] && g->weight[u][v] && g->weight[u][v]<key[v]) key[v]=g->weight[u][v];
    }
    *total=sum; return true;
}
bool counting_sort(int *a,size_t n) {
    if(n<2) return true;
    int lo=a[0],hi=a[0];
    for(size_t i=1;i<n;++i) { if(a[i]<lo) lo=a[i]; if(a[i]>hi) hi=a[i]; }
    uintmax_t span=(uintmax_t)hi-(uintmax_t)lo;
    if(span>=1000000) return false;
    size_t k=(size_t)span+1;
    size_t *counts=calloc(k,sizeof *counts); if(!counts) return false;
    for(size_t i=0;i<n;++i) ++counts[(size_t)((uintmax_t)a[i]-(uintmax_t)lo)];
    size_t pos=0;
    for(size_t j=0;j<k;++j) while(counts[j]) { a[pos++]=(int)((long long)lo+(long long)j); --counts[j]; }
    free(counts); return true;
}
void trace_insertion(int *a,size_t n,Trace trace,void *ctx) {
    if(trace) trace(a,n,ctx);
    for(size_t i=1;i<n;++i) {
        int key=a[i]; size_t j=i;
        while(j && a[j-1]>key) { a[j]=a[j-1]; --j; }
        a[j]=key; if(trace) trace(a,n,ctx);
    }
}
