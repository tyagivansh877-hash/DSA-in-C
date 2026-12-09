#ifndef EXTENSIONS_H
#define EXTENSIONS_H
#include "advanced.h"
typedef struct Single { int value; struct Single *next; } Single;
bool single_push(Single **head,int value);
bool single_pop(Single **head,int *out);
void single_free(Single **head);
bool bst_delete(Tree **root,int key);
void bst_inorder(const Tree *root,void (*visit)(int));
typedef struct { int data[64]; size_t len; } Heap;
bool heap_push(Heap *h,int value);
bool heap_pop(Heap *h,int *out);
typedef struct { int keys[64]; unsigned char state[64]; } ProbeMap;
bool probe_insert(ProbeMap *h,int key);
bool probe_contains(const ProbeMap *h,int key);
bool probe_delete(ProbeMap *h,int key);
size_t gcd(size_t a,size_t b);
size_t lcs(const char *a,const char *b);
#endif
