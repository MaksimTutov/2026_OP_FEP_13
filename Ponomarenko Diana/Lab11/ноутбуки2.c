#include <stdio.h>
#include <string.h>

struct laptop {
    char maker[20];
    double screen;
    char resolution[12];
    char cpu[22];
    int ram;
    char storage[5];
    int disk;
    char gpu[22];
    int battery;
    int price;
};

int utf8len(const char *s) {
    int n = 0;
    for (; *s; s++) {
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    }
    return n;
}

void pad(const char *s, int width) {
    printf("%s", s);
    for (int i = utf8len(s); i < width; i++) {
        printf(" ");
    }
}
void printRow(int num, struct laptop *l) {
    printf("%-4d%-10s%-8.1f%-13s%-16s%-6d%-13s%-7d%-20s%-12d%-7d\n",
           num, l->maker, l->screen, l->resolution, l->cpu, l->ram,
           l->storage, l->disk, l->gpu, l->battery, l->price);
}

void printLaptop(struct laptop *l) {
    printf("\nВиробник: %s\n", l->maker);
    printf("Розмір дисплея: %.1f дюйма\n", l->screen);
    printf("Роздільна здатність: %s\n", l->resolution);
    printf("Процесор: %s\n", l->cpu);
    printf("Оперативна пам'ять: %d ГБ\n", l->ram);
    printf("Тип накопичувача: %s\n", l->storage);
    printf("Обсяг диска: %d ГБ\n", l->disk);
    printf("Відеокарта: %s\n", l->gpu);
    printf("Ємність акумулятора: %d Вт·год\n", l->battery);
    printf("Ціна: %d грн\n", l->price);
}

int main(void) {
    struct laptop shop[] = {
    {"ASUS", 15.6, "1920x1080", "AMD Ryzen 7", 16, "SSD", 512, "NVIDIA RTX 4060", 90, 45000},
    {"Dell", 13.4, "1920x1200", "Intel Core i7", 16, "SSD", 512, "Intel Iris Xe", 55, 58000},
    {"HP", 15.6, "1920x1080", "Intel Core i5", 8, "SSD", 256, "NVIDIA RTX 3050", 45, 27000},
    {"Acer", 17.3, "2560x1440", "Intel Core i9", 32, "SSD", 1000, "NVIDIA RTX 4070", 90, 79000},
    {"Apple", 14.2, "3024x1964", "Apple M3 Pro", 18, "SSD", 512, "Apple M3 GPU", 70, 89000},
    {"MSI", 15.6, "1920x1080", "Intel Core i7", 16, "SSD", 512, "NVIDIA RTX 4050", 53, 38000},
    {"Lenovo", 16.0, "2560x1600", "AMD Ryzen 5", 16, "SSD", 512, "NVIDIA RTX 4060", 80, 42000},
    {"Gigabyte", 15.6, "1920x1080", "Intel Core i5", 16, "SSD", 512, "NVIDIA RTX 4050", 54, 33000}
    };
    int n = sizeof(shop) / sizeof(shop[0]);

    pad("№", 4);
    pad("Виробник", 10);
    pad("Екран", 8);
    pad("Роздільність", 13);
    pad("Процесор", 16);
    pad("ОЗП", 6);
    pad("Накопичувач", 13);
    pad("Диск", 7);
    pad("Відеокарта", 20);
    pad("Акумулятор", 12);
    pad("Ціна", 7);
    printf("\n");

    for (int i = 0; i < n; i++) {
        printRow(i + 1, &shop[i]);
    }
    printf("(екран у дюймах, ОЗП і диск у ГБ, акумулятор у Вт·год, ціна в грн)\n");

    int choice;
    printf("\nОберіть номер ноутбука: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > n) {
        printf("Такого номера немає\n");
        return 1;
    }

    printLaptop(&shop[choice - 1]);

    return 0;
}
