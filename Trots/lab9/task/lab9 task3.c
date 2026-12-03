#include <stdio.h>
#include <string.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");

    int n = 11;
    int num[11] = {9, 17, 7, 14, 8, 6, 3, 18, 21, 23, 1};
    char surname[11][100] = {
        "Жезус", "Гордон", "Лопес", "Адеємі",
        "Педрі", "Гаві", "Бальде", "Мартін",
        "де Йонг", "Кунде", "Гарсія"
    };
    char name[11][100] = {
        "Г.", "Е.", "Ф.", "К.",
        "Педрі", "Гаві", "А.", "Ж.",
        "Ф.", "Ж.", "Х."
    };

    int letters = 0;
    for (int i = 0; i < n; i++) {
        int k = 0;
        int len = strlen(surname[i]);
        while (k < len) {
            if ((unsigned char)surname[i][k] >= 192 && k + 1 < len) {
                k += 2;
            } else {
                k += 1;
            }
            letters++;
        }
    }
    printf("Середня довжина прізвищ: %.2f\n", (double)letters / n);

    int diff = 0;
    for (int i = 0; i < n; i++) {
        int repeat = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(name[i], name[j]) == 0) {
                repeat = 1;
            }
        }
        if (!repeat) {
            diff++;
        }
    }
    printf("Різних імен: %d\n", diff);

    char tmp_s[100];
    int tmp_n;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int cmp = strcoll(name[j], name[j + 1]);
            if (cmp == 0) {
                cmp = strcoll(surname[j], surname[j + 1]);
            }
            if (cmp > 0) {
                strcpy(tmp_s, name[j]);     strcpy(name[j], name[j + 1]);       strcpy(name[j + 1], tmp_s);
                strcpy(tmp_s, surname[j]);  strcpy(surname[j], surname[j + 1]); strcpy(surname[j + 1], tmp_s);
                tmp_n = num[j];             num[j] = num[j + 1];               num[j + 1] = tmp_n;
            }
        }
    }

    printf("\nВідсортований список (Номер Ім'я Прізвище):\n");
    for (int i = 0; i < n; i++) {
        printf("%d %s %s\n", num[i], name[i], surname[i]);
    }

    return 0;
}