#include <stdio.h>
#include <stdbool.h>

bool isPossible(int arr[], int n, int k, long long maxTime) {
    int paintersRequired = 1;
    long long currentSum = 0;
    
    for (int i = 0; i < n; i++) {
        if (arr[i] > maxTime) {
            return false;
        }
        
        if (currentSum + arr[i] > maxTime) {
            paintersRequired++;
            currentSum = arr[i];
            
            if (paintersRequired > k) {
                return false;
            }
        } else {
            currentSum += arr[i];
        }
    }
    
    return true;
}

long long findMinTime(int arr[], int n, int k) {
    if (k > n) {
        return -1;
    }
    
    long long sum = 0;
    int max = 0;
    
    for (int i = 0; i < n; i++) {
        sum += arr[i];
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    
    long long low = max;
    long long high = sum;
    long long result = -1;
    
    while (low <= high) {
        long long mid = low + (high - low) / 2;
        
        if (isPossible(arr, n, k, mid)) {
            result = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    
    return result;
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    
    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    printf("%lld\n", findMinTime(arr, n, k));
    
    return 0;
}