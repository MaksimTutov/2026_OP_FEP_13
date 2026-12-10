#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_PLAYERS 100
#define MIN_PLAYERS 7
#define STR_LEN 64

typedef struct {
    char surname[STR_LEN];
    char name[STR_LEN];
    double height_cm;
    double weight_kg;
    int age;
    char hair_color[STR_LEN];
} Player;

static int cmp_age_desc(const void *a, const void *b) {
    const Player *p1 = (const Player *)a;
    const Player *p2 = (const Player *)b;
    if (p2->age != p1->age) {
        return (p2->age > p1->age) ? 1 : -1;
    }
    return strcmp(p1->surname, p2->surname);
}

static void trim_newline(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

static int read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    trim_newline(buf);
    return 1;
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Player team[MAX_PLAYERS];
    int count = 0;
    char line[256];

    printf("Введіть дані про %d+ гравців команди.\n", MIN_PLAYERS);

    while (count < MAX_PLAYERS) {
        if (count >= MIN_PLAYERS) {
            printf("\nДодати ще гравця? Натисніть Enter для завершення або введіть прізвище: ");
            if (!read_line(line, sizeof(line))) {
                break;
            }
            if (line[0] == '\0') {
                break;
            }
            strncpy(team[count].surname, line, STR_LEN - 1);
            team[count].surname[STR_LEN - 1] = '\0';
        } else {
            printf("\n--- Гравець #%d ---\n", count + 1);
            printf("Прізвище: ");
            if (!read_line(team[count].surname, sizeof(team[count].surname))) {
                return 1;
            }
            if (team[count].surname[0] == '\0') {
                printf("Прізвище не може бути порожнім.\n");
                continue;
            }
        }

        printf("Ім'я: ");
        if (!read_line(team[count].name, sizeof(team[count].name))) {
            return 1;
        }

        printf("Зріст (см): ");
        if (!read_line(line, sizeof(line)) || sscanf(line, "%lf", &team[count].height_cm) != 1) {
            printf("Помилка вводу зросту.\n");
            return 1;
        }

        printf("Маса (кг): ");
        if (!read_line(line, sizeof(line)) || sscanf(line, "%lf", &team[count].weight_kg) != 1) {
            printf("Помилка вводу маси.\n");
            return 1;
        }

        printf("Вік: ");
        if (!read_line(line, sizeof(line)) || sscanf(line, "%d", &team[count].age) != 1 || team[count].age <= 0) {
            printf("Помилка вводу віку.\n");
            return 1;
        }

        printf("Колір волосся: ");
        if (!read_line(team[count].hair_color, sizeof(team[count].hair_color))) {
            return 1;
        }

        count++;
    }

    qsort(team, (size_t)count, sizeof(Player), cmp_age_desc);

    printf("\n=== Список гравців за зменшенням віку ===\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s %s | Зріст: %.1f см | Маса: %.1f кг | Вік: %d | Волосся: %s\n",
               i + 1,
               team[i].surname,
               team[i].name,
               team[i].height_cm,
               team[i].weight_kg,
               team[i].age,
               team[i].hair_color);
    }

    return 0;
}




2)



  #include <stdio.h>
#include <string.h>
#include <windows.h>

#define LAPTOP_COUNT 8
#define STR_LEN 48

typedef struct {
    char brand[STR_LEN];
    double display_size;
    char resolution[STR_LEN];
    char cpu[STR_LEN];
    int ram_gb;
    char drive_type[STR_LEN];
    int storage_gb;
    char gpu[STR_LEN];
    int battery_wh;
    double price_usd;
} Laptop;

static void print_laptop_details(int index, const Laptop *nb) {
    printf("\n--- Детальні характеристики ноутбука #%d ---\n", index + 1);
    printf("Виробник: %s\n", nb->brand);
    printf("Розмір дисплея: %.1f\"\n", nb->display_size);
    printf("Роздільна здатність дисплея: %s\n", nb->resolution);
    printf("Тип процесора: %s\n", nb->cpu);
    printf("Розмір оперативної пам'яті: %d ГБ\n", nb->ram_gb);
    printf("Тип накопичувача: %s\n", nb->drive_type);
    printf("Обсяг диска: %d ГБ\n", nb->storage_gb);
    printf("Тип відеокарти: %s\n", nb->gpu);
    printf("Ємність акумулятора: %d Вт·год\n", nb->battery_wh);
    printf("Ціна: %.2f $\n", nb->price_usd);
}

static void clear_input_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int main(void) {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Laptop laptops[LAPTOP_COUNT] = {
        { "Lenovo",  15.6, "1920x1080", "Ryzen 5 7530U", 16, "SSD", 512,  "Radeon Graphics",   47,  580.0 },
        { "ASUS",    14.0, "1920x1200", "Core i5-1335U", 16, "SSD", 512,  "Intel Iris Xe",     50,  690.0 },
        { "Apple",   13.6, "2560x1664", "Apple M3",       8, "SSD", 256,  "Apple GPU 8-core",  52,  999.0 },
        { "HP",      15.6, "1920x1080", "Core i5-1235U",  8, "SSD", 512,  "Intel Iris Xe",     41,  520.0 },
        { "Acer",    16.0, "1920x1200", "Ryzen 7 7735HS",16, "SSD", 1024, "RTX 4050",          57,  940.0 },
        { "Dell",    15.6, "1920x1080", "Core i7-13700H",16, "SSD", 1024, "RTX 4060",          86, 1250.0 },
        { "MSI",     17.3, "2560x1440", "Core i7-13620H",32, "SSD", 1024, "RTX 4070",          90, 1480.0 },
        { "Huawei",  14.2, "2560x1600", "Core Ultra 5",  16, "SSD", 512,  "Intel Arc",         70,  830.0 }
    };

    printf("%-3s | %-8s | %-6s | %-11s | %-15s | %-7s | %-4s | %-8s | %-17s | %-7s | %-8s\n",
           "#", "Виробник", "Екран", "Роздільність", "Процесор", "ОЗП",
           "Диск", "Обсяг", "Відеокарта", "АКБ", "Ціна($)");
    printf("-----------------------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < LAPTOP_COUNT; i++) {
        printf("%-3d | %-8s | %-6.1f | %-11s | %-15s | %-4d ГБ | %-4s | %-5d ГБ | %-17s | %-4d Вт | %-8.2f\n",
               i + 1,
               laptops[i].brand,
               laptops[i].display_size,
               laptops[i].resolution,
               laptops[i].cpu,
               laptops[i].ram_gb,
               laptops[i].drive_type,
               laptops[i].storage_gb,
               laptops[i].gpu,
               laptops[i].battery_wh,
               laptops[i].price_usd);
    }

    while (1) {
        int choice = 0;
        printf("\nОберіть номер ноутбука (1-%d) або 0 для виходу: ", LAPTOP_COUNT);
        if (scanf("%d", &choice) != 1) {
            printf("Некоректне введення.\n");
            clear_input_line();
            continue;
        }
        clear_input_line();

        if (choice == 0) {
            break;
        }
        if (choice >= 1 && choice <= LAPTOP_COUNT) {
            print_laptop_details(choice - 1, &laptops[choice - 1]);
        } else {
            printf("Ноутбука з таким номером немає. Спробуйте ще раз.\n");
        }
    }

    return 0;
}
