#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MIN_LINES 10
#define MAX_LEN 512

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    FILE *fp = fopen("mfile.txt", "w"); //Відкриває (або створює з нуля) файл mfile.txt у текстовому режимі запису "w"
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
        if (fgets(line, sizeof(line), stdin) == NULL) { //Читає рядок із клавіатури (stdin) в буфер line (разом із пробілами)
            break;
        }
        line[strcspn(line, "\r\n")] = '\0';  //Знаходить перший символ переносу рядка (\r або \n) у кінці введеного тексту й замінює його на нуль-термінатор '\0'.

        if (line[0] == '\0') { // Перевіряє, чи рядок порожній (користувач натиснув Enter, нічого не написавши)
            if (count >= MIN_LINES) {
                break;
            }
            printf("Потрібно ввести ще щонайменше %d стрічок!\n", MIN_LINES - count);
            continue;
        }

        fprintf(fp, "%s\n", line);
        count++;
    }

    fclose(fp); //Закриває файл fp (обов'язково, щоб усі дані з буфера гарантовано збереглися на диск)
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

//Оголошує функцію підрахунку реальної кількості символів у UTF-8 рядку (бо кирилична літера займає 2 байти, і звичайний strlen порахував би байти, а не букви).
static size_t utf8_strlen(const char *s) {
    size_t count = 0;
    for (size_t i = 0; s[i] != '\0'; i++) { //Проходить по кожному байту рядка s до кінця ('\0').
        if (((unsigned char)s[i] & 0xC0) != 0x80) { //Перевіряє, чи цей байт є початком символу (у UTF-8 байти-продовження завжди починаються з бітів 10xxxxxx, що при масці & 0xC0 дає 0x80)
            count++;
        }
    }
    return count;
}

