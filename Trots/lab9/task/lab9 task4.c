#include <stdio.h>
#include <string.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "");

    char email[100];
    printf("Введіть email: ");
    scanf("%99s", email);

    int len = strlen(email);
    int at_count = 0;
    int at_pos = -1;

    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            at_count++;
            at_pos = i;
        }
    }

    if (at_count != 1 || at_pos <= 0 || at_pos >= len - 1) {
        printf("НЕПРАВИЛЬНА адреса\n");
        return 0;
    }

    for (int i = 0; i < len; i++) {
        unsigned char c = (unsigned char)email[i];
        int ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                 (c >= '0' && c <= '9') || c == '@' || c == '.' || c == '_' || c == '-';
        if (!ok) {
            printf("НЕПРАВИЛЬНА адреса\n");
            return 0;
        }
    }

    if (email[0] == '.' || email[len - 1] == '.' || strstr(email, "..") != NULL) {
        printf("НЕПРАВИЛЬНА адреса\n");
        return 0;
    }

    int dots = 0;
    for (int i = at_pos + 1; i < len; i++) {
        if (email[i] == '.') {
            dots++;
        }
    }

    if (dots == 1 || dots == 2) {
        printf("ПРАВИЛЬНА адреса\n");
    } else {
        printf("НЕПРАВИЛЬНА адреса\n");
    }

    return 0;
}