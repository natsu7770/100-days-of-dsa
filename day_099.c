#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pos;
    int speed;
    double time;
} Car;

int cmpPosDesc(const void *a, const void *b) {
    return ((Car *)b)->pos - ((Car *)a)->pos;
}

int main() {
    int target, n;
    scanf("%d %d", &target, &n);
    
    Car cars[n];
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &cars[i].pos, &cars[i].speed);
        cars[i].time = (double)(target - cars[i].pos) / cars[i].speed;
    }
    
    qsort(cars, n, sizeof(Car), cmpPosDesc);
    
    int fleets = 0;
    double maxTime = 0;
    
    for (int i = 0; i < n; i++) {
        if (cars[i].time > maxTime) {
            fleets++;
            maxTime = cars[i].time;
        }
    }
    
    printf("%d\n", fleets);
    
    return 0;
}