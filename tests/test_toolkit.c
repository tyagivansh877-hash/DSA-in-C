#include "toolkit.h"
#include <assert.h>
#include <stdio.h>
static void count_frame(const int *a,size_t n,void *ctx) { (void)a; (void)n; ++*(size_t *)ctx; }
int main(void) {
    Network g={.n=4}; g.weight[0][1]=g.weight[1][0]=4; g.weight[0][2]=g.weight[2][0]=1;
    g.weight[2][1]=g.weight[1][2]=2; g.weight[1][3]=g.weight[3][1]=1;
    long long d[ROUTE_MAX],total; size_t p[ROUTE_MAX];
    assert(shortest_paths(&g,0,d,p)&&d[3]==4&&p[3]==1&&p[1]==2);
    assert(minimum_tree(&g,&total)&&total==4);
    g.n=5; assert(shortest_paths(&g,0,d,p)&&d[4]==NO_ROUTE); assert(!minimum_tree(&g,&total));
    assert(!shortest_paths(&g,5,d,p));
    int a[]={3,-2,3,0}; assert(counting_sort(a,4)); assert(a[0]==-2&&a[1]==0&&a[2]==3&&a[3]==3);
    int b[]={INT_MIN,INT_MAX}; assert(!counting_sort(b,2)); assert(b[0]==INT_MIN&&b[1]==INT_MAX);
    assert(counting_sort(NULL,0));
    int c[]={3,1,2}; size_t frames=0; trace_insertion(c,3,count_frame,&frames);
    assert(frames==3&&c[0]==1&&c[1]==2&&c[2]==3);
    puts("Toolkit tests passed.");
}
