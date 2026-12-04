#include <stdio.h>
#include <string.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");

    char text[500];
    char words[50][100];
    int count = 0;
    int pos = 0;

    printf("Введіть прислів'я (7+ слів):\n");
    scanf("%499[^\n]", text);

    for (int i = 0; i <= (int)strlen(text); i++) {
        if (text[i] != ' ' && text[i] != '\0') {
            words[count][pos++] = text[i];
        } else if (pos > 0) {
            words[count][pos] = '\0';
            count++;
            pos = 0;
        }
    }

    printf("\nРезультат:\n");
    for (int i = 0; i < count; i++) {
        char sym[100][3];
        int n_sym = 0;
        int k = 0;
        int len = strlen(words[i]);

        while (k < len) {
            if ((unsigned char)words[i][k] >= 192 && k + 1 < len) {
                sym[n_sym][0] = words[i][k];
                sym[n_sym][1] = words[i][k + 1];
                sym[n_sym][2] = '\0';
                k += 2;
            } else {
                sym[n_sym][0] = words[i][k];
                sym[n_sym][1] = '\0';
                k += 1;
            }
            n_sym++;
        }

        for (int m = n_sym - 1; m >= 0; m--) {
            printf("%s", sym[m]);
        }
        printf("\n");
    }

    return 0;
}