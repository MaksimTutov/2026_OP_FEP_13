Перше завдання:
#include <stdio.h>
#include <wchar.h>
#include <fcntl.h>
#include <io.h>

#define MAX_LEN 256

size_t my_wcslen(const wchar_t *s) {
    const wchar_t *p = s;
    while (*p != L'\0') {
        p++;
    }
    return (size_t)(p - s);
}

int main(void) {
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    wchar_t text[MAX_LEN];

    wprintf(L"Введіть стрічку: ");
    if (fgetws(text, MAX_LEN, stdin) == NULL) {
        return 1;
    }
    text[wcscspn(text, L"\r\n")] = L'\0';

    size_t length = my_wcslen(text);
    wprintf(L"Довжина стрічки: %zu\n", length);

    return 0;
}


ДРУГЕ ЗАВДАННЯ:
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <fcntl.h>
#include <io.h>

int *toPoint(int x, int y) {
    int *pt = (int *)malloc(2 * sizeof(int));
    if (pt == NULL) {
        return NULL;
    }
    pt[0] = x;
    pt[1] = y;
    return pt;
}

int main(void) {
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    int x = 0;
    int y = 0;

    wprintf(L"Введіть координати x та y: ");
    if (wscanf(L"%d %d", &x, &y) != 2) {
        wprintf(L"Помилка введення координат\n");
        return 1;
    }

    int *point = toPoint(x, y);
    if (point == NULL) {
        wprintf(L"Не вдалося виділити пам'ять\n");
        return 1;
    }

    wprintf(L"Точка: (%d, %d)\n", point[0], point[1]);
    wprintf(L"Вказівник (адреса в пам'яті): %p\n", (void *)point);

    free(point);
    point = NULL;

    return 0;
}



ТРЕТЄ ЗАВДАННЯ:
#include <stdio.h>
#include <wchar.h>
#include <fcntl.h>
#include <io.h>

typedef double (*calc_fn)(double, double);

static double add(double a, double b) {
    return a + b;
}

static double sub(double a, double b) {
    return a - b;
}

static double mul(double a, double b) {
    return a * b;
}

static double divide_nums(double a, double b) {
    return a / b;
}

int main(void) {
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    calc_fn ops[4] = { add, sub, mul, divide_nums };

    double a = 0.0;
    double b = 0.0;
    wchar_t op = L'\0';

    wprintf(L"Введіть вираз (наприклад, 1.28+3.14): ");
    if (wscanf(L" %lf %lc %lf", &a, &op, &b) != 3) {
        wprintf(L"Некоректний ввід\n");
        return 1;
    }

    int idx = -1;
    if (op == L'+') {
        idx = 0;
    } else if (op == L'-') {
        idx = 1;
    } else if (op == L'*') {
        idx = 2;
    } else if (op == L'/') {
        idx = 3;
    }

    if (idx == -1) {
        wprintf(L"Непідтримувана операція\n");
        return 1;
    }

    if (idx == 3 && b == 0.0) {
        wprintf(L"Ділення на нуль заборонене\n");
        return 1;
    }

    double result = ops[idx](a, b);
    wprintf(L"Результат: %.4f\n", result);

    return 0;
}
