#include <stdio.h>
#include <stdbool.h>

// Check if it's possible to allocate books such that
// no student gets more than 'maxPages' pages
bool isPossible(int arr[], int n, int m, int maxPages) {
    int studentsRequired = 1;
    int currentSum = 0;
    
    for (int i = 0; i < n; i++) {
        // If a single book has more pages than maxPages, it's impossible
        if (arr[i] > maxPages) {
            return false;
        }
        
        // If adding current book exceeds maxPages, assign to new student
        if (currentSum + arr[i] > maxPages) {
            studentsRequired++;
            currentSum = arr[i];
            
            // If students required exceed available students
            if (studentsRequired > m) {
                return false;
            }
        } else {
            currentSum += arr[i];
        }
    }
    
    return true;
}

// Find minimum possible value of maximum pages
int findPages(int arr[], int n, int m) {
    // Edge cases
    if (m > n) {
        return -1; // Not enough books for each student
    }
    
    int sum = 0;
    int max = 0;
    
    // Calculate total sum and find maximum single book
    for (int i = 0; i < n; i++) {
        sum += arr[i];
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    
    // Binary search between max (at least one book) and sum (all books to one student)
    int low = max;
    int high = sum;
    int result = -1;
    
    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        if (isPossible(arr, n, m, mid)) {
            // If possible, try for a smaller maximum
            result = mid;
            high = mid - 1;
        } else {
            // If not possible, need to increase the maximum
            low = mid + 1;
        }
    }
    
    return result;
}

int main() {
    int n, m;
    
    // Read input
    scanf("%d %d", &n, &m);
    
    int arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    
    int result = findPages(arr, n, m);
    printf("%d\n", result);
    
    return 0;
}