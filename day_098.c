#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int end;
} Interval;

int cmpStart(const void *a, const void *b) {
    Interval *ia = (Interval *)a;
    Interval *ib = (Interval *)b;
    if (ia->start != ib->start) return ia->start - ib->start;
    return ia->end - ib->end;
}

int main() {
    int n;
    scanf("%d", &n);
    
    Interval intervals[n];
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &intervals[i].start, &intervals[i].end);
    }
    
    qsort(intervals, n, sizeof(Interval), cmpStart);
    
    Interval merged[n];
    int count = 0;
    
    merged[0] = intervals[0];
    
    for (int i = 1; i < n; i++) {
        if (intervals[i].start <= merged[count].end) {
            if (intervals[i].end > merged[count].end) {
                merged[count].end = intervals[i].end;
            }
        } else {
            count++;
            merged[count] = intervals[i];
        }
    }
    
    for (int i = 0; i <= count; i++) {
        printf("%d %d\n", merged[i].start, merged[i].end);
    }
    
    return 0;
}