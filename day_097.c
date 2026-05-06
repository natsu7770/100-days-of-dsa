#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int start;
    int end;
} Interval;

int cmpStart(const void *a, const void *b) {
    return ((Interval *)a)->start - ((Interval *)b)->start;
}

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

void heapifyUp(int heap[], int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if (heap[parent] <= heap[idx]) break;
        swap(&heap[parent], &heap[idx]);
        idx = parent;
    }
}

void heapifyDown(int heap[], int size, int idx) {
    while (1) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        
        if (left < size && heap[left] < heap[smallest]) smallest = left;
        if (right < size && heap[right] < heap[smallest]) smallest = right;
        
        if (smallest == idx) break;
        swap(&heap[idx], &heap[smallest]);
        idx = smallest;
    }
}

int main() {
    int n;
    scanf("%d", &n);
    
    Interval meetings[n];
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &meetings[i].start, &meetings[i].end);
    }
    
    qsort(meetings, n, sizeof(Interval), cmpStart);
    
    int heap[n];
    int size = 0;
    
    for (int i = 0; i < n; i++) {
        if (size > 0 && heap[0] <= meetings[i].start) {
            heap[0] = meetings[i].end;
            heapifyDown(heap, size, 0);
        } else {
            heap[size] = meetings[i].end;
            heapifyUp(heap, size);
            size++;
        }
    }
    
    printf("%d\n", size);
    
    return 0;
}