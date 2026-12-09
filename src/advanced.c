#include "advanced.h"
#include <stdlib.h>
#include <stdint.h>
bool vector_push(Vector *v, int x) {
    if (v->len == v->cap) {
        if (v->cap > SIZE_MAX / sizeof(int) / 2) return false;
        size_t cap = v->cap ? v->cap * 2 : 4;
        int *p = realloc(v->data, cap * sizeof *p);
        if (!p) return false;
        v->data = p; v->cap = cap;
    }
    v->data[v->len++] = x; return true;
}
bool vector_pop(Vector *v, int *out) {
    if (!v->len) return false;
    *out = v->data[--v->len]; return true;
}
void vector_free(Vector *v) { free(v->data); *v = (Vector){0}; }
bool list_push(Node **head, int x) {
    Node *p = malloc(sizeof *p); if (!p) return false;
    *p = (Node){x, *head, NULL};
    if (*head) (*head)->prev = p;
    *head = p; return true;
}
bool list_pop(Node **head, int *out) {
    Node *p = *head; if (!p) return false;
    *out = p->value; *head = p->next;
    if (*head) (*head)->prev = NULL;
    free(p); return true;
}
void list_free(Node **head) { int x; while (list_pop(head, &x)) {} }
bool circular_push(Node **tail, int x) {
    Node *p = malloc(sizeof *p); if (!p) return false;
    *p = (Node){x, *tail ? (*tail)->next : p, NULL};
    if (*tail) (*tail)->next = p;
    *tail = p; return true;
}
bool circular_pop(Node **tail, int *out) {
    if (!*tail) return false;
    Node *p = (*tail)->next; *out = p->value;
    if (p == *tail) *tail = NULL; else (*tail)->next = p->next;
    free(p); return true;
}
bool enqueue(Queue *q, int x) {
    if (q->len == 64) return false;
    q->data[(q->head + q->len++) % 64] = x; return true;
}
bool dequeue(Queue *q, int *out) {
    if (!q->len) return false;
    *out = q->data[q->head]; q->head = (q->head + 1) % 64; --q->len; return true;
}
bool bst_insert(Tree **root, int key) {
    while (*root) {
        if ((*root)->key == key) return true;
        root = key < (*root)->key ? &(*root)->left : &(*root)->right;
    }
    Tree *p = malloc(sizeof *p); if (!p) return false;
    *p = (Tree){key, NULL, NULL}; *root = p; return true;
}
bool bst_contains(const Tree *root, int key) {
    while (root && root->key != key) root = key < root->key ? root->left : root->right;
    return root != NULL;
}
void bst_free(Tree *root) { if (root) { bst_free(root->left); bst_free(root->right); free(root); } }
static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }
static void sift(int *a, size_t n, size_t i) {
    while (i < n / 2) {
        size_t child = 2*i+1;
        if (child+1 < n && a[child+1] > a[child]) ++child;
        if (a[i] >= a[child]) break;
        swap(a+i, a+child); i = child;
    }
}
void heap_sort(int *a, size_t n) {
    for (size_t i=n/2; i>0; --i) sift(a,n,i-1);
    while (n>1) { swap(a,a+--n); sift(a,n,0); }
}
void quick_sort(int *a, size_t n) {
    while (n>1) {
        size_t p=0; int pivot=a[n-1];
        for (size_t i=0;i<n-1;++i) if (a[i]<pivot) { swap(a+i,a+p); ++p; }
        swap(a+p,a+n-1);
        if (p<n-p-1) { quick_sort(a,p); a+=p+1; n-=p+1; }
        else { quick_sort(a+p+1,n-p-1); n=p; }
    }
}
static void merge_rec(int *a,int *tmp,size_t n) {
    if (n<2) return;
    size_t m=n/2,i=0,j=m,k=0;
    merge_rec(a,tmp,m); merge_rec(a+m,tmp+m,n-m);
    while(i<m && j<n) tmp[k++]=a[i]<=a[j]?a[i++]:a[j++];
    while(i<m) tmp[k++]=a[i++];
    while(j<n) tmp[k++]=a[j++];
    for(i=0;i<n;++i) a[i]=tmp[i];
}
bool merge_sort(int *a,size_t n) {
    if(n<2) return true;
    if(n>SIZE_MAX/sizeof(int)) return false;
    int *tmp=malloc(n*sizeof *tmp); if(!tmp) return false;
    merge_rec(a,tmp,n); free(tmp); return true;
}
static size_t bucket(int key) { return (unsigned)key % 64u; }
bool hash_insert(Hash *h,int key) {
    for(size_t i=0;i<64;++i) {
        size_t j=(bucket(key)+i)%64;
        if(!h->used[j] || h->keys[j]==key) { h->used[j]=true; h->keys[j]=key; return true; }
    }
    return false;
}
bool hash_contains(const Hash *h,int key) {
    for(size_t i=0;i<64;++i) {
        size_t j=(bucket(key)+i)%64;
        if(!h->used[j]) return false;
        if(h->keys[j]==key) return true;
    }
    return false;
}
size_t bfs(const Graph *g,size_t start,size_t out[32]) {
    if(g->n>32 || start>=g->n) return 0;
    bool seen[32]={0}; size_t head=0,len=1;
    out[0]=start; seen[start]=true;
    while(head<len) {
        size_t u=out[head++];
        for(size_t v=0;v<g->n;++v) if(g->edge[u][v]&&!seen[v]) { seen[v]=true; out[len++]=v; }
    }
    return len;
}
static void visit(const Graph *g,size_t u,bool *seen,size_t *out,size_t *len) {
    seen[u]=true; out[(*len)++]=u;
    for(size_t v=0;v<g->n;++v) if(g->edge[u][v]&&!seen[v]) visit(g,v,seen,out,len);
}
size_t dfs(const Graph *g,size_t start,size_t out[32]) {
    if(g->n>32 || start>=g->n) return 0;
    bool seen[32]={0}; size_t len=0; visit(g,start,seen,out,&len); return len;
}
unsigned long long factorial(unsigned n) { if(n>20) return 0; return n<2?1:n*factorial(n-1); }
unsigned long long fibonacci(unsigned n) {
    if(n>93) return 0;
    unsigned long long a=0,b=1;
    for(unsigned i=0;i<n;++i) { unsigned long long t=a+b; a=b; b=t; }
    return a;
}
