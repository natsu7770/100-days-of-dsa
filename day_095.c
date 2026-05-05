#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    double data;
    struct Node *next;
} Node;

void insertSorted(Node **head, double val) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = val;
    
    if (*head == NULL || (*head)->data >= val) {
        newNode->next = *head;
        *head = newNode;
        return;
    }
    
    Node *curr = *head;
    while (curr->next != NULL && curr->next->data < val) {
        curr = curr->next;
    }
    
    newNode->next = curr->next;
    curr->next = newNode;
}

int main() {
    int n;
    scanf("%d", &n);
    
    double arr[n];
    for (int i = 0; i < n; i++) {
        scanf("%lf", &arr[i]);
    }
    
    Node *buckets[n];
    for (int i = 0; i < n; i++) {
        buckets[i] = NULL;
    }
    
    for (int i = 0; i < n; i++) {
        int idx = (int)(arr[i] * n);
        if (idx >= n) idx = n - 1;
        insertSorted(&buckets[idx], arr[i]);
    }
    
    for (int i = 0; i < n; i++) {
        Node *curr = buckets[i];
        while (curr != NULL) {
            printf("%.6f ", curr->data);
            Node *temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    printf("\n");
    
    return 0;
}