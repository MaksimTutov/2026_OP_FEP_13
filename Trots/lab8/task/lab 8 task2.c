#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int *generate_array(void)
{
    static int arr[10];
    int i;
    
    for (i = 0; i < 10; ++i)
    arr[i] = rand() % 100;
    
    return arr;
}

int main(void)
{
    int *a;
    int i;
    
    srand(time(NULL));
    a = generate_array();
    
    for (i = 0; i < 10; ++i)
        printf("%d ", a[i]);
    
    return 0;
}