#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int val;
    int idx;
} Pair;

int cmp(const void *a, const void *b) {
    Pair *pa = (Pair *)a;
    Pair *pb = (Pair *)b;
    if (pa->val != pb->val) return pa->val - pb->val;
    return pa->idx - pb->idx;
}

void update(int bit[], int n, int idx) {
    while (idx <= n) {
        bit[idx]++;
        idx += idx & -idx;
    }
}

int query(int bit[], int idx) {
    int sum = 0;
    while (idx > 0) {
        sum += bit[idx];
        idx -= idx & -idx;
    }
    return sum;
}

int main() {
    int n;
    scanf("%d", &n);
    
    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    Pair pairs[n];
    for (int i = 0; i < n; i++) {
        pairs[i].val = arr[i];
        pairs[i].idx = i;
    }
    
    qsort(pairs, n, sizeof(Pair), cmp);
    
    int rank[n];
    for (int i = 0; i < n; i++) {
        rank[pairs[i].idx] = i + 1;
    }
    
    int bit[n + 1];
    for (int i = 0; i <= n; i++) bit[i] = 0;
    
    int result[n];
    
    for (int i = n - 1; i >= 0; i--) {
        result[i] = query(bit, rank[i] - 1);
        update(bit, n, rank[i]);
    }
    
    for (int i = 0; i < n; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");
    
    return 0;
}