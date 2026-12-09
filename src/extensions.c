#include "extensions.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
bool single_push(Single **head,int value) {
    Single *p=malloc(sizeof *p); if(!p) return false;
    *p=(Single){value,*head}; *head=p; return true;
}
bool single_pop(Single **head,int *out) {
    if(!*head) return false;
    Single *p=*head; *out=p->value; *head=p->next; free(p); return true;
}
void single_free(Single **head) { int x; while(single_pop(head,&x)) {} }
bool bst_delete(Tree **root,int key) {
    while(*root && (*root)->key!=key)
        root=key<(*root)->key?&(*root)->left:&(*root)->right;
    if(!*root) return false;
    Tree *p=*root;
    if(p->left && p->right) {
        Tree **s=&p->right;
        while((*s)->left) s=&(*s)->left;
        p->key=(*s)->key; p=*s; *s=p->right;
    } else *root=p->left?p->left:p->right;
    free(p); return true;
}
void bst_inorder(const Tree *root,void (*visit)(int)) {
    if(root) { bst_inorder(root->left,visit); visit(root->key); bst_inorder(root->right,visit); }
}
bool heap_push(Heap *h,int value) {
    if(h->len==64) return false;
    size_t i=h->len++;
    while(i && h->data[(i-1)/2]<value) { h->data[i]=h->data[(i-1)/2]; i=(i-1)/2; }
    h->data[i]=value; return true;
}
bool heap_pop(Heap *h,int *out) {
    if(!h->len) return false;
    *out=h->data[0]; int value=h->data[--h->len]; size_t i=0;
    while(i<h->len/2) {
        size_t c=2*i+1;
        if(c+1<h->len && h->data[c+1]>h->data[c]) ++c;
        if(h->data[c]<=value) break;
        h->data[i]=h->data[c]; i=c;
    }
    if(h->len) h->data[i]=value;
    return true;
}
static size_t slot(int key,size_t i) { return ((unsigned)key+i)%64u; }
bool probe_contains(const ProbeMap *h,int key) {
    for(size_t i=0;i<64;++i) {
        size_t j=slot(key,i);
        if(!h->state[j]) return false;
        if(h->state[j]==1 && h->keys[j]==key) return true;
    }
    return false;
}
bool probe_insert(ProbeMap *h,int key) {
    if(probe_contains(h,key)) return true;
    for(size_t i=0;i<64;++i) {
        size_t j=slot(key,i);
        if(h->state[j]!=1) { h->state[j]=1; h->keys[j]=key; return true; }
    }
    return false;
}
bool probe_delete(ProbeMap *h,int key) {
    for(size_t i=0;i<64;++i) {
        size_t j=slot(key,i);
        if(!h->state[j]) return false;
        if(h->state[j]==1 && h->keys[j]==key) { h->state[j]=2; return true; }
    }
    return false;
}
size_t gcd(size_t a,size_t b) { return b?gcd(b,a%b):a; }
/* Returns SIZE_MAX on allocation failure. */
size_t lcs(const char *a,const char *b) {
    size_t n=strlen(b);
    if(n>=SIZE_MAX/sizeof(size_t)) return SIZE_MAX;
    size_t *dp=calloc(n+1,sizeof *dp); if(!dp) return SIZE_MAX;
    for(;*a;++a) {
        size_t diag=0;
        for(size_t j=1;j<=n;++j) {
            size_t old=dp[j];
            if(*a==b[j-1]) dp[j]=diag+1;
            else if(dp[j-1]>dp[j]) dp[j]=dp[j-1];
            diag=old;
        }
    }
    size_t result=dp[n]; free(dp); return result;
}
