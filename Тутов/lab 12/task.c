#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MIN_LINES 10
#define MAX_LEN 512

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    FILE *fp = fopen("mfile.txt", "w");
    if (fp == NULL) {
        printf("Помилка: не вдалося створити файл mfile.txt\n");
        return 1;
    }

    char line[MAX_LEN];
    int count = 0;

    printf("Введіть щонайменше %d довільних стрічок.\n", MIN_LINES);
    printf("Після введення %d стрічок натисніть порожній Enter для завершення.\n\n", MIN_LINES);

    while (1) {
        printf("Стрічка #%d: ", count + 1);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';

        if (line[0] == '\0') {
            if (count >= MIN_LINES) {
                break;
            }
            printf("Потрібно ввести ще щонайменше %d стрічок!\n", MIN_LINES - count);
            continue;
        }

        fprintf(fp, "%s\n", line);
        count++;
    }

    fclose(fp);
    printf("\nУспішно записано %d стрічок у файл mfile.txt.\n", count);

    return 0;
}





2)


  #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_LINES 1000
#define MAX_LEN 512

/* Підрахунок кількості символів у UTF-8 стрічці */
static size_t utf8_strlen(const char *s) {
    size_t count = 0;
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (((unsigned char)s[i] & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

/* Запис UTF-8 стрічки у файл від останнього символу до першого */
static void fprint_utf8_reversed(FILE *out, const char *s) {
    size_t len = strlen(s);
    size_t i = len;
    while (i > 0) {
        size_t start = i - 1;
        while (start > 0 && (((unsigned char)s[start] & 0xC0) == 0x80)) {
            start--;
        }
        fwrite(s + start, 1, i - start, out);
        i = start;
    }
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    FILE *in = fopen("mfile.txt", "r");
    if (in == NULL) {
        printf("Помилка: не вдалося відкрити файл mfile.txt\n");
        return 1;
    }

    char *lines[MAX_LINES];
    int count = 0;
    size_t total_chars = 0;
    char buf[MAX_LEN];

    printf("=== Вміст файлу mfile.txt ===\n");
    while (count < MAX_LINES && fgets(buf, sizeof(buf), in) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
        printf("%d: %s\n", count + 1, buf);

        total_chars += utf8_strlen(buf);

        lines[count] = (char *)malloc(strlen(buf) + 1);
        if (lines[count] == NULL) {
            printf("Помилка виділення пам'яті\n");
            fclose(in);
            return 1;
        }
        strcpy(lines[count], buf);
        count++;
    }
    fclose(in);

    double avg_len = (count > 0) ? ((double)total_chars / (double)count) : 0.0;
    printf("\nКількість стрічок: %d\n", count);
    printf("Середня кількість символів у стрічці: %.2f\n", avg_len);

    FILE *out = fopen("xfile.txt", "w");
    if (out == NULL) {
        printf("Помилка: не вдалося створити файл xfile.txt\n");
        for (int i = 0; i < count; i++) {
            free(lines[i]);
        }
        return 1;
    }

    for (int i = count - 1; i >= 0; i--) {
        fprint_utf8_reversed(out, lines[i]);
        fputc('\n', out);
    }
    fclose(out);

    for (int i = 0; i < count; i++) {
        free(lines[i]);
    }

    printf("Вміст у зворотному порядку записано у файл xfile.txt.\n");
    return 0;
}




3)



  #include <stdio.h>
#include <string.h>
#include <windows.h>

#define BUFFER_SIZE 4096
#define PATH_LEN 260

static int copy_binary_file(const char *src_path, const char *dst_path) {
    FILE *src = fopen(src_path, "rb");
    if (src == NULL) {
        printf("Помилка: не вдалося відкрити вихідний файл \"%s\"\n", src_path);
        return 0;
    }

    FILE *dst = fopen(dst_path, "wb");
    if (dst == NULL) {
        printf("Помилка: не вдалося створити цільовий файл \"%s\"\n", dst_path);
        fclose(src);
        return 0;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;
    size_t total_bytes = 0;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        size_t bytes_written = fwrite(buffer, 1, bytes_read, dst);
        if (bytes_written != bytes_read) {
            printf("Помилка запису у файл \"%s\"\n", dst_path);
            fclose(src);
            fclose(dst);
            return 0;
        }
        total_bytes += bytes_written;
    }

    if (ferror(src)) {
        printf("Помилка читання файлу \"%s\"\n", src_path);
        fclose(src);
        fclose(dst);
        return 0;
    }

    fclose(src);
    fclose(dst);
    printf("Файл \"%s\" успішно скопійовано в \"%s\" (%zu байт).\n",
           src_path, dst_path, total_bytes);
    return 1;
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char src_pdf[PATH_LEN], dst_pdf[PATH_LEN];
    char src_jpg[PATH_LEN], dst_jpg[PATH_LEN];

    printf("--- Копіювання PDF-файлу ---\n");
    printf("Введіть ім'я вихідного PDF-файлу (наприклад, input.pdf): ");
    fgets(src_pdf, sizeof(src_pdf), stdin);
    src_pdf[strcspn(src_pdf, "\r\n")] = '\0';

    printf("Введіть ім'я копії PDF-файлу (наприклад, copy.pdf): ");
    fgets(dst_pdf, sizeof(dst_pdf), stdin);
    dst_pdf[strcspn(dst_pdf, "\r\n")] = '\0';

    copy_binary_file(src_pdf, dst_pdf);

    printf("\n--- Копіювання JPG-файлу ---\n");
    printf("Введіть ім'я вихідного JPG-файлу (наприклад, image.jpg): ");
    fgets(src_jpg, sizeof(src_jpg), stdin);
    src_jpg[strcspn(src_jpg, "\r\n")] = '\0';

    printf("Введіть ім'я копії JPG-файлу (наприклад, copy.jpg): ");
    fgets(dst_jpg, sizeof(dst_jpg), stdin);
    dst_jpg[strcspn(dst_jpg, "\r\n")] = '\0';

    copy_binary_file(src_jpg, dst_jpg);

    return 0;
}
