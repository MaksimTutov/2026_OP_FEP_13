#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void findMinMaxSum(int a[], int n) {
    int i;
    int min = a[0];
    int max = a[0];
    int sumAll = 0;

    for (i = 0; i < n; ++i) {
        if (a[i] < min) {
            min = a[i];
        }
        if (a[i] > max) {
            max = a[i];
        }
        sumAll += a[i];
    }

    printf("\nМінімальний елемент: %d\n", min);
    printf("Максимальний елемент: %d\n", max);
    printf("Сума min і max: %d\n", min + max);
    printf("Сума всіх елементів: %d\n", sumAll);
}

int main(void) {
    int mas[20];
    int i;

    srand(time(NULL));

    printf("Масив з 20 випадкових чисел:\n");
    for (i = 0; i < 20; ++i) {
        mas[i] = rand() % 100;
        printf("%d ", mas[i]);
    }
    printf("\n");

    findMinMaxSum(mas, 20);

    return 0;
}