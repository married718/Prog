#include <stdio.h>

void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) {
                int t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
}

// сортировка пузырьком, O(n^2)
// обмен элементов местами

int main(void) {
    int a[] = {4, 2};
    bubble_sort(a, 2);
    return 0;
}


