#include <stdio.h>

int main() {
    int n, i;

    printf("Enter number of students: ");
    scanf("%d", &n);

    int marks[n];

    // Input marks
    for(i = 0; i < n; i++) {
        printf("Enter marks of student %d: ", i + 1);
        scanf("%d", &marks[i]);
    }

    // Sorting (Descending order - Bubble Sort)
    for(i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(marks[j] < marks[j + 1]) {
                int temp = marks[j];
                marks[j] = marks[j + 1];
                marks[j + 1] = temp;
            }
        }
    }

    printf("\nSorted Marks (Highest to Lowest):\n");
    for(i = 0; i < n; i++) {
        printf("%d ", marks[i]);
    }

    // Top 3 marks
    printf("\n\nTop 3 Marks:\n");
    for(i = 0; i < 3 && i < n; i++) {
        printf("%d ", marks[i]);
    }

    // Average calculation
    int sum = 0;
    for(i = 0; i < n; i++) {
        sum += marks[i];
    }

    float average = (float)sum / n;

    printf("\n\nAverage Score: %.2f\n", average);

    return 0;
}