#include "extensions.h"
#include <assert.h>
#include <stdio.h>
static int values[8]; static size_t count;
static void record(int x) { values[count++]=x; }
int main(void) {
    int x; Single *s=NULL;
    assert(!single_pop(&s,&x)); assert(single_push(&s,1)); assert(single_push(&s,2));
    assert(single_pop(&s,&x)&&x==2); single_free(&s); assert(!s);
    Tree *t=NULL; assert(bst_insert(&t,5)); assert(bst_insert(&t,2)); assert(bst_insert(&t,8)); assert(bst_insert(&t,6));
    assert(bst_delete(&t,5)); assert(!bst_contains(t,5)); assert(!bst_delete(&t,99));
    bst_inorder(t,record); assert(count==3&&values[0]==2&&values[1]==6&&values[2]==8);
    assert(bst_delete(&t,8)); assert(bst_delete(&t,2)); assert(bst_delete(&t,6)); assert(!t);
    Heap h={0}; for(int i=0;i<64;++i) assert(heap_push(&h,i));
    assert(!heap_push(&h,64)); for(int i=63;i>=0;--i) assert(heap_pop(&h,&x)&&x==i);
    assert(!heap_pop(&h,&x));
    ProbeMap m={0}; assert(probe_insert(&m,1)); assert(probe_insert(&m,65));
    assert(probe_delete(&m,1)); assert(probe_contains(&m,65)); assert(!probe_contains(&m,1));
    assert(probe_insert(&m,129)); assert(probe_contains(&m,129)); assert(!probe_delete(&m,1));
    assert(gcd(48,18)==6); assert(gcd(0,5)==5);
    assert(lcs("ABCBDAB","BDCABA")==4); assert(lcs("","abc")==0); assert(lcs("abc","abc")==3);
    puts("Extension tests passed.");
}
