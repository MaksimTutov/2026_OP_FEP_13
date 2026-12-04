#include <stdio.h>

int *get1(int a[10], int i)
{
    if (i < 0 || i > 9)
        return NULL;
    return &a[i];
}

int *get2(int m[12][12], int i, int j)
{
    if (i < 0 || i > 11 || j < 0 || j > 11)
        return NULL;
    return &m[i][j];
}

int main()
{
    int a[10];
    int m[12][12];
    int i, j;
    int *p;

    for (i = 0; i < 10; i++)
        a[i] = i * 5;

    for (i = 0; i < 12; i++)
        for (j = 0; j < 12; j++)
            m[i][j] = i * 12 + j;

    p = get1(a, 4);
    if (p == NULL)
        printf("a[4] - немає такого елемента\n");
    else
        printf("a[4] = %d\n", *p);

    p = get1(a, 15);
    if (p == NULL)
        printf("a[15] - немає такого елемента\n");
    else
        printf("a[15] = %d\n", *p);

    p = get2(m, 3, 7);
    if (p == NULL)
        printf("m[3][7] - немає такого елемента\n");
    else
        printf("m[3][7] = %d\n", *p);

    p = get2(m, 12, 3);
    if (p == NULL)
        printf("m[12][3] - немає такого елемента\n");
    else
        printf("m[12][3] = %d\n", *p);

    return 0;
}