/* Оголошує функцію, яка записує рядок s у файл out задом наперед (від останньої літери до першої), не розриваючи двобайтові українські символи.*/
static void fprint_utf8_reversed(FILE *out, const char *s) {
    size_t len = strlen(s); //Дізнається загальну довжину рядка в байтах.
    size_t i = len; //Ставить курсор i на самий кінець рядка.
    while (i > 0) { //Поки не дійшли до початку рядка (0), рухаємося справа наліво
        size_t start = i - 1; // Беремо позицію байта перед курсором i
        while (start > 0 && (((unsigned char)s[start] & 0xC0) == 0x80)) { //Якщо цей байт — хвіст двобайтової літери (10xxxxxx), відступаємо ще на 1 байт лівіше, щоб знайти її початок.
            start--;
        }
        fwrite(s + start, 1, i - start, out); //Записує знайдену літеру цілком (1 або 2 байти, від start до i) у вихідний файл out
        i = start;
    }
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    FILE *in = fopen("mfile.txt", "r"); //Відкриває файл mfile.txt у текстовому режимі читання ("r").
    if (in == NULL) {
        printf("Помилка: не вдалося відкрити файл mfile.txt\n");
        return 1;
    }

    char *lines[MAX_LINES]; //Створює масив вказівників, де кожен елемент зберігатиме адресу однієї зчитаної стрічки.
    int count = 0;
    size_t total_chars = 0; //Загальна сума символів у всіх стрічках (для обчислення середнього).
    char buf[MAX_LEN];

    printf("=== Вміст файлу mfile.txt ===\n");
    while (count < MAX_LINES && fgets(buf, sizeof(buf), in) != NULL) { //Читає файл рядок за рядком, поки не закінчиться файл (NULL) або не заповниться масив.
        buf[strcspn(buf, "\r\n")] = '\0'; //Обрізає символи переносу рядка \r\n у кінці зчитаного рядка.
        printf("%d: %s\n", count + 1, buf); //Виводить чергову стрічку на екран із її номером.

        total_chars += utf8_strlen(buf); //Рахує кількість символів у цій стрічці та додає до загальної суми total_chars

        lines[count] = (char *)malloc(strlen(buf) + 1); //Виділяє в динамічній пам'яті рівно стільки байтів, скільки потрібно для збереження цієї стрічки (+ 1 під '\0').
        if (lines[count] == NULL) {
            printf("Помилка виділення пам'яті\n"); //
            fclose(in); //Закриває вхідний файл mfile.txt
            return 1;
        }
        strcpy(lines[count], buf); //Копіює рядок із тимчасового буфера buf у виділену динамічну пам'ять lines[count]
        count++;
    }
    fclose(in);

    double avg_len = (count > 0) ? ((double)total_chars / (double)count) : 0.0;
    printf("\nКількість стрічок: %d\n", count);
    printf("Середня кількість символів у стрічці: %.2f\n", avg_len);

    FILE *out = fopen("xfile.txt", "w"); //ідкриває/створює вихідний файл xfile.txt у режимі запису ("w"
    if (out == NULL) {
        printf("Помилка: не вдалося створити файл xfile.txt\n"); //Якщо xfile.txt не створився — звільняє всю раніше виділену пам'ять через free() і виходить із помилкою.
        for (int i = 0; i < count; i++) {
            free(lines[i]);
        }
        return 1;
    }

    for (int i = count - 1; i >= 0; i--) { //Цикл іде від останньої стрічки (count - 1) до першої (0) — так рядки записуються в оберненому порядку.
        fprint_utf8_reversed(out, lines[i]); //Записує поточну стрічку у файл xfile.txt задом наперед (від останнього символу до першого).
        fputc('\n', out); //Ставить перенос рядка \n після записаної стрічки.
    }
    fclose(out); //Закриває файл xfile.txt

    for (int i = 0; i < count; i++) {
        free(lines[i]); //Проходить по всіх елементах масиву lines і звільняє всю динамічну пам'ять, виділену через malloc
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
//Оголошує функцію копіювання будь-якого двійкового файлу: приймає шлях оригіналу src_path і шлях копії dst_path
static int copy_binary_file(const char *src_path, const char *dst_path) {
    FILE *src = fopen(src_path, "rb"); //Відкриває вихідний файл у двійковому (бінарному) режимі читання ("rb"), щоб байти .pdf або .jpg читалися один в один без спотворень
    if (src == NULL) {
        printf("Помилка: не вдалося відкрити вихідний файл \"%s\"\n", src_path);
        return 0;
    }

    FILE *dst = fopen(dst_path, "wb"); //Створює/відкриває файл-копію у двійковому режимі запису ("wb"
    if (dst == NULL) {
        printf("Помилка: не вдалося створити цільовий файл \"%s\"\n", dst_path);
        fclose(src);
        return 0;
    }

    unsigned char buffer[BUFFER_SIZE]; //Створює масив-буфер на 4096 байтів (unsigned char, щоб зберігати сирі байти від 0 до 255)
    size_t bytes_read; //Змінна, яка зберігатиме, скільки байтів реально прочиталося за один раз.
    size_t total_bytes = 0; //Лічильник усіх скопійованих байтів.

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), src)) > 0) { //Читає з файлу src у масив buffer блок до 4096 елементів розміром по 1 байту; цикл працює, поки fread повертає кількість байтів > 0
        size_t bytes_written = fwrite(buffer, 1, bytes_read, dst); //аписує з buffer у файл-копію dst рівно стільки байтів (bytes_read), скільки щойно прочитали
        if (bytes_written != bytes_read) {
            printf("Помилка запису у файл \"%s\"\n", dst_path); //Якщо записалося менше байтів, ніж прочиталося (наприклад, закінчилося місце на диску) — закриває обидва файли і виходить із помилкою.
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

    fclose(src); //Закриває обидва файли (оригінал і копію).
    fclose(dst);
    printf("Файл \"%s\" успішно скопійовано в \"%s\" (%zu байт).\n",
           src_path, dst_path, total_bytes);
    return 1;
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char src_pdf[PATH_LEN], dst_pdf[PATH_LEN]; //Оголошує 4 рядки під шляхи до файлів: оригінал і копія для PDF та оригінал і копія для JPG.
    char src_jpg[PATH_LEN], dst_jpg[PATH_LEN];

    printf("--- Копіювання PDF-файлу ---\n");
    printf("Введіть ім'я вихідного PDF-файлу (наприклад, input.pdf): ");
    fgets(src_pdf, sizeof(src_pdf), stdin); //Запитує шлях до вихідного PDF-файлу, читає його з клавіатури через fgets і обрізає символ переносу рядка \r\n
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
