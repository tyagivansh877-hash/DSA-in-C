#include "toolkit.h"
#include "dsa.h"
#include "advanced.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <errno.h>
static void frame(const int *a,size_t n,void *ctx) {
    size_t *step=ctx; printf("Step %zu:",(*step)++);
    for(size_t i=0;i<n;++i) printf(" %d",a[i]);
    puts("");
    for(size_t i=0;i<n;++i) { printf("%3d | ",a[i]); for(int j=0;j<a[i] && j<40;++j) putchar('#'); puts(""); }
}
static void visualize(void) { int a[]={8,3,6,1,5}; size_t step=0; trace_insertion(a,5,frame,&step); }
static int compare(const void *a,const void *b) { int x=*(const int *)a,y=*(const int *)b; return (x>y)-(x<y); }
static int benchmark(size_t n) {
    int *base=malloc(n*sizeof *base),*work=malloc(n*sizeof *work),*expected=malloc(n*sizeof *expected);
    if(!base || !work || !expected) { free(base); free(work); free(expected); return 1; }
    uint32_t state=42;
    for(size_t i=0;i<n;++i) { state=state*1664525u+1013904223u; base[i]=(int)(state%10000u); }
    memcpy(expected,base,n*sizeof *base); qsort(expected,n,sizeof *expected,compare);
    const char *names[]={"insertion","bubble","selection","quick","heap","merge","counting"};
    void (*sorts[])(int *,size_t)={insertion_sort,bubble_sort,selection_sort,quick_sort,heap_sort};
    puts("algorithm,n,mean_cpu_ms,trials");
    for(size_t j=0;j<7;++j) {
        double sum=0;
        for(int trial=0;trial<3;++trial) {
            memcpy(work,base,n*sizeof *base);
            clock_t begin=clock();
            bool ok=true;
            if(j<5) sorts[j](work,n); else if(j==5) ok=merge_sort(work,n); else ok=counting_sort(work,n);
            clock_t end=clock();
            if(!ok || begin==(clock_t)-1 || end==(clock_t)-1 || memcmp(work,expected,n*sizeof *work)) {
                fprintf(stderr,"Benchmark failed: %s\n",names[j]); free(base); free(work); free(expected); return 1;
            }
            sum+=1000.0*(double)(end-begin)/CLOCKS_PER_SEC;
        }
        printf("%s,%zu,%.6f,3\n",names[j],n,sum/3);
    }
    free(base); free(work); free(expected); return 0;
}
static int route(void) {
    Network g={.n=4};
    g.weight[0][1]=g.weight[1][0]=4; g.weight[0][2]=g.weight[2][0]=1;
    g.weight[2][1]=g.weight[1][2]=2; g.weight[1][3]=g.weight[3][1]=1;
    long long dist[ROUTE_MAX],total; size_t parent[ROUTE_MAX];
    if(!shortest_paths(&g,0,dist,parent) || !minimum_tree(&g,&total)) return 1;
    printf("Shortest route cost A to D: %lld\n",dist[3]);
    size_t path[ROUTE_MAX],len=0;
    for(size_t v=3;v!=ROUTE_MAX && len<ROUTE_MAX;v=parent[v]) path[len++]=v;
    while(len) { printf("%c",(int)('A'+path[--len])); if(len) printf(" -> "); } puts("");
    printf("Minimum network connection cost: %lld\n",total); return 0;
}
int main(int argc,char **argv) {
    if(argc==1) {
        char line[32];
        for(;;) {
            puts("1. Visualize insertion sort\n2. Benchmark (1000 integers)\n3. Route planner demo\n0. Exit");
            if(!fgets(line,sizeof line,stdin) || !strcmp(line,"0\n")) return 0;
            if(!strcmp(line,"1\n")) visualize();
            else if(!strcmp(line,"2\n")) { if(benchmark(1000)) return 1; }
            else if(!strcmp(line,"3\n")) { if(route()) return 1; }
            else puts("Choose 0, 1, 2 or 3.");
        }
    }
    if(argc==2 && !strcmp(argv[1],"visualize")) { visualize(); return 0; }
    if(argc==2 && !strcmp(argv[1],"route")) return route();
    if(argc==3 && !strcmp(argv[1],"benchmark")) {
        char *end; errno=0; unsigned long n=strtoul(argv[2],&end,10);
        if(!errno && end!=argv[2] && !*end && n>=1 && n<=20000) return benchmark((size_t)n);
    }
    fprintf(stderr,"Usage: %s [visualize | route | benchmark N (1..20000)]\n",argv[0]); return 2;
}
