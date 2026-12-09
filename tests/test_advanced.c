#include "advanced.h"
#include <assert.h>
#include <stdio.h>
static void sorted(int *a,size_t n) { for(size_t i=1;i<n;++i) assert(a[i-1]<=a[i]); }
int main(void) {
    Vector v={0}; int x;
    for(int i=0;i<100;++i) assert(vector_push(&v,i));
    for(int i=99;i>=0;--i) assert(vector_pop(&v,&x)&&x==i);
    assert(!vector_pop(&v,&x)); vector_free(&v);
    Node *head=NULL; assert(list_push(&head,1)); assert(list_push(&head,2));
    assert(head->next->prev==head); assert(list_pop(&head,&x)&&x==2); list_free(&head);
    Node *tail=NULL; assert(circular_push(&tail,1)); assert(circular_push(&tail,2));
    assert(circular_pop(&tail,&x)&&x==1); assert(circular_pop(&tail,&x)&&x==2); assert(!tail);
    Queue q={0}; for(int i=0;i<64;++i) assert(enqueue(&q,i));
    assert(!enqueue(&q,99)); assert(dequeue(&q,&x)&&x==0); assert(enqueue(&q,64));
    for(int i=1;i<=64;++i) assert(dequeue(&q,&x)&&x==i);
    assert(!dequeue(&q,&x));
    Tree *t=NULL; assert(bst_insert(&t,5)); assert(bst_insert(&t,2)); assert(bst_insert(&t,8));
    assert(bst_contains(t,2)&&!bst_contains(t,3)); bst_free(t);
    int a[]={5,-1,2,2,0},b[]={5,-1,2,2,0},c[]={5,-1,2,2,0};
    heap_sort(a,5); quick_sort(b,5); assert(merge_sort(c,5)); sorted(a,5); sorted(b,5); sorted(c,5);
    for(size_t i=0;i<5;++i) assert(a[i]==b[i]&&b[i]==c[i]);
    heap_sort(NULL,0); quick_sort(NULL,0); assert(merge_sort(NULL,0));
    Hash h={0}; assert(hash_insert(&h,1)); assert(hash_insert(&h,65)); assert(hash_insert(&h,-1));
    assert(hash_contains(&h,65)&&hash_contains(&h,-1)&&!hash_contains(&h,129));
    Graph g={.n=4}; g.edge[0][1]=g.edge[0][2]=g.edge[1][3]=true;
    size_t out[32]; assert(bfs(&g,0,out)==4&&out[2]==2&&out[3]==3);
    assert(dfs(&g,0,out)==4&&out[2]==3&&out[3]==2);
    assert(factorial(5)==120&&factorial(21)==0&&fibonacci(10)==55);
    puts("Advanced DSA tests passed.");
}
